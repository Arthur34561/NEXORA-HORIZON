#include "HorizonDayNightCycle.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"

AHorizonDayNightCycle::AHorizonDayNightCycle()
{
    PrimaryActorTick.bCanEverTick = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("SunLight"));
    SunLight->SetupAttachment(SceneRoot);
    SunLight->SetMobility(EComponentMobility::Movable);
    SunLight->SetIntensity(DaySunIntensity);
    SunLight->bUseTemperature = true;
    SunLight->SetTemperature(5600.0f);

    AmbientSkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("AmbientSkyLight"));
    AmbientSkyLight->SetupAttachment(SceneRoot);
    AmbientSkyLight->SetMobility(EComponentMobility::Movable);
    AmbientSkyLight->SetIntensity(DayAmbientIntensity);
}

void AHorizonDayNightCycle::BeginPlay()
{
    Super::BeginPlay();

    CurrentTimeOfDay = FMath::Frac(StartTimeOfDay);
    ElapsedDaySeconds = 0.0f;
    UpdateLighting();
}

void AHorizonDayNightCycle::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    CurrentTimeOfDay = FMath::Frac(StartTimeOfDay);
    UpdateLighting();
}

void AHorizonDayNightCycle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const float SafeDayLength = FMath::Max(30.0f, DayLengthSeconds);
    ElapsedDaySeconds += DeltaSeconds;
    CurrentTimeOfDay = FMath::Frac(StartTimeOfDay + ElapsedDaySeconds / SafeDayLength);

    UpdateLighting();
}

void AHorizonDayNightCycle::UpdateLighting()
{
    if (!SunLight || !AmbientSkyLight)
    {
        return;
    }

    // The sun crosses the horizon at 06:00 and 18:00.
    const float SolarAngle = (CurrentTimeOfDay - 0.25f) * 2.0f * PI;
    const float SunHeight = FMath::Sin(SolarAngle);
    const float SafeTwilightWidth = FMath::Clamp(TwilightWidth, 0.01f, 1.0f);
    const float DayFactor = FMath::SmoothStep(-SafeTwilightWidth, SafeTwilightWidth, SunHeight);

    const float SunPitch = CurrentTimeOfDay * 360.0f - 90.0f;
    SunLight->SetWorldRotation(FRotator(SunPitch, SunYaw, 0.0f));
    SunLight->SetIntensity(DaySunIntensity * DayFactor);

    const float AmbientIntensity = FMath::Lerp(NightAmbientIntensity, DayAmbientIntensity, DayFactor);
    AmbientSkyLight->SetIntensity(AmbientIntensity);

    const FLinearColor NightColor(0.18f, 0.24f, 0.42f, 1.0f);
    const FLinearColor DayColor(1.0f, 0.94f, 0.82f, 1.0f);
    AmbientSkyLight->SetLightColor(FLinearColor::LerpUsingHSV(NightColor, DayColor, DayFactor));
}
