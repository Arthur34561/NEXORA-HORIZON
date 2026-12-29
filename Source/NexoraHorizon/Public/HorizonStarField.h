#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonStarField.generated.h"

class AHorizonDayNightCycle;
class UInstancedStaticMeshComponent;
class USceneComponent;
class UMaterialInterface;

/**
 * Procedural night-sky star points. Assign an emissive material for a bright
 * pin-point appearance; the actor follows the player so the sky stays distant.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonStarField : public AActor
{
    GENERATED_BODY()

public:
    AHorizonStarField();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Sky")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Sky")
    TObjectPtr<UInstancedStaticMeshComponent> Stars;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky")
    TObjectPtr<AHorizonDayNightCycle> DayNightController;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky", meta=(ClampMin="50", ClampMax="3000"))
    int32 StarCount = 900;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky", meta=(ClampMin="10000.0"))
    float SkyRadius = 80000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky", meta=(ClampMin="0.2", ClampMax="5.0"))
    float StarScale = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky")
    int32 RandomSeed = 20261228;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Sky")
    TObjectPtr<UMaterialInterface> StarMaterial;

private:
    float UpdateAccumulator = 0.0f;
    bool bStarsBuilt = false;
    bool bLastNightState = false;

    void BuildStars();
    void UpdateStarVisibility();
};
