#include "HorizonWaterInteractionComponent.h"

#include "HorizonWaterBody.h"
#include "Components/PostProcessComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"

UHorizonWaterInteractionComponent::UHorizonWaterInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UHorizonWaterInteractionComponent::BeginPlay()
{
    Super::BeginPlay();
    DetectionAccumulator = FMath::Max(0.05f, DetectionInterval);
    UpdateWaterState();

    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
        {
            Movement->MaxSwimSpeed = SwimSpeed;
        }

        UnderwaterPostProcess = NewObject<UPostProcessComponent>(Character, TEXT("HorizonUnderwaterPostProcess"));
        if (UnderwaterPostProcess)
        {
            UnderwaterPostProcess->SetupAttachment(Character->GetRootComponent());
            UnderwaterPostProcess->RegisterComponent();
            UnderwaterPostProcess->bUnbound = false;
            UnderwaterPostProcess->Priority = 10.0f;
            UnderwaterPostProcess->BlendWeight = bUnderwater ? FMath::Clamp(UnderwaterEffectBlend, 0.0f, 1.0f) : 0.0f;

            FPostProcessSettings& Settings = UnderwaterPostProcess->Settings;
            Settings.bOverride_ColorSaturation = true;
            Settings.ColorSaturation = FVector4(0.55f, 0.78f, 1.0f, 1.0f);
            Settings.bOverride_VignetteIntensity = true;
            Settings.VignetteIntensity = 0.35f;
            Settings.bOverride_SceneColorTint = true;
            const float Tint = FMath::Clamp(UnderwaterTintStrength, 0.0f, 1.0f);
            Settings.SceneColorTint = FLinearColor::LerpUsingHSV(FLinearColor::White, FLinearColor(0.42f, 0.68f, 0.88f, 1.0f), Tint);
        }
    }
}

void UHorizonWaterInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    DetectionAccumulator += DeltaTime;
    if (DetectionAccumulator >= FMath::Max(0.05f, DetectionInterval))
    {
        DetectionAccumulator = 0.0f;
        UpdateWaterState();
    }

    UpdateOxygen(DeltaTime);
    UpdateBubbleParticles(DeltaTime);
    UpdateBreathAudio(DeltaTime);
    UpdateSwimAnimation(DeltaTime);
    UpdateDepthHold();
    UpdatePostProcessTransition(DeltaTime);
}

void UHorizonWaterInteractionComponent::SetSwimSpeed(float NewSpeed)
{
    SwimSpeed = FMath::Clamp(NewSpeed, 100.0f, 1200.0f);
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
        {
            Movement->MaxSwimSpeed = SwimSpeed;
        }
    }
}

void UHorizonWaterInteractionComponent::ApplySwimInput(float Forward, float Right, float Vertical)
{
    if (!bInWater)
    {
        return;
    }

    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character)
    {
        return;
    }

    FRotator ViewRotation = Character->GetActorRotation();
    if (AController* Controller = Character->GetController())
    {
        ViewRotation = Controller->GetControlRotation();
    }

    const FRotator YawRotation(0.0f, ViewRotation.Yaw, 0.0f);
    const FVector ForwardDirection = ViewRotation.Vector().GetSafeNormal();
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    Character->AddMovementInput(ForwardDirection, FMath::Clamp(Forward, -1.0f, 1.0f));
    Character->AddMovementInput(RightDirection, FMath::Clamp(Right, -1.0f, 1.0f));
    Character->AddMovementInput(FVector::UpVector, FMath::Clamp(Vertical, -1.0f, 1.0f));
}

void UHorizonWaterInteractionComponent::SetTargetWaterDepth(float NewTargetDepth)
{
    const float MaximumDepth = CurrentWaterBody.IsValid() ? FMath::Max(0.0f, CurrentWaterBody->Depth) : 10000.0f;
    TargetWaterDepth = FMath::Clamp(NewTargetDepth, 0.0f, MaximumDepth);
    bDepthHoldActive = true;
}

