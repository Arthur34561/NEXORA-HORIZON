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
    CurrentSunIntensity = SunToControl ? SunToControl->Intensity : 0.0f;
    CurrentSkyIntensity = SkyToControl ? SkyToControl->Intensity : 0.0f;
}

void AHorizonWeatherController::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ApplySettings();
}

void AHorizonWeatherController::ApplyWeather()
{
    bWeatherTransitionActive = false;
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

void AHorizonWeatherController::TransitionToWeather(EHorizonWeather NewWeather, float DurationSeconds)
{
    if (SunToControl && CapturedSun != SunToControl)
    {
        CapturedSun = SunToControl;
        BaseSunIntensity = SunToControl->Intensity;
        CurrentSunIntensity = SunToControl->Intensity;
    }
    if (SkyToControl && CapturedSky != SkyToControl)
    {
        CapturedSky = SkyToControl;
        BaseSkyIntensity = SkyToControl->Intensity;
        CurrentSkyIntensity = SkyToControl->Intensity;
    }

    Weather = NewWeather;
    float SunMultiplier = 1.0f;
    float SkyMultiplier = 1.0f;
    CalculateWeatherTargets(TransitionTargetFogDensity, TransitionTargetFogColor,
        SunMultiplier, SkyMultiplier, TransitionTargetRainStrength);
    TransitionTargetSunIntensity = SunToControl ? BaseSunIntensity * SunMultiplier : 0.0f;
    TransitionTargetSkyIntensity = SkyToControl ? BaseSkyIntensity * SkyMultiplier : 0.0f;

    TransitionStartFogDensity = CurrentFogDensity;
    TransitionStartFogColor = CurrentFogColor;
    TransitionStartRainStrength = RainStrength;
    TransitionStartSunIntensity = SunToControl ? SunToControl->Intensity : 0.0f;
    TransitionStartSkyIntensity = SkyToControl ? SkyToControl->Intensity : 0.0f;
    TransitionElapsed = 0.0f;
    TransitionDuration = FMath::Max(0.0f, DurationSeconds);
    bWeatherTransitionActive = TransitionDuration > KINDA_SMALL_NUMBER;

    if (!bWeatherTransitionActive)
    {
        ApplySettings();
    }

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

    if (bWeatherTransitionActive)
    {
        TransitionElapsed = FMath::Min(TransitionElapsed + DeltaSeconds, TransitionDuration);
        const float Alpha = FMath::Clamp(TransitionElapsed / TransitionDuration, 0.0f, 1.0f);
        const float SmoothAlpha = FMath::InterpEaseInOut(0.0f, 1.0f, Alpha, 2.0f);

        CurrentFogDensity = FMath::Lerp(TransitionStartFogDensity, TransitionTargetFogDensity, SmoothAlpha);
        CurrentFogColor = FMath::Lerp(TransitionStartFogColor, TransitionTargetFogColor, SmoothAlpha);
        RainStrength = FMath::Lerp(TransitionStartRainStrength, TransitionTargetRainStrength, SmoothAlpha);
        AtmosphereFog->SetFogDensity(FMath::Clamp(CurrentFogDensity, 0.0f, 0.1f));
        AtmosphereFog->SetFogHeightFalloff(FMath::Max(0.0f, FogHeightFalloff));
        AtmosphereFog->SetFogInscatteringColor(CurrentFogColor);

        if (SunToControl)
        {
            CurrentSunIntensity = FMath::Lerp(TransitionStartSunIntensity, TransitionTargetSunIntensity, SmoothAlpha);
            SunToControl->SetIntensity(CurrentSunIntensity);
        }
        if (SkyToControl)
        {
            CurrentSkyIntensity = FMath::Lerp(TransitionStartSkyIntensity, TransitionTargetSkyIntensity, SmoothAlpha);
            SkyToControl->SetIntensity(CurrentSkyIntensity);
        }

        if (Alpha >= 1.0f)
        {
            bWeatherTransitionActive = false;
        }
    }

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
    if (Weather != EHorizonWeather::Storm || (bWeatherTransitionActive && RainStrength < 0.95f))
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

void AHorizonWeatherController::CalculateWeatherTargets(float& OutDensity, FLinearColor& OutFogColor,
    float& OutSunMultiplier, float& OutSkyMultiplier, float& OutRainStrength)
{
    OutDensity = ClearFogDensity;
    OutFogColor = ClearFogColor;
    OutSunMultiplier = 1.0f;
    OutSkyMultiplier = 1.0f;
    OutRainStrength = 0.0f;

    switch (Weather)
    {
        case EHorizonWeather::Overcast:
            OutDensity = OvercastFogDensity;
            OutFogColor = OvercastFogColor;
            OutSunMultiplier = 0.62f;
            OutSkyMultiplier = 0.72f;
            break;

        case EHorizonWeather::Fog:
            OutDensity = HeavyFogDensity;
            OutFogColor = FogWeatherColor;
            OutSunMultiplier = 0.78f;
            OutSkyMultiplier = 0.65f;
            break;

        case EHorizonWeather::Rain:
            OutDensity = RainFogDensity;
            OutFogColor = RainFogColor;
            OutSunMultiplier = 0.58f;
            OutSkyMultiplier = 0.62f;
            OutRainStrength = 0.65f;
            break;

        case EHorizonWeather::Storm:
            OutDensity = FMath::Max(RainFogDensity, OvercastFogDensity);
            OutFogColor = RainFogColor * 0.82f;
            OutSunMultiplier = 0.32f;
            OutSkyMultiplier = 0.42f;
            OutRainStrength = 1.0f;
            break;

        case EHorizonWeather::Clear:
        default:
            break;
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
    float TargetRainStrength = 0.0f;
    CalculateWeatherTargets(Density, FogColor, SunMultiplier, SkyMultiplier, TargetRainStrength);

    CurrentFogDensity = FMath::Clamp(Density, 0.0f, 0.1f);
    CurrentFogColor = FogColor;
    RainStrength = TargetRainStrength;
    AtmosphereFog->SetFogDensity(CurrentFogDensity);
    AtmosphereFog->SetFogHeightFalloff(FMath::Max(0.0f, FogHeightFalloff));
    AtmosphereFog->SetFogInscatteringColor(CurrentFogColor);

    if (SunToControl)
    {
        if (CapturedSun != SunToControl)
        {
            CapturedSun = SunToControl;
            BaseSunIntensity = SunToControl->Intensity;
        }
        CurrentSunIntensity = BaseSunIntensity * SunMultiplier;
        SunToControl->SetIntensity(CurrentSunIntensity);
    }

    if (SkyToControl)
    {
        if (CapturedSky != SkyToControl)
        {
            CapturedSky = SkyToControl;
            BaseSkyIntensity = SkyToControl->Intensity;
        }
        CurrentSkyIntensity = BaseSkyIntensity * SkyMultiplier;
        SkyToControl->SetIntensity(CurrentSkyIntensity);
    }
}
