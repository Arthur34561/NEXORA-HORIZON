#include "HorizonWindController.h"

#include "HorizonWeatherController.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "EngineUtils.h"

AHorizonWindController::AHorizonWindController()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

void AHorizonWindController::BeginPlay()
{
    Super::BeginPlay();

    if (!WeatherController && GetWorld())
    {
        for (TActorIterator<AHorizonWeatherController> It(GetWorld()); It; ++It)
        {
            WeatherController = *It;
            break;
        }
    }

    if (WindParameters && GetWorld())
    {
        WindCollectionInstance = GetWorld()->GetParameterCollectionInstance(WindParameters);
    }

    UpdateWindParameters();
}

void AHorizonWindController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UpdateTimer += DeltaSeconds;
    const float Interval = FMath::Clamp(ParameterUpdateInterval, 0.03f, 1.0f);
    if (UpdateTimer >= Interval)
    {
        UpdateTimer = 0.0f;
        UpdateWindParameters();
    }
}

void AHorizonWindController::UpdateWindParameters()
{
    if (!WindCollectionInstance)
    {
        return;
    }

    const float Rain = WeatherController
        ? FMath::Clamp(WeatherController->RainStrength, 0.0f, 1.0f)
        : 0.0f;

    const float TimeSeconds = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    const float GustWave = 0.5f + 0.5f * FMath::Sin(TimeSeconds * GustFrequency * 2.0f * PI);
    const float BaseStrength = FMath::Clamp(BaseWindStrength + Rain * RainWindBonus, 0.0f, 1.0f);
    const float Gust = FMath::Clamp(BaseStrength + GustWave * GustAmplitude, 0.0f, 1.0f);

    const float YawRadians = FMath::DegreesToRadians(WindDirectionYaw);
    const FVector Direction(FMath::Cos(YawRadians), FMath::Sin(YawRadians), 0.0f);

    WindCollectionInstance->SetVectorParameterValue(
        WindDirectionParameter,
        FLinearColor(Direction.X, Direction.Y, Direction.Z, 1.0f));
    WindCollectionInstance->SetScalarParameterValue(WindStrengthParameter, BaseStrength);
    WindCollectionInstance->SetScalarParameterValue(WindGustParameter, Gust);
}
