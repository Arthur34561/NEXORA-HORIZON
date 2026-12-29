#include "HorizonTerrainGenerator.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AHorizonTerrainGenerator::AHorizonTerrainGenerator()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    TerrainInstances = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("TerrainInstances"));
    TerrainInstances->SetupAttachment(SceneRoot);
    TerrainInstances->SetMobility(EComponentMobility::Static);
    TerrainInstances->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    TerrainInstances->SetCastShadow(true);
}

void AHorizonTerrainGenerator::ClearTerrain()
{
    if (TerrainInstances)
    {
        TerrainInstances->ClearInstances();
    }
}

float AHorizonTerrainGenerator::SampleHeightLocal(float LocalX, float LocalY) const
{
    const float SafeScale = FMath::Max(0.00001f, NoiseScale);
    const FVector2D P(LocalX * SafeScale, LocalY * SafeScale);
    const float Broad = FMath::PerlinNoise2D(P + FVector2D(RandomSeed * 0.17f, RandomSeed * 0.31f));
    const float Detail = FMath::PerlinNoise2D(P * 2.7f + FVector2D(RandomSeed * 0.73f, RandomSeed * 0.11f));
    const float RidgeNoise = 1.0f - FMath::Abs(FMath::PerlinNoise2D(P * 0.55f + FVector2D(17.0f, 43.0f)));
    const float Combined = Broad * 0.62f + Detail * 0.18f + (RidgeNoise - 0.5f) * 0.20f;
    const float Radial = FMath::Clamp(FVector2D(LocalX, LocalY).Length() / FMath::Max(1.0f, FlatCenterRadius), 0.0f, 1.0f);
    const float TerrainShape = FMath::Lerp(Combined * (1.0f - ValleyStrength), Combined, Radial);
    const float Height = TerrainShape * HeightAmplitude;
    return FMath::Lerp(Height * (1.0f - FlatCenterBlend), Height, Radial);
}

float AHorizonTerrainGenerator::GetTerrainHeightAt(float WorldX, float WorldY) const
{
    const FVector Origin = GetActorLocation();
    return Origin.Z + SampleHeightLocal(WorldX - Origin.X, WorldY - Origin.Y);
}

void AHorizonTerrainGenerator::GenerateTerrain()
{
    if (!TerrainInstances)
    {
        return;
    }

    if (!TerrainCellMesh)
    {
        TerrainCellMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    }
    if (!TerrainCellMesh)
    {
        return;
    }

    TerrainInstances->ClearInstances();
    TerrainInstances->SetStaticMesh(TerrainCellMesh);
    TerrainInstances->SetCollisionEnabled(bEnableCollision ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
    if (TerrainMaterial)
    {
        TerrainInstances->SetMaterial(0, TerrainMaterial);
    }

    const int32 SafeCells = FMath::Clamp(CellsPerSide, 8, 96);
    const float SafeCellSize = FMath::Max(200.0f, CellSize);
    const float HalfExtent = (SafeCells - 1) * SafeCellSize * 0.5f;
    const float BaseThickness = 500.0f;
    const float MinimumThickness = 100.0f;
    const FVector Origin = GetActorLocation();

    TerrainInstances->PreAllocateInstancesMemory(SafeCells * SafeCells);

    for (int32 Y = 0; Y < SafeCells; ++Y)
    {
        for (int32 X = 0; X < SafeCells; ++X)
        {
            const float LocalX = X * SafeCellSize - HalfExtent;
            const float LocalY = Y * SafeCellSize - HalfExtent;
            const float Height = SampleHeightLocal(LocalX, LocalY);
            const float Thickness = FMath::Max(MinimumThickness, BaseThickness + HeightAmplitude * 0.5f);
            const FVector Location(Origin.X + LocalX, Origin.Y + LocalY, Origin.Z + Height - Thickness * 0.5f);
            const FVector Scale(SafeCellSize / 100.0f, SafeCellSize / 100.0f, Thickness / 100.0f);
            TerrainInstances->AddInstance(FTransform(FRotator::ZeroRotator, Location, Scale), true);
        }
    }
}
