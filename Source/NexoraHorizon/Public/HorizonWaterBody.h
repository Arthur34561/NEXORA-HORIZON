#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonWaterBody.generated.h"

class UStaticMeshComponent;
class UMaterialInterface;
class USceneComponent;

UENUM(BlueprintType)
enum class EHorizonWaterBodyType : uint8
{
    Lake UMETA(DisplayName="Lake"),
    RiverSegment UMETA(DisplayName="River Segment"),
    OceanPatch UMETA(DisplayName="Ocean Patch")
};

/** Simple designer-placed water surface prototype. Assign a translucent water material in the editor. */
UCLASS()
class NEXORAHORIZON_API AHorizonWaterBody : public AActor
{
    GENERATED_BODY()

public:
    AHorizonWaterBody();

    UFUNCTION(CallInEditor, BlueprintCallable, Category="NEXORA|Water")
    void RefreshWaterSurface();

    UFUNCTION(BlueprintPure, Category="NEXORA|Water")
    bool ContainsWorldPoint(FVector WorldPoint) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Water")
    float GetWaterSurfaceHeight() const;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Water")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Water")
    TObjectPtr<UStaticMeshComponent> WaterSurface;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water")
    EHorizonWaterBodyType BodyType = EHorizonWaterBodyType::Lake;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Shape", meta=(ClampMin="500.0", ClampMax="100000.0"))
    FVector2D SurfaceSize = FVector2D(10000.0f, 8000.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Shape", meta=(ClampMin="0.0", ClampMax="10000.0"))
    float Depth = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Appearance")
    TObjectPtr<UMaterialInterface> WaterMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Physics")
    bool bEnableCollision = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Physics")
    bool bGenerateOverlapEvents = false;
};
