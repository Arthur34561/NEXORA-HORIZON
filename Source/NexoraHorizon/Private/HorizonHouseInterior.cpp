#include "HorizonHouseInterior.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHorizonHouseInterior::AHorizonHouseInterior()
{
    PrimaryActorTick.bCanEverTick = false;

    StructureGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("StructureGeometry"));
    SetRootComponent(StructureGeometry);
    StructureGeometry->SetMobility(EComponentMobility::Movable);
    StructureGeometry->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    StructureGeometry->SetCollisionProfileName(TEXT("BlockAll"));

    FurnitureGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("FurnitureGeometry"));
    FurnitureGeometry->SetupAttachment(StructureGeometry);
    FurnitureGeometry->SetMobility(EComponentMobility::Movable);
    FurnitureGeometry->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        StructureGeometry->SetStaticMesh(CubeMesh.Object);
        FurnitureGeometry->SetStaticMesh(CubeMesh.Object);
    }
}

void AHorizonHouseInterior::BeginPlay()
{
    Super::BeginPlay();
    BuildRoom();
}

void AHorizonHouseInterior::AddBox(
    UHierarchicalInstancedStaticMeshComponent* Component,
    const FVector& Center,
    const FVector& Size)
{
    if (!Component || !Component->GetStaticMesh())
    {
        return;
    }

    const FVector SafeSize(
        FMath::Max(1.0f, Size.X),
        FMath::Max(1.0f, Size.Y),
        FMath::Max(1.0f, Size.Z));

    Component->AddInstance(FTransform(FRotator::ZeroRotator, Center, SafeSize / 100.0f));
}

void AHorizonHouseInterior::BuildRoom()
{
    if (!StructureGeometry || !FurnitureGeometry
        || !StructureGeometry->GetStaticMesh() || StructureGeometry->GetInstanceCount() > 0)
    {
        return;
    }

    // Main room shell. The front wall has a central doorway facing -Y.
    AddBox(StructureGeometry, FVector(0.0f, 0.0f, 5.0f), FVector(600.0f, 600.0f, 10.0f));
    AddBox(StructureGeometry, FVector(-290.0f, 0.0f, 145.0f), FVector(20.0f, 600.0f, 280.0f));
    AddBox(StructureGeometry, FVector(290.0f, 0.0f, 145.0f), FVector(20.0f, 600.0f, 280.0f));
    AddBox(StructureGeometry, FVector(0.0f, 290.0f, 145.0f), FVector(600.0f, 20.0f, 280.0f));
    AddBox(StructureGeometry, FVector(-235.0f, -290.0f, 145.0f), FVector(130.0f, 20.0f, 280.0f));
    AddBox(StructureGeometry, FVector(235.0f, -290.0f, 145.0f), FVector(130.0f, 20.0f, 280.0f));
    AddBox(StructureGeometry, FVector(0.0f, -290.0f, 260.0f), FVector(340.0f, 20.0f, 40.0f));

    // Room dividers leave wide passages so the interior remains navigable.
    AddBox(StructureGeometry, FVector(-90.0f, 115.0f, 105.0f), FVector(18.0f, 350.0f, 210.0f));
    AddBox(StructureGeometry, FVector(105.0f, 65.0f, 105.0f), FVector(350.0f, 18.0f, 210.0f));
    AddBox(StructureGeometry, FVector(-190.0f, -65.0f, 105.0f), FVector(200.0f, 18.0f, 210.0f));

    // Bedroom: bed frame, mattress, pillow and wardrobe.
    AddBox(FurnitureGeometry, FVector(-185.0f, 175.0f, 22.0f), FVector(190.0f, 110.0f, 34.0f));
    AddBox(FurnitureGeometry, FVector(-185.0f, 175.0f, 43.0f), FVector(180.0f, 100.0f, 18.0f));
    AddBox(FurnitureGeometry, FVector(-245.0f, 175.0f, 56.0f), FVector(45.0f, 75.0f, 10.0f));
    AddBox(FurnitureGeometry, FVector(-245.0f, 235.0f, 95.0f), FVector(65.0f, 85.0f, 190.0f));

    // Kitchen: counter, sink, stove and refrigerator.
    AddBox(FurnitureGeometry, FVector(195.0f, 215.0f, 48.0f), FVector(150.0f, 65.0f, 96.0f));
    AddBox(FurnitureGeometry, FVector(195.0f, 215.0f, 100.0f), FVector(155.0f, 70.0f, 8.0f));
    AddBox(FurnitureGeometry, FVector(245.0f, 125.0f, 95.0f), FVector(70.0f, 75.0f, 190.0f));
    AddBox(FurnitureGeometry, FVector(140.0f, 215.0f, 102.0f), FVector(55.0f, 48.0f, 5.0f));

    // Living room: sofa, low table and television stand.
    AddBox(FurnitureGeometry, FVector(120.0f, -180.0f, 35.0f), FVector(190.0f, 65.0f, 70.0f));
    AddBox(FurnitureGeometry, FVector(120.0f, -205.0f, 75.0f), FVector(190.0f, 18.0f, 80.0f));
    AddBox(FurnitureGeometry, FVector(105.0f, -45.0f, 22.0f), FVector(110.0f, 65.0f, 44.0f));
    AddBox(FurnitureGeometry, FVector(250.0f, -55.0f, 70.0f), FVector(45.0f, 18.0f, 140.0f));

    // Bathroom: compact shower tray, basin and toilet block.
    AddBox(FurnitureGeometry, FVector(-205.0f, -190.0f, 8.0f), FVector(115.0f, 115.0f, 16.0f));
    AddBox(FurnitureGeometry, FVector(-205.0f, -190.0f, 95.0f), FVector(115.0f, 12.0f, 190.0f));
    AddBox(FurnitureGeometry, FVector(-255.0f, -65.0f, 45.0f), FVector(55.0f, 45.0f, 90.0f));
    AddBox(FurnitureGeometry, FVector(-155.0f, -65.0f, 25.0f), FVector(45.0f, 55.0f, 50.0f));

    // Dining table and chairs near the kitchen/living transition.
    AddBox(FurnitureGeometry, FVector(5.0f, 125.0f, 55.0f), FVector(120.0f, 75.0f, 10.0f));
    AddBox(FurnitureGeometry, FVector(-45.0f, 125.0f, 28.0f), FVector(18.0f, 18.0f, 56.0f));
    AddBox(FurnitureGeometry, FVector(55.0f, 125.0f, 28.0f), FVector(18.0f, 18.0f, 56.0f));
}
