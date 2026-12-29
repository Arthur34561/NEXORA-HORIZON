#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonDayNightCycle.generated.h"

class USceneComponent;
class UDirectionalLightComponent;
class USkyLightComponent;

/**
 * Lightweight dynamic day/night controller.
 * Place one instance in the level and tune the exposed properties.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonDayNightCycle : public AActor
{
    GENERATED_BODY()

public:
    AHorizonDayNightCycle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform& Transform) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Day Night")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Day Night")
    TObjectPtr<UDirectionalLightComponent> SunLight;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Day Night")
    TObjectPtr<USkyLightComponent> AmbientSkyLight;

    // Normalized time: 0.0 = midnight, 0.25 = sunrise, 0.5 = noon, 0.75 = sunset.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="0.0", ClampMax="1.0"))
    float StartTimeOfDay = 0.32f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="30.0"))
    float DayLengthSeconds = 1200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night")
    float SunYaw = -35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="0.0"))
    float DaySunIntensity = 100000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="0.0"))
    float NightAmbientIntensity = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="0.0"))
    float DayAmbientIntensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Day Night", meta=(ClampMin="0.0", ClampMax="1.0"))
    float TwilightWidth = 0.12f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Day Night")
    float CurrentTimeOfDay = 0.32f;

private:
    float ElapsedDaySeconds = 0.0f;

    void UpdateLighting();
};