void UHorizonWaterInteractionComponent::ClearTargetWaterDepth()
{
    bDepthHoldActive = false;
}

void UHorizonWaterInteractionComponent::UpdateDepthHold()
{
    if (!bDepthHoldActive || !bInWater || !GetOwner())
    {
        return;
    }

    const float DepthError = TargetWaterDepth - CurrentWaterDepth;
    if (FMath::Abs(DepthError) <= FMath::Max(5.0f, DepthHoldTolerance))
    {
        return;
    }

    const float VerticalCorrection = FMath::Clamp((-DepthError / 150.0f) * DepthHoldStrength, -1.0f, 1.0f);
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        Character->AddMovementInput(FVector::UpVector, VerticalCorrection);
    }
}

void UHorizonWaterInteractionComponent::RefillOxygen()
{
    OxygenPercent = 100.0f;
    bOxygenDepletedBroadcast = false;
    OnOxygenChanged.Broadcast(OxygenPercent);
}

void UHorizonWaterInteractionComponent::UpdateOxygen(float DeltaTime)
{
    const float PreviousOxygen = OxygenPercent;
    if (bUnderwater)
    {
        const float SafeDuration = FMath::Max(10.0f, MaxOxygenSeconds);
        OxygenPercent = FMath::Max(0.0f, OxygenPercent - (100.0f / SafeDuration) * DeltaTime);
    }
    else
    {
        OxygenPercent = FMath::Min(100.0f, OxygenPercent + (100.0f / FMath::Max(10.0f, MaxOxygenSeconds)) * OxygenRecoveryMultiplier * DeltaTime);
        if (OxygenPercent > 0.0f)
        {
            bOxygenDepletedBroadcast = false;
        }
    }

    OxygenEventAccumulator += DeltaTime;
    if (OxygenEventAccumulator >= 0.2f && !FMath::IsNearlyEqual(PreviousOxygen, OxygenPercent, 0.01f))
    {
        OxygenEventAccumulator = 0.0f;
        OnOxygenChanged.Broadcast(OxygenPercent);
    }

    if (OxygenPercent <= 0.0f && !bOxygenDepletedBroadcast)
    {
        bOxygenDepletedBroadcast = true;
        OnOxygenDepleted.Broadcast();
    }
}

void UHorizonWaterInteractionComponent::SpawnBubble()
{
    if (!BubbleInstances || !BubbleMesh || BubbleParticles.Num() >= FMath::Clamp(MaxBubbleParticles, 1, 40))
    {
        return;
    }

    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character)
    {
        return;
    }

    FHorizonBubbleParticle Bubble;
    const FVector Origin = Character->GetActorLocation();
    Bubble.Position = Origin + FVector(FMath::FRandRange(-45.0f, 45.0f), FMath::FRandRange(-45.0f, 45.0f), FMath::FRandRange(-20.0f, 30.0f));
    Bubble.Velocity = FVector(FMath::FRandRange(-8.0f, 8.0f), FMath::FRandRange(-8.0f, 8.0f), FMath::FRandRange(45.0f, 85.0f));
    Bubble.Lifetime = FMath::FRandRange(1.2f, 2.8f);
    BubbleParticles.Add(Bubble);

    const FVector LocalPosition = BubbleInstances->GetComponentTransform().InverseTransformPosition(Bubble.Position);
    const float Scale = FMath::FRandRange(0.035f, 0.075f);
    BubbleInstances->AddInstance(FTransform(FRotator::ZeroRotator, LocalPosition, FVector(Scale)));
}

