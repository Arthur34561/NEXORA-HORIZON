#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonVegetationSpawner.generated.h"

class AHorizonBiomeManager;
class UHierarchicalInstancedStaticMeshComponent;
class UMaterialInterface;
class UStaticMesh;
class USceneComponent;

/** Deterministic, bounded HISM vegetation placement for forests and open-world regions. */
UCLASS()
class NEXORAHORIZON_API AHorizonVegetationSpawner : public AActor
{
    GENERATED_BODY()

public:
    AHorizonVegetationSpawner();

    virtual void BeginPlay() override;

    UFUNCTION(CallInEditor, BlueprintCallable, Category="NEXORA|Vegetation")
    void GenerateVegetation();

    UFUNCTION(CallInEditor, BlueprintCallable, Category="NEXORA|Vegetation")
    void ClearVegetation();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Vegetation")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Vegetation")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> TreeInstances;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Vegetation")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> GrassInstances;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Biomes")
    TObjectPtr<AHorizonBiomeManager> BiomeManager;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Meshes")
    TObjectPtr<UStaticMesh> TreeMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Meshes")
    TObjectPtr<UStaticMesh> GrassMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Meshes")
    TObjectPtr<UMaterialInterface> TreeMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Meshes")
    TObjectPtr<UMaterialInterface> GrassMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution", meta=(ClampMin="500.0", ClampMax="50000.0"))
    float SpawnRadius = 12000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution", meta=(ClampMin="0", ClampMax="500"))
    int32 TreeCount = 90;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution", meta=(ClampMin="0", ClampMax="3000"))
    int32 GrassCount = 700;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution", meta=(ClampMin="0.0", ClampMax="10000.0"))
    float ClearRadius = 1200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution", meta=(ClampMin="0.0", ClampMax="1.0"))
    float EdgeDensity = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Distribution")
    int32 RandomSeed = 1101;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Ground")
    bool bTraceGround = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Ground", meta=(ClampMin="100.0", ClampMax="20000.0"))
    float GroundTraceHeight = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Ground", meta=(ClampMin="100.0", ClampMax="20000.0"))
    float GroundTraceDepth = 10000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Performance")
    bool bAutoGenerateAtBeginPlay = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Performance")
    bool bEnableInstanceCollision = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Scale")
    FVector2D TreeScaleRange = FVector2D(0.8f, 1.25f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Vegetation|Scale")
    FVector2D GrassScaleRange = FVector2D(0.75f, 1.35f);

private:
    bool FindGroundLocation(const FVector& Candidate, FVector& OutLocation) const;
    float GetRegionalDensity(const FVector& Candidate) const;
    void ConfigureInstances();
};
