#include "HorizonPedestrian.h"

#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "HorizonPedestrianSignal.h"

AHorizonPedestrian::AHorizonPedestrian()
{
    PrimaryActorTick.bCanEverTick = true;
    PedestrianMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestrianMesh"));
    SetRootComponent(PedestrianMesh);
    PedestrianMesh->SetCollisionProfileName(TEXT("BlockAll"));
    PedestrianMesh->SetSimulatePhysics(false);
}

void AHorizonPedestrian::InitializePedestrian(USplineComponent* InitialRoute, float StartDistance)
{
    WalkingRoute = InitialRoute;
    RouteStartDistance = FMath::Max(0.0f, StartDistance);
    RouteDistance = RouteStartDistance;
    if (IsValid(WalkingRoute))
    {
        const float Length = WalkingRoute->GetSplineLength();
        RouteDistance = WalkingRoute->IsClosedLoop()
            ? FMath::Fmod(RouteDistance, FMath::Max(1.0f, Length))
            : FMath::Min(RouteDistance, Length);
        SetActorLocationAndRotation(
            WalkingRoute->GetLocationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World),
            WalkingRoute->GetRotationAtDistanceAlongSpline(RouteDistance, ESplineCoordinateSpace::World));
    }
}

void AHorizonPedestrian::BeginPlay()
{
    Super::BeginPlay();
    RouteRandom.Initialize(GetUniqueID());
    if (!WalkingRoute && AlternativeRoutes.Num() > 0)
    {
        SelectAlternativeRoute();
    }
    InitializePedestrian(WalkingRoute, RouteStartDistance);
}

void AHorizonPedestrian::SelectAlternativeRoute()
{
    TArray<USplineComponent*> ValidRoutes;
    for (USplineComponent* Candidate : AlternativeRoutes)
    {
        if (IsValid(Candidate) && Candidate != WalkingRoute)
        {
            ValidRoutes.Add(Candidate);
        }
    }

    if (ValidRoutes.Num() == 0)
    {
        return;
    }

    WalkingRoute = ValidRoutes[RouteRandom.RandRange(0, ValidRoutes.Num() - 1)];
    RouteDistance = 0.0f;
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

    float TargetSpeed = FMath::Max(0.0f, WalkSpeed);
    bool bNeedsBraking = false;

    if (bEnableObstacleAvoidance && GetWorld())
    {
        const FVector Forward = GetActorForwardVector();
        const FVector Start = GetActorLocation() + Forward * 25.0f;
        const FVector End = GetActorLocation() + Forward * FMath::Max(50.0f, ObstacleDetectionDistance);
        FCollisionQueryParams Params(SCENE_QUERY_STAT(HorizonPedestrianAvoidance), false);
        Params.AddIgnoredActor(this);

        FHitResult Hit;
        const FCollisionShape Shape = FCollisionShape::MakeSphere(FMath::Max(10.0f, ObstacleCheckRadius));
        if (GetWorld()->SweepSingleByChannel(
            Hit, Start, End, FQuat::Identity, ECC_Visibility, Shape, Params) && Hit.GetActor())
        {
            const float Distance = FVector::DotProduct(Hit.ImpactPoint - GetActorLocation(), Forward);
            if (Distance > 0.0f && Distance <= ObstacleDetectionDistance)
            {
                if (const AHorizonPedestrian* Other = Cast<AHorizonPedestrian>(Hit.GetActor()))
                {
                    if (FVector::DotProduct(Forward, Other->GetActorForwardVector()) > 0.5f)
                    {
                        const float Gap = FMath::Max(0.0f, Distance - FollowingDistance);
                        const float Alpha = FMath::Clamp(
                            Gap / FMath::Max(1.0f, ObstacleDetectionDistance - FollowingDistance), 0.0f, 1.0f);
                        TargetSpeed = FMath::Min(
                            TargetSpeed,
                            Other->GetCurrentWalkSpeed() +
                            (WalkSpeed - Other->GetCurrentWalkSpeed()) * Alpha);
                    }
                    else
                    {
                        TargetSpeed = 0.0f;
                    }
                }
                else
                {
                    TargetSpeed = 0.0f;
                }
                bNeedsBraking = TargetSpeed < CurrentWalkSpeed;
            }
        }
    }

    if (bMustWait)
    {
        TargetSpeed = 0.0f;
    }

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
    else if (RouteDistance >= RouteLength)
    {
        SelectAlternativeRoute();
        if (!WalkingRoute || WalkingRoute->GetSplineLength() <= KINDA_SMALL_NUMBER)
        {
            CurrentWalkSpeed = 0.0f;
            return;
        }
        RouteDistance = 0.0f;
    }

    const FVector Position = WalkingRoute->GetLocationAtDistanceAlongSpline(
        RouteDistance, ESplineCoordinateSpace::World);
    const FRotator Rotation = WalkingRoute->GetRotationAtDistanceAlongSpline(
        RouteDistance, ESplineCoordinateSpace::World);
    SetActorLocationAndRotation(Position, Rotation, false, nullptr, ETeleportType::None);
}
