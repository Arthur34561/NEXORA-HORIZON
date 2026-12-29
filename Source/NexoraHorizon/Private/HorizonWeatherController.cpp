#include "HorizonWeatherController.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

AHorizonWeatherController::AHorizonWeatherController()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.05f;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    AtmosphereFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("AtmosphereFog"));
    AtmosphereFog->SetupAttachment(SceneRoot);
    AtmosphereFog->SetMobility(EComponentMobility::Movable);
    AtmosphereFog->SetFogDensity(ClearFogDensity);
    AtmosphereFog->SetFogHeightFalloff(FogHeightFalloff);

    LightningFlashLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("LightningFlashLight"));
    LightningFlashLight->SetupAttachment(SceneRoot);
    LightningFlashLight->SetMobility(EComponentMobility::Movable);
    LightningFlashLight->SetLightColor(FLinearColor(0.72f, 0.82f, 1.0f));
    LightningFlashLight->SetIntensity(0.0f);
    LightningFlashLight->SetVisibility(false);
    LightningFlashLight->bUseTemperature = false;

    StormRandom.Initialize(20261228);
}

void AHorizonWeatherController::BeginPlay()
{
    Super::BeginPlay();
    ScheduleNextLightning();
    ApplySettings();
}

void AHorizonWeatherController::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ApplySettings();
}

void AHorizonWeatherController::ApplyWeather()
{
    ApplySettings();
    if (Weather != EHorizonWeather::Storm)
    {
        LightningFlashTimer = 0.0f;
        if (LightningFlashLight)
        {
            LightningFlashLight->SetIntensity(0.0f);
            LightningFlashLight->SetVisibility(false);
        }
    }
    ScheduleNextLightning();
}

void AHorizonWeatherController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateLightning(DeltaSeconds);
}

void AHorizonWeatherController::ScheduleNextLightning()
{
    const float Minimum = FMath::Max(2.0f, MinSecondsBetweenLightning);
    const float Maximum = FMath::Max(Minimum, MaxSecondsBetweenLightning);
    NextLightningTime = StormRandom.FRandRange(Minimum, Maximum);
    LightningTimer = 0.0f;
}

void AHorizonWeatherController::TriggerLightning()
{
    if (!LightningFlashLight)
    {
        return;
    }

    LightningFlashLight->SetIntensity(FMath::Max(1000.0f, LightningFlashIntensity));
    LightningFlashLight->SetVisibility(true);
    LightningFlashTimer = FMath::Max(0.05f, LightningFlashDuration);

    if (ThunderSound && GetWorld())
    {
        // Small randomized delay approximates the distance between flash and thunder.
        const float ThunderDelay = StormRandom.FRandRange(0.35f, 2.0f);
        FTimerHandle ThunderTimer;
        FTimerDelegate ThunderDelegate;
        ThunderDelegate.BindLambda([this]()
        {
            if (IsValid(this) && Weather == EHorizonWeather::Storm && ThunderSound)
            {
                UGameplayStatics::PlaySoundAtLocation(this, ThunderSound, GetActorLocation());
            }
        });
        GetWorld()->GetTimerManager().SetTimer(ThunderTimer, ThunderDelegate, ThunderDelay, false);
    }
}

void AHorizonWeatherController::UpdateLightning(float DeltaSeconds)
{
    if (Weather != EHorizonWeather::Storm)
    {
        return;
    }

    if (LightningFlashTimer > 0.0f)
    {
        LightningFlashTimer -= DeltaSeconds;
        if (LightningFlashTimer <= 0.0f && LightningFlashLight)
        {
            LightningFlashLight->SetIntensity(0.0f);
            LightningFlashLight->SetVisibility(false);
        }
    }

    LightningTimer += DeltaSeconds;
    if (LightningTimer >= NextLightningTime)
    {
        TriggerLightning();
        ScheduleNextLightning();
    }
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
