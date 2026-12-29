#include "HorizonPedestrianSpawner.h"

#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include "HorizonPedestrian.h"

AHorizonPedestrianSpawner::AHorizonPedestrianSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AHorizonPedestrianSpawner::BeginPlay()
{
    Super::BeginPlay();
    if (!IsValid(SpawnRoute) || !PedestrianClass || !GetWorld())
    {
        return;
    }

    const float RouteLength = SpawnRoute->GetSplineLength();
    if (RouteLength <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    FRandomStream Random(RandomSeed);
    const int32 SafeCount = FMath::Clamp(PedestrianCount, 0, 40);

    for (int32 Index = 0; Index < SafeCount; ++Index)
    {
        const float Distance = FirstSpawnDistance + Index * FMath::Max(50.0f, SpawnSpacing);
        const float ClampedDistance = SpawnRoute->IsClosedLoop()
            ? FMath::Fmod(Distance, RouteLength)
            : FMath::Clamp(Distance, 0.0f, RouteLength);

        const FVector BasePosition = SpawnRoute->GetLocationAtDistanceAlongSpline(
            ClampedDistance, ESplineCoordinateSpace::World);
        const FRotator Rotation = SpawnRoute->GetRotationAtDistanceAlongSpline(
            ClampedDistance, ESplineCoordinateSpace::World);
        const FVector Right = FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y);
        const float SideOffset = Random.FRandRange(-LateralJitter, LateralJitter);
        const FVector SpawnLocation = BasePosition + Right * SideOffset;

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        AHorizonPedestrian* Pedestrian = GetWorld()->SpawnActor<AHorizonPedestrian>(
            PedestrianClass, SpawnLocation, Rotation, SpawnParams);

        if (IsValid(Pedestrian))
        {
            Pedestrian->InitializePedestrian(SpawnRoute, ClampedDistance);
        }
    }
}
