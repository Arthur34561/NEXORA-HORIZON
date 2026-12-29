#include "HorizonRainEffect.h"

#include "HorizonWeatherController.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AHorizonRainEffect::AHorizonRainEffect()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.033f;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    RainStreaks = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("RainStreaks"));
    RainStreaks->SetupAttachment(SceneRoot);
    RainStreaks->SetMobility(EComponentMobility::Movable);
    RainStreaks->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RainStreaks->SetCastShadow(false);
    RainStreaks->SetVisibility(false, true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        RainStreaks->SetStaticMesh(CubeMesh.Object);
    }
}

void AHorizonRainEffect::BeginPlay()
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

    if (RainMaterial)
    {
        RainStreaks->SetMaterial(0, RainMaterial);
    }

    Random.Initialize(RandomSeed);
    BuildRainPool();
    RefreshRainState();
}

void AHorizonRainEffect::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!WeatherController || WeatherController->RainStrength <= KINDA_SMALL_NUMBER)
    {
        if (RainStreaks->IsVisible())
        {
            RainStreaks->SetVisibility(false, true);
        }
        return;
    }

    APawn* PlayerPawn = nullptr;
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        PlayerPawn = PlayerController->GetPawn();
    }

    if (PlayerPawn)
    {
        SetActorLocation(PlayerPawn->GetActorLocation());
    }

    const float Strength = FMath::Clamp(WeatherController->RainStrength, 0.0f, 1.0f);
    const float Speed = FallSpeed * FMath::Lerp(0.65f, 1.25f, Strength);
    const int32 ActiveCount = FMath::Clamp(
        FMath::RoundToInt(LocalPositions.Num() * Strength), 0, LocalPositions.Num());

    for (int32 Index = 0; Index < ActiveCount; ++Index)
    {
        FVector& Position = LocalPositions[Index];
        Position.Z -= Speed * DeltaSeconds;

        if (Position.Z < -100.0f)
        {
            Position.X = Random.FRandRange(-RainAreaRadius, RainAreaRadius);
            Position.Y = Random.FRandRange(-RainAreaRadius, RainAreaRadius);
            Position.Z = Random.FRandRange(RainHeight * 0.65f, RainHeight);
        }

        const FTransform Transform(
            FRotator(-12.0f, 0.0f, 0.0f),
            Position,
            FVector(0.018f, 0.018f, 0.85f));

        RainStreaks->UpdateInstanceTransform(Index, Transform, false, false, true);
    }

    if (!RainStreaks->IsVisible())
    {
        RainStreaks->SetVisibility(true, true);
    }
}

void AHorizonRainEffect::BuildRainPool()
{
    if (!RainStreaks || !RainStreaks->GetStaticMesh() || LocalPositions.Num() > 0)
    {
        return;
    }

    const int32 Count = FMath::Clamp(MaxRainStreaks, 50, 1200);
    LocalPositions.Reserve(Count);

    for (int32 Index = 0; Index < Count; ++Index)
    {
        const FVector Position(
            Random.FRandRange(-RainAreaRadius, RainAreaRadius),
            Random.FRandRange(-RainAreaRadius, RainAreaRadius),
            Random.FRandRange(0.0f, RainHeight));

        LocalPositions.Add(Position);

        const FTransform Transform(
            FRotator(-12.0f, 0.0f, 0.0f),
            Position,
            FVector(0.018f, 0.018f, 0.85f));

        RainStreaks->AddInstance(Transform);
    }
}

void AHorizonRainEffect::RefreshRainState()
{
    const float Strength = WeatherController
        ? FMath::Clamp(WeatherController->RainStrength, 0.0f, 1.0f)
        : 0.0f;

    LastRainStrength = Strength;
    RainStreaks->SetVisibility(Strength > KINDA_SMALL_NUMBER, true);
}
