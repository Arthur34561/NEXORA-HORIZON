#include "HorizonPedestrianSignal.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AHorizonPedestrianSignal::AHorizonPedestrianSignal()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    SignalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestrianSignalMesh"));
    SignalMesh->SetupAttachment(SceneRoot);
    SignalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHorizonPedestrianSignal::BeginPlay()
{
    Super::BeginPlay();
    SignalState = InitialState;
}

void AHorizonPedestrianSignal::SetPedestrianState(EHorizonPedestrianSignalState NewState)
{
    SignalState = NewState;
}
