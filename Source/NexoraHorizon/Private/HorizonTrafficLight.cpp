#include "HorizonTrafficLight.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AHorizonTrafficLight::AHorizonTrafficLight()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    SignalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SignalMesh"));
    SignalMesh->SetupAttachment(SceneRoot);
    SignalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHorizonTrafficLight::BeginPlay()
{
    Super::BeginPlay();
    if (!bExternallyControlled)
    {
        SignalState = bStartGreen ? EHorizonTrafficSignal::Green : EHorizonTrafficSignal::Red;
        PhaseTime = 0.0f;
    }
}

void AHorizonTrafficLight::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bExternallyControlled)
    {
        return;
    }

    PhaseTime += DeltaSeconds;
    const float Duration = SignalState == EHorizonTrafficSignal::Green
        ? FMath::Max(1.0f, GreenDuration)
        : SignalState == EHorizonTrafficSignal::Yellow
            ? FMath::Max(1.0f, YellowDuration)
            : FMath::Max(1.0f, RedDuration);

    if (PhaseTime >= Duration)
    {
        PhaseTime = 0.0f;
        AdvanceSignal();
    }
}

void AHorizonTrafficLight::AdvanceSignal()
{
    switch (SignalState)
    {
        case EHorizonTrafficSignal::Green: SignalState = EHorizonTrafficSignal::Yellow; break;
        case EHorizonTrafficSignal::Yellow: SignalState = EHorizonTrafficSignal::Red; break;
        default: SignalState = EHorizonTrafficSignal::Green; break;
    }
}

void AHorizonTrafficLight::SetCoordinatedSignal(EHorizonTrafficSignal NewState)
{
    bExternallyControlled = true;
    PhaseTime = 0.0f;
    SignalState = NewState;
}

bool AHorizonTrafficLight::ShouldStopForTraffic(const FVector& VehicleLocation, const FVector& VehicleForward, float DetectionDistance) const
{
    if (SignalState == EHorizonTrafficSignal::Green)
    {
        return false;
    }

    const FVector ToSignal = GetActorLocation() - VehicleLocation;
    const float ForwardDistance = FVector::DotProduct(ToSignal, VehicleForward.GetSafeNormal());
    if (ForwardDistance < 0.0f || ForwardDistance > FMath::Max(0.0f, DetectionDistance))
    {
        return false;
    }

    const FVector Lateral = ToSignal - VehicleForward.GetSafeNormal() * ForwardDistance;
    return Lateral.Size() <= 450.0f;
}
