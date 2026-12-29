#include "HorizonCityGenerator.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHorizonCityGenerator::AHorizonCityGenerator()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Roads = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("RoadInstances"));
    Roads->SetupAttachment(SceneRoot);

    Sidewalks = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("SidewalkInstances"));
    Sidewalks->SetupAttachment(SceneRoot);

    Buildings = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("BuildingInstances"));
    Buildings->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        Roads->SetStaticMesh(CubeMesh.Object);
        Sidewalks->SetStaticMesh(CubeMesh.Object);
        Buildings->SetStaticMesh(CubeMesh.Object);
    }

    Roads->SetMobility(EComponentMobility::Static);
    Sidewalks->SetMobility(EComponentMobility::Static);
    Buildings->SetMobility(EComponentMobility::Static);
}

void AHorizonCityGenerator::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    GenerateCity();
}

void AHorizonCityGenerator::AddBox(UHierarchicalInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const
{
    if (!Component || !Component->GetStaticMesh())
    {
        return;
    }

    const FVector SafeSize(
        FMath::Max(1.0f, Size.X),
        FMath::Max(1.0f, Size.Y),
        FMath::Max(1.0f, Size.Z));

    const FTransform InstanceTransform(
        FRotator::ZeroRotator,
        Center,
        SafeSize / 100.0f);

    Component->AddInstance(InstanceTransform);
}

void AHorizonCityGenerator::GenerateCity()
{
    if (!Roads || !Sidewalks || !Buildings)
    {
        return;
    }

    Roads->ClearInstances();
    Sidewalks->ClearInstances();
    Buildings->ClearInstances();

    const int32 SafeBlockCount = FMath::Clamp(BlocksPerSide, 1, 20);
    const float SafeBlockSize = FMath::Max(500.0f, BlockSize);
    const float SafeStreetWidth = FMath::Max(100.0f, StreetWidth);
    const float CitySpan = SafeBlockCount * SafeBlockSize + (SafeBlockCount + 1) * SafeStreetWidth;
    const float HalfSpan = CitySpan * 0.5f;
    const float RoadLength = CitySpan + SafeStreetWidth;
    const float SidewalkWidth = 28.0f;
    const float SidewalkHeight = 12.0f;

    // Continuous north-south and east-west roads.
    for (int32 StreetIndex = 0; StreetIndex <= SafeBlockCount; ++StreetIndex)
    {
        const float Offset = -HalfSpan + SafeStreetWidth * 0.5f
            + StreetIndex * (SafeBlockSize + SafeStreetWidth);

        AddBox(Roads, FVector(Offset, 0.0f, -5.0f), FVector(SafeStreetWidth, RoadLength, 10.0f));
        AddBox(Roads, FVector(0.0f, Offset, -5.0f), FVector(RoadLength, SafeStreetWidth, 10.0f));

        const float SideOffset = SafeStreetWidth * 0.5f + SidewalkWidth * 0.5f;
        for (const float Sign : {-1.0f, 1.0f})
        {
            AddBox(Sidewalks, FVector(Offset + Sign * SideOffset, 0.0f, 6.0f),
                FVector(SidewalkWidth, RoadLength, SidewalkHeight));
            AddBox(Sidewalks, FVector(0.0f, Offset + Sign * SideOffset, 6.0f),
                FVector(RoadLength, SidewalkWidth, SidewalkHeight));
        }
    }

    // One randomized greybox building per block.
    FRandomStream Random(RandomSeed);
    const float BuildingFootprint = SafeBlockSize * 0.62f;
    for (int32 X = 0; X < SafeBlockCount; ++X)
    {
        for (int32 Y = 0; Y < SafeBlockCount; ++Y)
        {
            const float CenterX = -HalfSpan + SafeStreetWidth + SafeBlockSize * 0.5f
                + X * (SafeBlockSize + SafeStreetWidth);
            const float CenterY = -HalfSpan + SafeStreetWidth + SafeBlockSize * 0.5f
                + Y * (SafeBlockSize + SafeStreetWidth);

            const float WidthX = Random.FRandRange(BuildingFootprint * 0.65f, BuildingFootprint);
            const float WidthY = Random.FRandRange(BuildingFootprint * 0.65f, BuildingFootprint);
            const float Height = Random.FRandRange(
                FMath::Min(MinBuildingHeight, MaxBuildingHeight),
                FMath::Max(MinBuildingHeight, MaxBuildingHeight));

            AddBox(Buildings, FVector(CenterX, CenterY, Height * 0.5f + 12.0f),
                FVector(WidthX, WidthY, Height));
        }
    }
}
