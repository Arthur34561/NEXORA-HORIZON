#include "HorizonTrafficVehicle.h"

#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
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
    bool bMustStop = TrafficLight && TrafficLight->ShouldStopForTraffic(
        GetActorLocation(), Forward, StopDetectionDistance);

    float TargetSpeed = FMath::Max(0.0f, CruiseSpeed);
    bool bObstacleRequiresBraking = false;

    if (bEnableObstacleAvoidance && GetWorld())
    {
        const FVector ActorLocation = GetActorLocation();
        const FVector TraceStart = ActorLocation + Forward * 100.0f;
        const FVector TraceEnd = ActorLocation + Forward * FMath::Max(100.0f, ObstacleDetectionDistance);

        FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(HorizonTrafficObstacleCheck), false);
        QueryParams.AddIgnoredActor(this);

        FHitResult Hit;
        const FCollisionShape Shape = FCollisionShape::MakeSphere(FMath::Max(10.0f, ObstacleCheckRadius));
        const bool bHitObstacle = GetWorld()->SweepSingleByChannel(
            Hit, TraceStart, TraceEnd, FQuat::Identity, ECC_Visibility, Shape, QueryParams);

        if (bHitObstacle && Hit.GetActor())
        {
            const float ForwardDistance = FVector::DotProduct(Hit.ImpactPoint - ActorLocation, Forward);
            if (ForwardDistance > 0.0f && ForwardDistance <= ObstacleDetectionDistance)
            {
                if (const AHorizonTrafficVehicle* OtherVehicle = Cast<AHorizonTrafficVehicle>(Hit.GetActor()))
                {
                    const float DirectionAlignment = FVector::DotProduct(
                        Forward, OtherVehicle->GetActorForwardVector());

                    if (DirectionAlignment > 0.5f)
                    {
                        const float SafeGap = FMath::Max(0.0f, MinimumFollowingDistance);
                        const float AvailableGap = FMath::Max(0.0f, ForwardDistance - SafeGap);
                        const float FollowRange = FMath::Max(1.0f, ObstacleDetectionDistance - SafeGap);
                        const float GapAlpha = FMath::Clamp(AvailableGap / FollowRange, 0.0f, 1.0f);
                        const float LeaderSpeed = OtherVehicle->GetCurrentSpeed();
                        const float GapLimitedSpeed = FMath::Min(
                            CruiseSpeed,
                            LeaderSpeed + (CruiseSpeed - LeaderSpeed) * GapAlpha);
                        TargetSpeed = FMath::Min(
                            TargetSpeed,
                            FMath::Max(0.0f, GapLimitedSpeed * FollowingSpeedFactor));
                        bObstacleRequiresBraking = TargetSpeed < CurrentSpeed;
                    }
                    else
                    {
                        TargetSpeed = 0.0f;
                        bObstacleRequiresBraking = true;
                    }
                }
                else
                {
                    // Static or other blocking actors are treated as obstacles.
                    TargetSpeed = 0.0f;
                    bObstacleRequiresBraking = true;
                }
            }
        }
    }

    if (bMustStop)
    {
        TargetSpeed = 0.0f;
    }

    const bool bShouldBrake = bMustStop || bObstacleRequiresBraking || TargetSpeed < CurrentSpeed;
    const float Rate = bShouldBrake
        ? FMath::Max(0.0f, BrakeDeceleration)
        : FMath::Max(0.0f, Acceleration);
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