void UHorizonWaterInteractionComponent::UpdateBubbleParticles(float DeltaTime)
{
    if (!BubbleInstances)
    {
        return;
    }

    if (bUnderwater)
    {
        BubbleSpawnAccumulator += DeltaTime;
        if (BubbleSpawnAccumulator >= FMath::Max(0.1f, BubbleSpawnInterval))
        {
            BubbleSpawnAccumulator = 0.0f;
            SpawnBubble();
        }
    }
    else
    {
        BubbleSpawnAccumulator = 0.0f;
        if (BubbleParticles.Num() > 0)
        {
            BubbleParticles.Reset();
            BubbleInstances->ClearInstances();
        }
        return;
    }

    for (int32 Index = BubbleParticles.Num() - 1; Index >= 0; --Index)
    {
        FHorizonBubbleParticle& Bubble = BubbleParticles[Index];
        Bubble.Age += DeltaTime;
        Bubble.Position += Bubble.Velocity * DeltaTime;
        Bubble.Velocity.Z = FMath::Min(110.0f, Bubble.Velocity.Z + 12.0f * DeltaTime);

        if (Bubble.Age >= Bubble.Lifetime)
        {
            BubbleParticles.RemoveAt(Index);
            BubbleInstances->RemoveInstance(Index);
            continue;
        }

        const FVector LocalPosition = BubbleInstances->GetComponentTransform().InverseTransformPosition(Bubble.Position);
        const float Fade = 1.0f - (Bubble.Age / Bubble.Lifetime);
        const float Scale = FMath::Max(0.005f, 0.06f * Fade);
        BubbleInstances->UpdateInstanceTransform(Index, FTransform(FRotator::ZeroRotator, LocalPosition, FVector(Scale)), false, true, true);
    }
}

void UHorizonWaterInteractionComponent::UpdateWaterAudio(bool bWasInWater, bool bWasUnderwater)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character)
    {
        return;
    }

    if (!bWasInWater && bInWater && WaterEntrySound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, WaterEntrySound, Character->GetActorLocation());
    }
    else if (bWasInWater && !bInWater && WaterExitSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, WaterExitSound, Character->GetActorLocation());
    }

    if (!UnderwaterAmbientAudio)
    {
        return;
    }

    if (bUnderwater && !UnderwaterAmbientAudio->IsPlaying() && UnderwaterAmbientSound)
    {
        UnderwaterAmbientAudio->SetSound(UnderwaterAmbientSound);
        UnderwaterAmbientAudio->FadeIn(FMath::Max(0.0f, AudioFadeSeconds), 1.0f);
    }
    else if (!bUnderwater && UnderwaterAmbientAudio->IsPlaying())
    {
        UnderwaterAmbientAudio->FadeOut(FMath::Max(0.0f, AudioFadeSeconds), 0.0f);
    }

    if (bWasUnderwater != bUnderwater)
    {
        BreathAudioAccumulator = 0.0f;
    }
}

void UHorizonWaterInteractionComponent::UpdateBreathAudio(float DeltaTime)
{
    if (!bUnderwater || OxygenPercent > BreathWarningThreshold || !BreathWarningSound)
    {
        BreathAudioAccumulator = 0.0f;
        return;
    }

    BreathAudioAccumulator += DeltaTime;
    if (BreathAudioAccumulator >= FMath::Max(1.0f, BreathWarningInterval))
    {
        BreathAudioAccumulator = 0.0f;
        if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
        {
            UGameplayStatics::PlaySoundAtLocation(this, BreathWarningSound, Character->GetActorLocation());
        }
    }
}

void UHorizonWaterInteractionComponent::UpdateSwimAnimation(float DeltaTime)
{
    if (!bInWater)
    {
        AnimationUpdateAccumulator = 0.0f;
        return;
    }

    AnimationUpdateAccumulator += DeltaTime;
    if (AnimationUpdateAccumulator < FMath::Max(0.02f, AnimationUpdateInterval))
    {
        return;
    }
    AnimationUpdateAccumulator = 0.0f;

    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        const FVector Velocity = Character->GetVelocity();
        const float HorizontalSpeed = FVector(Velocity.X, Velocity.Y, 0.0f).Size();
        OnSwimAnimationUpdate.Broadcast(HorizontalSpeed, Velocity.Z, bUnderwater);
    }
}

void UHorizonWaterInteractionComponent::UpdateUnderwaterPostProcess()
{
    TargetPostProcessBlend = bUnderwater ? FMath::Clamp(UnderwaterEffectBlend, 0.0f, 1.0f) : 0.0f;
}

