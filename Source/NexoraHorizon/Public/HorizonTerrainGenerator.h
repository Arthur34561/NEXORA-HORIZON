#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonTerrainGenerator.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class USceneComponent;

/**
 * Bounded grid-based terrain prototype using instanced engine primitives.
 * Produces a stylized stepped heightfield without external plugins or runtime mesh dependencies.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonTerrainGenerator : public AActor
{
    GENERATED_BODY()

public:
    AHorizonTerrainGenerator();

    UFUNCTION(CallInEditor, BlueprintCallable, Category="NEXORA|Terrain")
    void GenerateTerrain();

    UFUNCTION(CallInEditor, BlueprintCallable, Category="NEXORA|Terrain")
    void ClearTerrain();

    UFUNCTION(BlueprintPure, Category="NEXORA|Terrain")
    float GetTerrainHeightAt(float WorldX, float WorldY) const;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Terrain")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Terrain")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> TerrainInstances;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain")
    TObjectPtr<UStaticMesh> TerrainCellMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain")
    TObjectPtr<UMaterialInterface> TerrainMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Grid", meta=(ClampMin="8", ClampMax="96"))
    int32 CellsPerSide = 48;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Grid", meta=(ClampMin="200.0", ClampMax="2000.0"))
    float CellSize = 600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Shape", meta=(ClampMin="0.0", ClampMax="5000.0"))
    float HeightAmplitude = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Shape", meta=(ClampMin="0.00001", ClampMax="0.01"))
    float NoiseScale = 0.0008f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Shape", meta=(ClampMin="0.0", ClampMax="1.0"))
    float ValleyStrength = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Shape", meta=(ClampMin="0.0", ClampMax="10000.0"))
    float FlatCenterRadius = 2500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Shape", meta=(ClampMin="0.0", ClampMax="1.0"))
    float FlatCenterBlend = 0.85f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Performance")
    int32 RandomSeed = 1301;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Terrain|Performance")
    bool bEnableCollision = true;

private:
    float SampleHeightLocal(float LocalX, float LocalY) const;
};
