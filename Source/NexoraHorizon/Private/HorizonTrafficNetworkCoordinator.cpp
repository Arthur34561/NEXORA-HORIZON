#include "HorizonTrafficNetworkCoordinator.h"

#include "HorizonIntersectionController.h"

AHorizonTrafficNetworkCoordinator::AHorizonTrafficNetworkCoordinator()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AHorizonTrafficNetworkCoordinator::BeginPlay()
{
    Super::BeginPlay();
}

void AHorizonTrafficNetworkCoordinator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bOffsetsApplied)
    {
        SetActorTickEnabled(false);
        return;
    }

    // Apply on the first tick so every intersection has completed BeginPlay.
    for (const FHorizonIntersectionOffset& Entry : Intersections)
    {
        if (IsValid(Entry.Controller))
        {
            Entry.Controller->SetNetworkOffset(Entry.OffsetSeconds);
        }
    }

    bOffsetsApplied = true;
    SetActorTickEnabled(false);
}
