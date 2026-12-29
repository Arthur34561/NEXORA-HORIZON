#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonStreetLighting.generated.h"

class AHorizonDayNightCycle;
class USceneComponent;
class UPointLightComponent;

/**
 * Runtime street lighting for the procedural city grid.
 * Uses a capped number of movable point lights to keep the first pass bounded.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonStreetLighting : public AActor
{
    GENERATED_BODY()

public:
    AHorizonStreetLighting();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Street Lighting")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting")
    TObjectPtr<AHorizonDayNightCycle> DayNightController;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="1", ClampMax="20"))
    int32 BlocksPerSide = 5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="500.0"))
    float BlockSize = 900.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="100.0"))
    float StreetWidth = 180.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="300.0"))
    float LampSpacing = 1400.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="1", ClampMax="64"))
    int32 MaxActiveLights = 48;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="0.0"))
    float LightIntensity = 4500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="100.0"))
    float AttenuationRadius = 1100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting")
    FLinearColor LightColor = FLinearColor(1.0f, 0.72f, 0.42f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="0.0", ClampMax="1.0"))
    float NightOnTime = 0.73f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Street Lighting", meta=(ClampMin="0.0", ClampMax="1.0"))
    float NightOffTime = 0.27f;

private:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UPointLightComponent>> RuntimeLights;

    float UpdateAccumulator = 0.0f;

    void CreateStreetLights();
    void UpdateStreetLights();
};