void UHorizonWaterInteractionComponent::UpdatePostProcessTransition(float DeltaTime)
{
    if (UnderwaterPostProcess)
    {
        UnderwaterPostProcess->BlendWeight = FMath::FInterpTo(
            UnderwaterPostProcess->BlendWeight,
            TargetPostProcessBlend,
            DeltaTime,
            FMath::Max(0.1f, PostProcessTransitionSpeed));
    }
}

void UHorizonWaterInteractionComponent::UpdateWaterState()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    UWorld* World = GetWorld();
    if (!Character || !World)
    {
        return;
    }

    const FVector Position = Character->GetActorLocation();
    AHorizonWaterBody* FoundBody = nullptr;
    float FoundDepth = 0.0f;

    if (CurrentWaterBody.IsValid() && CurrentWaterBody->ContainsWorldPoint(Position))
    {
        const float SurfaceZ = CurrentWaterBody->GetWaterSurfaceHeight();
        if (Position.Z <= SurfaceZ + SurfaceTolerance && Position.Z >= SurfaceZ - CurrentWaterBody->Depth)
        {
            FoundBody = CurrentWaterBody.Get();
            FoundDepth = FMath::Max(0.0f, SurfaceZ - Position.Z);
        }
    }

    if (!FoundBody)
    {
        TArray<AActor*> WaterActors;
        World->GetActorsOfClass(AHorizonWaterBody::StaticClass(), WaterActors);
        for (AActor* Actor : WaterActors)
        {
            AHorizonWaterBody* Candidate = Cast<AHorizonWaterBody>(Actor);
            if (!Candidate || !Candidate->ContainsWorldPoint(Position))
            {
                continue;
            }

            const float SurfaceZ = Candidate->GetWaterSurfaceHeight();
            if (Position.Z <= SurfaceZ + SurfaceTolerance && Position.Z >= SurfaceZ - Candidate->Depth)
            {
                FoundBody = Candidate;
                FoundDepth = FMath::Max(0.0f, SurfaceZ - Position.Z);
                break;
            }
        }
    }

    const bool bWasInWater = bInWater;
    const bool bWasUnderwater = bUnderwater;
    const bool bWasNearSurface = bNearSurface;
    const bool bNewInWater = FoundBody != nullptr;
    const bool bNewUnderwater = bNewInWater && FoundDepth > UnderwaterThreshold;
    const bool bNewNearSurface = bNewInWater && FoundDepth <= FMath::Max(10.0f, SurfaceTransitionDepth);
    const bool bStateChanged = (bNewInWater != bInWater) || (bNewUnderwater != bUnderwater);

    if (bNewInWater != bInWater)
    {
        if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
        {
            if (bNewInWater)
            {
                Movement->MaxSwimSpeed = SwimSpeed;
                Movement->SetMovementMode(MOVE_Swimming);
            }
            else if (Movement->MovementMode == MOVE_Swimming)
            {
                Movement->SetMovementMode(MOVE_Walking);
            }
        }
    }

    CurrentWaterBody = FoundBody;
    bInWater = bNewInWater;
    bUnderwater = bNewUnderwater;
    bNearSurface = bNewNearSurface;
    CurrentWaterDepth = FoundDepth;

    if (bNearSurface != bWasNearSurface)
    {
        OnWaterSurfaceChanged.Broadcast(bNearSurface, CurrentWaterDepth);
    }

    if (bDepthHoldActive && CurrentWaterBody.IsValid())
    {
        TargetWaterDepth = FMath::Clamp(TargetWaterDepth, 0.0f, FMath::Max(0.0f, CurrentWaterBody->Depth));
    }

    if (bStateChanged)
    {
        UpdateUnderwaterPostProcess();
        UpdateWaterAudio(bWasInWater, bWasUnderwater);
        OnWaterStateChanged.Broadcast(bInWater, bUnderwater);
    }
}
