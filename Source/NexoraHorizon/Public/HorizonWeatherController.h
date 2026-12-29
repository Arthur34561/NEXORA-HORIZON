#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonWeatherController.generated.h"

class USceneComponent;
class UExponentialHeightFogComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class USoundBase;

UENUM(BlueprintType)
enum class EHorizonWeather : uint8
{
    Clear UMETA(DisplayName="Clear"),
    Overcast UMETA(DisplayName="Overcast"),
    Fog UMETA(DisplayName="Fog"),
    Rain UMETA(DisplayName="Rain"),
    Storm UMETA(DisplayName="Storm")
};

/** Weather, atmospheric lighting, and optional storm lightning/audio controller. */
UCLASS()
class NEXORAHORIZON_API AHorizonWeatherController : public AActor
{
    GENERATED_BODY()

public:
    AHorizonWeatherController();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform& Transform) override;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="NEXORA|Weather")
    void ApplyWeather();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Weather", meta=(ClampMin="0.0"))
    void TransitionToWeather(EHorizonWeather NewWeather, float DurationSeconds = 10.0f);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Weather")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Weather")
    TObjectPtr<UExponentialHeightFogComponent> AtmosphereFog;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    EHorizonWeather Weather = EHorizonWeather::Clear;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Weather")
    float RainStrength = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float ClearFogDensity = 0.002f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float OvercastFogDensity = 0.012f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float HeavyFogDensity = 0.035f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float RainFogDensity = 0.009f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0"))
    float FogHeightFalloff = 0.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor ClearFogColor = FLinearColor(0.68f, 0.76f, 0.88f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor OvercastFogColor = FLinearColor(0.42f, 0.48f, 0.55f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor FogWeatherColor = FLinearColor(0.58f, 0.62f, 0.66f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor RainFogColor = FLinearColor(0.38f, 0.45f, 0.54f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    TObjectPtr<UDirectionalLightComponent> SunToControl;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    TObjectPtr<USkyLightComponent> SkyToControl;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Storm", meta=(ClampMin="2.0", ClampMax="90.0"))
    float MinSecondsBetweenLightning = 8.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Storm", meta=(ClampMin="2.0", ClampMax="120.0"))
    float MaxSecondsBetweenLightning = 24.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Storm", meta=(ClampMin="10000.0"))
    float LightningFlashIntensity = 150000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Storm", meta=(ClampMin="0.05", ClampMax="2.0"))
    float LightningFlashDuration = 0.18f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Storm")
    TObjectPtr<USoundBase> ThunderSound;

private:
    UPROPERTY(Transient)
    TObjectPtr<UDirectionalLightComponent> CapturedSun;

    UPROPERTY(Transient)
    TObjectPtr<USkyLightComponent> CapturedSky;

    UPROPERTY(Transient)
    TObjectPtr<UDirectionalLightComponent> LightningFlashLight;

    float BaseSunIntensity = 0.0f;
    float BaseSkyIntensity = 0.0f;
    float LightningTimer = 0.0f;
    float LightningFlashTimer = 0.0f;
    float NextLightningTime = 12.0f;

    float CurrentFogDensity = 0.002f;
    FLinearColor CurrentFogColor = FLinearColor(0.68f, 0.76f, 0.88f, 1.0f);
    float CurrentSunIntensity = 0.0f;
    float CurrentSkyIntensity = 0.0f;
    float TransitionElapsed = 0.0f;
    float TransitionDuration = 0.0f;
    float TransitionStartFogDensity = 0.0f;
    float TransitionTargetFogDensity = 0.0f;
    FLinearColor TransitionStartFogColor = FLinearColor::White;
    FLinearColor TransitionTargetFogColor = FLinearColor::White;
    float TransitionStartRainStrength = 0.0f;
    float TransitionTargetRainStrength = 0.0f;
    float TransitionStartSunIntensity = 0.0f;
    float TransitionTargetSunIntensity = 0.0f;
    float TransitionStartSkyIntensity = 0.0f;
    float TransitionTargetSkyIntensity = 0.0f;
    bool bWeatherTransitionActive = false;
    FRandomStream StormRandom;

    void ApplySettings();
    void CalculateWeatherTargets(float& OutDensity, FLinearColor& OutFogColor, float& OutSunMultiplier, float& OutSkyMultiplier, float& OutRainStrength);
    void ScheduleNextLightning();
    void TriggerLightning();
    void UpdateLightning(float DeltaSeconds);
};
