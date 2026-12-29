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

    StreetLightPoles = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("StreetLightPoles"));
    StreetLightPoles->SetupAttachment(SceneRoot);

    StreetLightArms = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("StreetLightArms"));
    StreetLightArms->SetupAttachment(SceneRoot);

    StreetLightHeads = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("StreetLightHeads"));
    StreetLightHeads->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        Roads->SetStaticMesh(CubeMesh.Object);
        Sidewalks->SetStaticMesh(CubeMesh.Object);
        Buildings->SetStaticMesh(CubeMesh.Object);
        StreetLightPoles->SetStaticMesh(CubeMesh.Object);
        StreetLightArms->SetStaticMesh(CubeMesh.Object);
        StreetLightHeads->SetStaticMesh(CubeMesh.Object);
    }

    Roads->SetMobility(EComponentMobility::Static);
    Sidewalks->SetMobility(EComponentMobility::Static);
    Buildings->SetMobility(EComponentMobility::Static);
    StreetLightPoles->SetMobility(EComponentMobility::Static);
    StreetLightArms->SetMobility(EComponentMobility::Static);
    StreetLightHeads->SetMobility(EComponentMobility::Static);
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
    if (!Roads || !Sidewalks || !Buildings || !StreetLightPoles || !StreetLightArms || !StreetLightHeads)
    {
        return;
    }

    Roads->ClearInstances();
    Sidewalks->ClearInstances();
    Buildings->ClearInstances();
    StreetLightPoles->ClearInstances();
    StreetLightArms->ClearInstances();
    StreetLightHeads->ClearInstances();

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


    // Instanced streetlight geometry: poles, short arms and lamp housings.
    // Actual illumination is intentionally left to the level's baked/stationary lighting setup.
    if (bGenerateStreetLights)
    {
        const float SafeSpacing = FMath::Max(300.0f, StreetLightSpacing);
        const float CurbOffset = SafeStreetWidth * 0.5f + SidewalkWidth + 45.0f;
        const int32 LampCount = FMath::Max(1, FMath::FloorToInt(CitySpan / SafeSpacing));

        for (int32 StreetIndex = 0; StreetIndex <= SafeBlockCount; ++StreetIndex)
        {
            const float StreetCoordinate = -HalfSpan + SafeStreetWidth * 0.5f
                + StreetIndex * (SafeBlockSize + SafeStreetWidth);

            for (int32 LampIndex = 0; LampIndex <= LampCount; ++LampIndex)
            {
                const float Along = -HalfSpan + (CitySpan * LampIndex / LampCount);

                for (const float Sign : {-1.0f, 1.0f})
                {
                    const FVector NSPosition(StreetCoordinate + Sign * CurbOffset, Along, 0.0f);
                    AddBox(StreetLightPoles, NSPosition + FVector(0.0f, 0.0f, 190.0f), FVector(12.0f, 12.0f, 380.0f));
                    AddBox(StreetLightArms, NSPosition + FVector(-Sign * 42.0f, 0.0f, 365.0f), FVector(100.0f, 12.0f, 12.0f));
                    AddBox(StreetLightHeads, NSPosition + FVector(-Sign * 88.0f, 0.0f, 355.0f), FVector(48.0f, 34.0f, 14.0f));

                    const FVector EWPosition(Along, StreetCoordinate + Sign * CurbOffset, 0.0f);
                    AddBox(StreetLightPoles, EWPosition + FVector(0.0f, 0.0f, 190.0f), FVector(12.0f, 12.0f, 380.0f));
                    AddBox(StreetLightArms, EWPosition + FVector(0.0f, -Sign * 42.0f, 365.0f), FVector(12.0f, 100.0f, 12.0f));
                    AddBox(StreetLightHeads, EWPosition + FVector(0.0f, -Sign * 88.0f, 355.0f), FVector(34.0f, 48.0f, 14.0f));
                }
            }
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
