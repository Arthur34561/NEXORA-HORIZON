#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonRainEffect.generated.h"

class AHorizonWeatherController;
class UInstancedStaticMeshComponent;
class USceneComponent;
class UMaterialInterface;

/**
 * Lightweight rain made from a bounded pool of instanced streak meshes.
 * It avoids a Niagara dependency in the first mobile-oriented implementation.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonRainEffect : public AActor
{
    GENERATED_BODY()

public:
    AHorizonRainEffect();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Rain")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Rain")
    TObjectPtr<UInstancedStaticMeshComponent> RainStreaks;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain")
    TObjectPtr<AHorizonWeatherController> WeatherController;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain", meta=(ClampMin="50", ClampMax="1200"))
    int32 MaxRainStreaks = 350;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain", meta=(ClampMin="1000.0"))
    float RainAreaRadius = 4500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain", meta=(ClampMin="1000.0"))
    float RainHeight = 3200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain", meta=(ClampMin="100.0"))
    float FallSpeed = 2400.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain"))
    TObjectPtr<UMaterialInterface> RainMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Rain"))
    int32 RandomSeed = 20261228;

private:
    TArray<FVector> LocalPositions;
    FRandomStream Random;
    float LastRainStrength = -1.0f;

    void BuildRainPool();
    void RefreshRainState();
};
