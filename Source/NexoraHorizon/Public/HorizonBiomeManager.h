#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonBiomeManager.generated.h"

UENUM(BlueprintType)
enum class EHorizonBiome : uint8
{
    TemperateForest UMETA(DisplayName="Temperate Forest"),
    Tropical UMETA(DisplayName="Tropical"),
    Plains UMETA(DisplayName="Plains"),
    Mountain UMETA(DisplayName="Mountain"),
    Desert UMETA(DisplayName="Desert")
};

USTRUCT(BlueprintType)
struct FHorizonBiomeRegion
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    EHorizonBiome Biome = EHorizonBiome::TemperateForest;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    FVector Center = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes", meta=(ClampMin="100.0", ClampMax="200000.0"))
    float Radius = 20000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes", meta=(ClampMin="0.0", ClampMax="2.0"))
    float VegetationDensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes", meta=(ClampMin="0.0", ClampMax="2.0"))
    float WindMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    FLinearColor GroundTint = FLinearColor(0.35f, 0.42f, 0.28f, 1.0f);
};

/** Lightweight, designer-authored biome regions queried by world position. */
UCLASS()
class NEXORAHORIZON_API AHorizonBiomeManager : public AActor
{
    GENERATED_BODY()

public:
    AHorizonBiomeManager();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    EHorizonBiome DefaultBiome = EHorizonBiome::Plains;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    float DefaultVegetationDensity = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    float DefaultWindMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes")
    FLinearColor DefaultGroundTint = FLinearColor(0.42f, 0.48f, 0.30f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Biomes|Regions")
    TArray<FHorizonBiomeRegion> Regions;

    UFUNCTION(BlueprintPure, Category="NEXORA|Biomes")
    EHorizonBiome GetBiomeAtLocation(FVector WorldLocation) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Biomes")
    float GetVegetationDensityAtLocation(FVector WorldLocation) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Biomes")
    float GetWindMultiplierAtLocation(FVector WorldLocation) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Biomes")
    FLinearColor GetGroundTintAtLocation(FVector WorldLocation) const;

private:
    int32 FindRegionIndex(FVector WorldLocation, float* OutEdgeAlpha = nullptr) const;
};
