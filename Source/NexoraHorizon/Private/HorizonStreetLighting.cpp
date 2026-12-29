#include "HorizonStreetLighting.h"

#include "HorizonDayNightCycle.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "EngineUtils.h"

AHorizonStreetLighting::AHorizonStreetLighting()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.5f;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

void AHorizonStreetLighting::BeginPlay()
{
    Super::BeginPlay();

    if (!DayNightController && GetWorld())
    {
        for (TActorIterator<AHorizonDayNightCycle> It(GetWorld()); It; ++It)
        {
            DayNightController = *It;
            break;
        }
    }

    CreateStreetLights();
    UpdateStreetLights();
}

void AHorizonStreetLighting::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateAccumulator += DeltaSeconds;
    if (UpdateAccumulator >= 1.0f)
    {
        UpdateAccumulator = 0.0f;
        UpdateStreetLights();
    }
}

void AHorizonStreetLighting::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    for (UPointLightComponent* Light : RuntimeLights)
    {
        if (IsValid(Light))
        {
            Light->DestroyComponent();
        }
    }
    RuntimeLights.Reset();

    Super::EndPlay(EndPlayReason);
}

void AHorizonStreetLighting::CreateStreetLights()
{
    if (!GetWorld() || !SceneRoot || RuntimeLights.Num() > 0)
    {
        return;
    }

    const int32 SafeBlocks = FMath::Clamp(BlocksPerSide, 1, 20);
    const float SafeBlockSize = FMath::Max(500.0f, BlockSize);
    const float SafeStreetWidth = FMath::Max(100.0f, StreetWidth);
    const float CitySpan = SafeBlocks * SafeBlockSize + (SafeBlocks + 1) * SafeStreetWidth;
    const float HalfSpan = CitySpan * 0.5f;
    const float CurbOffset = SafeStreetWidth * 0.5f + 73.0f;
    const float SafeSpacing = FMath::Max(300.0f, LampSpacing);
    const int32 AlongCount = FMath::Max(1, FMath::CeilToInt(CitySpan / SafeSpacing));
    const int32 SafeMaxLights = FMath::Clamp(MaxActiveLights, 1, 64);

    TArray<FVector> CandidateLocations;
    for (int32 StreetIndex = 0; StreetIndex <= SafeBlocks; ++StreetIndex)
    {
        const float StreetCoordinate = -HalfSpan + SafeStreetWidth * 0.5f
            + StreetIndex * (SafeBlockSize + SafeStreetWidth);

        for (int32 LampIndex = 0; LampIndex <= AlongCount; ++LampIndex)
        {
            const float Along = -HalfSpan + CitySpan * LampIndex / AlongCount;
            CandidateLocations.Add(FVector(StreetCoordinate + CurbOffset, Along, 350.0f));
            CandidateLocations.Add(FVector(StreetCoordinate - CurbOffset, Along, 350.0f));
            CandidateLocations.Add(FVector(Along, StreetCoordinate + CurbOffset, 350.0f));
            CandidateLocations.Add(FVector(Along, StreetCoordinate - CurbOffset, 350.0f));
        }
    }

    // Evenly sample the grid so the light count remains capped on mobile.
    const int32 Count = FMath::Min(SafeMaxLights, CandidateLocations.Num());
    for (int32 Index = 0; Index < Count; ++Index)
    {
        const int32 CandidateIndex = Count == 1
            ? 0
            : FMath::RoundToInt(static_cast<float>(Index) * (CandidateLocations.Num() - 1) / (Count - 1));

        UPointLightComponent* Light = NewObject<UPointLightComponent>(this);
        if (!Light)
        {
            continue;
        }

        Light->SetupAttachment(SceneRoot);
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetIntensity(LightIntensity);
        Light->SetAttenuationRadius(AttenuationRadius);
        Light->SetLightColor(LightColor);
        Light->SetCastShadows(false);
        Light->SetVisibility(false);
        AddInstanceComponent(Light);
        Light->RegisterComponent();
        Light->SetRelativeLocation(CandidateLocations[CandidateIndex]);
        RuntimeLights.Add(Light);
    }
}

void AHorizonStreetLighting::UpdateStreetLights()
{
    if (!DayNightController)
    {
        return;
    }

    const float Time = FMath::Frac(DayNightController->CurrentTimeOfDay);
    const bool bIsNight = (Time >= NightOnTime) || (Time <= NightOffTime);

    for (UPointLightComponent* Light : RuntimeLights)
    {
        if (IsValid(Light))
        {
            Light->SetVisibility(bIsNight);
        }
    }
}
