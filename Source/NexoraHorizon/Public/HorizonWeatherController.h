#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonWeatherController.generated.h"

class USceneComponent;
class UExponentialHeightFogComponent;
class UDirectionalLightComponent;
class USkyLightComponent;

UENUM(BlueprintType)
enum class EHorizonWeather : uint8
{
    Clear UMETA(DisplayName="Clear"),
    Overcast UMETA(DisplayName="Overcast"),
    Fog UMETA(DisplayName="Fog")
};

/**
 * First-pass weather controller. It adjusts atmospheric fog and available
 * light components without requiring Niagara or third-party plugins.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonWeatherController : public AActor
{
    GENERATED_BODY()

public:
    AHorizonWeatherController();

    virtual void OnConstruction(const FTransform& Transform) override;

    UFUNCTION(BlueprintCallable, CallInEditor, Category="NEXORA|Weather")
    void ApplyWeather();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Weather")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Weather")
    TObjectPtr<UExponentialHeightFogComponent> AtmosphereFog;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    EHorizonWeather Weather = EHorizonWeather::Clear;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float ClearFogDensity = 0.002f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float OvercastFogDensity = 0.012f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0", ClampMax="0.1"))
    float HeavyFogDensity = 0.035f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather", meta=(ClampMin="0.0"))
    float FogHeightFalloff = 0.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor ClearFogColor = FLinearColor(0.68f, 0.76f, 0.88f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor OvercastFogColor = FLinearColor(0.42f, 0.48f, 0.55f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    FLinearColor FogWeatherColor = FLinearColor(0.58f, 0.62f, 0.66f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    TObjectPtr<UDirectionalLightComponent> SunToControl;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Weather")
    TObjectPtr<USkyLightComponent> SkyToControl;

private:
    UPROPERTY(Transient)
    TObjectPtr<UDirectionalLightComponent> CapturedSun;

    UPROPERTY(Transient)
    TObjectPtr<USkyLightComponent> CapturedSky;

    float BaseSunIntensity = 0.0f;
    float BaseSkyIntensity = 0.0f;

    void ApplySettings();
};
