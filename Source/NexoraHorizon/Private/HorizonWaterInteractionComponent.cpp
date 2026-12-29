#include "HorizonWaterInteractionComponent.h"

#include "HorizonWaterBody.h"
#include "Components/PostProcessComponent.h"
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
    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    Character->AddMovementInput(ForwardDirection, FMath::Clamp(Forward, -1.0f, 1.0f));
    Character->AddMovementInput(RightDirection, FMath::Clamp(Right, -1.0f, 1.0f));
    Character->AddMovementInput(FVector::UpVector, FMath::Clamp(Vertical, -1.0f, 1.0f));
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

void UHorizonWaterInteractionComponent::UpdateUnderwaterPostProcess()
{
    if (UnderwaterPostProcess)
    {
        UnderwaterPostProcess->BlendWeight = bUnderwater ? FMath::Clamp(UnderwaterEffectBlend, 0.0f, 1.0f) : 0.0f;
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

    const bool bNewInWater = FoundBody != nullptr;
    const bool bNewUnderwater = bNewInWater && FoundDepth > UnderwaterThreshold;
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
    CurrentWaterDepth = FoundDepth;

    if (bStateChanged)
    {
        UpdateUnderwaterPostProcess();
        OnWaterStateChanged.Broadcast(bInWater, bUnderwater);
    }
}
