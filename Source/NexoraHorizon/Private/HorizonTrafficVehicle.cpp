#include "HorizonTrafficVehicle.h"

#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "HorizonTrafficLight.h"

AHorizonTrafficVehicle::AHorizonTrafficVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrafficVehicleMesh"));
    SetRootComponent(VehicleMesh);
    VehicleMesh->SetCollisionProfileName(TEXT("BlockAll"));
    VehicleMesh->SetSimulatePhysics(false);
}

void AHorizonTrafficVehicle::BeginPlay()
{
    Super::BeginPlay();
    RouteDistance = FMath::Max(0.0f, RouteStartDistance);
    if (Route)
    {
        const FVector Position = Route->GetLocationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World);
        const FRotator Rotation = Route->GetRotationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World);
        SetActorLocationAndRotation(Position, Rotation);
    }
}

void AHorizonTrafficVehicle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!Route || DeltaSeconds <= 0.0f)
    {
        return;
    }

    const FVector Forward = GetActorForwardVector();
    const bool bMustStop = TrafficLight && TrafficLight->ShouldStopForTraffic(
        GetActorLocation(), Forward, StopDetectionDistance);

    const float TargetSpeed = bMustStop ? 0.0f : FMath::Max(0.0f, CruiseSpeed);
    const float Rate = bMustStop ? FMath::Max(0.0f, BrakeDeceleration) : FMath::Max(0.0f, Acceleration);
    CurrentSpeed = FMath::FInterpConstantTo(CurrentSpeed, TargetSpeed, DeltaSeconds, Rate);

    if (CurrentSpeed <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    RouteDistance += CurrentSpeed * DeltaSeconds;
    const float RouteLength = Route->GetSplineLength();
    if (RouteLength <= KINDA_SMALL_NUMBER)
    {
        CurrentSpeed = 0.0f;
        return;
    }

    if (Route->IsClosedLoop())
    {
        RouteDistance = FMath::Fmod(RouteDistance, RouteLength);
    }
    else
    {
        RouteDistance = FMath::Min(RouteDistance, RouteLength);
        if (RouteDistance >= RouteLength)
        {
            CurrentSpeed = 0.0f;
        }
    }

    const FVector Position = Route->GetLocationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World);
    const FRotator Rotation = Route->GetRotationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World);
    SetActorLocationAndRotation(Position, Rotation, false, nullptr, ETeleportType::None);
}
