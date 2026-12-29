#include "HorizonBiomeManager.h"

AHorizonBiomeManager::AHorizonBiomeManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

int32 AHorizonBiomeManager::FindRegionIndex(FVector WorldLocation, float* OutEdgeAlpha) const
{
    int32 BestIndex = INDEX_NONE;
    float BestDistance = TNumericLimits<float>::Max();
    float BestAlpha = 0.0f;

    for (int32 Index = 0; Index < Regions.Num(); ++Index)
    {
        const FHorizonBiomeRegion& Region = Regions[Index];
        const float Radius = FMath::Max(100.0f, Region.Radius);
        const float Distance = FVector::Dist2D(WorldLocation, Region.Center);
        if (Distance <= Radius && Distance < BestDistance)
        {
            BestDistance = Distance;
            BestIndex = Index;
            BestAlpha = FMath::Clamp(Distance / Radius, 0.0f, 1.0f);
        }
    }

    if (OutEdgeAlpha)
    {
        *OutEdgeAlpha = BestAlpha;
    }
    return BestIndex;
}

EHorizonBiome AHorizonBiomeManager::GetBiomeAtLocation(FVector WorldLocation) const
{
    const int32 Index = FindRegionIndex(WorldLocation);
    return Index != INDEX_NONE ? Regions[Index].Biome : DefaultBiome;
}

float AHorizonBiomeManager::GetVegetationDensityAtLocation(FVector WorldLocation) const
{
    const int32 Index = FindRegionIndex(WorldLocation);
    return FMath::Clamp(Index != INDEX_NONE ? Regions[Index].VegetationDensity : DefaultVegetationDensity, 0.0f, 2.0f);
}

float AHorizonBiomeManager::GetWindMultiplierAtLocation(FVector WorldLocation) const
{
    const int32 Index = FindRegionIndex(WorldLocation);
    return FMath::Clamp(Index != INDEX_NONE ? Regions[Index].WindMultiplier : DefaultWindMultiplier, 0.0f, 2.0f);
}

FLinearColor AHorizonBiomeManager::GetGroundTintAtLocation(FVector WorldLocation) const
{
    const int32 Index = FindRegionIndex(WorldLocation);
    return Index != INDEX_NONE ? Regions[Index].GroundTint : DefaultGroundTint;
}
