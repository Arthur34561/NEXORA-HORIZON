#include "HorizonHouseInterior.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHorizonHouseInterior::AHorizonHouseInterior()
{
    PrimaryActorTick.bCanEverTick = false;

    RoomGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("RoomGeometry"));
    SetRootComponent(RoomGeometry);
    RoomGeometry->SetMobility(EComponentMobility::Movable);
    RoomGeometry->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    RoomGeometry->SetCollisionProfileName(TEXT("BlockAll"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        RoomGeometry->SetStaticMesh(CubeMesh.Object);
    }
}

void AHorizonHouseInterior::BeginPlay()
{
    Super::BeginPlay();
    BuildRoom();
}

void AHorizonHouseInterior::AddBox(const FVector& Center, const FVector& Size)
{
    if (!RoomGeometry || !RoomGeometry->GetStaticMesh())
    {
        return;
    }

    const FVector SafeSize(
        FMath::Max(1.0f, Size.X),
        FMath::Max(1.0f, Size.Y),
        FMath::Max(1.0f, Size.Z));

    RoomGeometry->AddInstance(FTransform(FRotator::ZeroRotator, Center, SafeSize / 100.0f));
}

void AHorizonHouseInterior::BuildRoom()
{
    if (!RoomGeometry || !RoomGeometry->GetStaticMesh() || RoomGeometry->GetInstanceCount() > 0)
    {
        return;
    }

    // A compact placeholder room: floor, four walls, ceiling and basic furniture.
    // Replace these cube instances with authored modular meshes during the art pass.
    AddBox(FVector(0.0f, 0.0f, 5.0f), FVector(600.0f, 600.0f, 10.0f));
    AddBox(FVector(0.0f, -290.0f, 145.0f), FVector(600.0f, 20.0f, 280.0f));
    AddBox(FVector(0.0f, 290.0f, 145.0f), FVector(600.0f, 20.0f, 280.0f));
    AddBox(FVector(-290.0f, 0.0f, 145.0f), FVector(20.0f, 600.0f, 280.0f));
    AddBox(FVector(290.0f, 0.0f, 145.0f), FVector(20.0f, 600.0f, 280.0f));
    AddBox(FVector(0.0f, 0.0f, 285.0f), FVector(600.0f, 600.0f, 10.0f));

    // Placeholder bed, table, seating and storage.
    AddBox(FVector(-145.0f, 145.0f, 35.0f), FVector(210.0f, 110.0f, 60.0f));
    AddBox(FVector(105.0f, -90.0f, 38.0f), FVector(130.0f, 90.0f, 76.0f));
    AddBox(FVector(105.0f, -90.0f, 82.0f), FVector(150.0f, 110.0f, 12.0f));
    AddBox(FVector(180.0f, 170.0f, 65.0f), FVector(90.0f, 90.0f, 130.0f));
}
