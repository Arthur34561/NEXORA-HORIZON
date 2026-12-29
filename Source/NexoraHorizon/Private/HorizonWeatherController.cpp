#include "HorizonWeatherController.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"

AHorizonWeatherController::AHorizonWeatherController()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    AtmosphereFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("AtmosphereFog"));
    AtmosphereFog->SetupAttachment(SceneRoot);
    AtmosphereFog->SetMobility(EComponentMobility::Movable);
    AtmosphereFog->SetFogDensity(ClearFogDensity);
    AtmosphereFog->SetFogHeightFalloff(FogHeightFalloff);
}

void AHorizonWeatherController::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ApplySettings();
}

void AHorizonWeatherController::ApplyWeather()
{
    ApplySettings();
}

void AHorizonWeatherController::ApplySettings()
{
    if (!AtmosphereFog)
    {
        return;
    }

    float Density = ClearFogDensity;
    FLinearColor FogColor = ClearFogColor;
    float SunMultiplier = 1.0f;
    float SkyMultiplier = 1.0f;
    RainStrength = 0.0f;

    switch (Weather)
    {
        case EHorizonWeather::Overcast:
            Density = OvercastFogDensity;
            FogColor = OvercastFogColor;
            SunMultiplier = 0.62f;
            SkyMultiplier = 0.72f;
            break;

        case EHorizonWeather::Fog:
            Density = HeavyFogDensity;
            FogColor = FogWeatherColor;
            SunMultiplier = 0.78f;
            SkyMultiplier = 0.65f;
            break;

        case EHorizonWeather::Rain:
            Density = RainFogDensity;
            FogColor = RainFogColor;
            SunMultiplier = 0.58f;
            SkyMultiplier = 0.62f;
            RainStrength = 0.65f;
            break;

        case EHorizonWeather::Storm:
            Density = FMath::Max(RainFogDensity, OvercastFogDensity);
            FogColor = RainFogColor * 0.82f;
            SunMultiplier = 0.32f;
            SkyMultiplier = 0.42f;
            RainStrength = 1.0f;
            break;

        case EHorizonWeather::Clear:
        default:
            break;
    }

    AtmosphereFog->SetFogDensity(FMath::Clamp(Density, 0.0f, 0.1f));
    AtmosphereFog->SetFogHeightFalloff(FMath::Max(0.0f, FogHeightFalloff));
    AtmosphereFog->SetFogInscatteringColor(FogColor);

    if (SunToControl)
    {
        if (CapturedSun != SunToControl)
        {
            CapturedSun = SunToControl;
            BaseSunIntensity = SunToControl->Intensity;
        }
        SunToControl->SetIntensity(BaseSunIntensity * SunMultiplier);
    }

    if (SkyToControl)
    {
        if (CapturedSky != SkyToControl)
        {
            CapturedSky = SkyToControl;
            BaseSkyIntensity = SkyToControl->Intensity;
        }
        SkyToControl->SetIntensity(BaseSkyIntensity * SkyMultiplier);
    }
}
