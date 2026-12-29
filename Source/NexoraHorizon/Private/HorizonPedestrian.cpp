#include "HorizonPedestrian.h"

#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "HorizonPedestrianSignal.h"

AHorizonPedestrian::AHorizonPedestrian()
{
    PrimaryActorTick.bCanEverTick = true;
    PedestrianMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestrianMesh"));
    SetRootComponent(PedestrianMesh);
    PedestrianMesh->SetCollisionProfileName(TEXT("BlockAll"));
    PedestrianMesh->SetSimulatePhysics(false);
}

void AHorizonPedestrian::BeginPlay()
{
    Super::BeginPlay();
    RouteDistance = FMath::Max(0.0f, RouteStartDistance);

    if (WalkingRoute)
    {
        const float RouteLength = WalkingRoute->GetSplineLength();
        RouteDistance = WalkingRoute->IsClosedLoop()
            ? FMath::Fmod(RouteDistance, FMath::Max(1.0f, RouteLength))
            : FMath::Min(RouteDistance, RouteLength);

        const FVector Position = WalkingRoute->GetLocationAtDistanceAlongSpline(
            RouteDistance, ESplineCoordinateSpace::World);
        const FRotator Rotation = WalkingRoute->GetRotationAtDistanceAlongSpline(
            RouteDistance, ESplineCoordinateSpace::World);
        SetActorLocationAndRotation(Position, Rotation);
    }
}

void AHorizonPedestrian::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!WalkingRoute || DeltaSeconds <= 0.0f)
    {
        return;
    }

    bool bMustWait = false;
    if (IsValid(CrossingSignal) &&
        CrossingSignal->GetPedestrianState() != EHorizonPedestrianSignalState::Walk)
    {
        const FVector Forward = GetActorForwardVector();
        const FVector ToSignal = CrossingSignal->GetActorLocation() - GetActorLocation();
        const float ForwardDistance = FVector::DotProduct(ToSignal, Forward);

        if (ForwardDistance >= 0.0f && ForwardDistance <= FMath::Max(0.0f, SignalDetectionDistance))
        {
            const FVector Lateral = ToSignal - Forward * ForwardDistance;
            bMustWait = Lateral.Size() <= 220.0f;
        }
    }

    const float TargetSpeed = bMustWait ? 0.0f : FMath::Max(0.0f, WalkSpeed);
    CurrentWalkSpeed = FMath::FInterpConstantTo(
        CurrentWalkSpeed, TargetSpeed, DeltaSeconds, FMath::Max(0.0f, Acceleration));

    if (CurrentWalkSpeed <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    const float RouteLength = WalkingRoute->GetSplineLength();
    if (RouteLength <= KINDA_SMALL_NUMBER)
    {
        CurrentWalkSpeed = 0.0f;
        return;
    }

    RouteDistance += CurrentWalkSpeed * DeltaSeconds;
    if (WalkingRoute->IsClosedLoop())
    {
        RouteDistance = FMath::Fmod(RouteDistance, RouteLength);
    }
    else
    {
        RouteDistance = FMath::Min(RouteDistance, RouteLength);
        if (RouteDistance >= RouteLength)
        {
            CurrentWalkSpeed = 0.0f;
        }
    }

    const FVector Position = WalkingRoute->GetLocationAtDistanceAlongSpline(
        RouteDistance, ESplineCoordinateSpace::World);
    const FRotator Rotation = WalkingRoute->GetRotationAtDistanceAlongSpline(
        RouteDistance, ESplineCoordinateSpace::World);
    SetActorLocationAndRotation(Position, Rotation, false, nullptr, ETeleportType::None);
}
