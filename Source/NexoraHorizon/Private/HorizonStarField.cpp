#include "HorizonStarField.h"

#include "HorizonDayNightCycle.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AHorizonStarField::AHorizonStarField()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.5f;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Stars = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Stars"));
    Stars->SetupAttachment(SceneRoot);
    Stars->SetMobility(EComponentMobility::Movable);
    Stars->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Stars->SetCastShadow(false);
    Stars->SetVisibility(false, true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        Stars->SetStaticMesh(SphereMesh.Object);
    }
}

void AHorizonStarField::BeginPlay()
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

    if (StarMaterial)
    {
        Stars->SetMaterial(0, StarMaterial);
    }

    BuildStars();
    UpdateStarVisibility();
}

void AHorizonStarField::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (APawn* PlayerPawn = GetWorld() ? GetWorld()->GetFirstPlayerController()
        ? GetWorld()->GetFirstPlayerController()->GetPawn() : nullptr : nullptr)
    {
        SetActorLocation(PlayerPawn->GetActorLocation());
    }

    UpdateAccumulator += DeltaSeconds;
    if (UpdateAccumulator >= 1.0f)
    {
        UpdateAccumulator = 0.0f;
        UpdateStarVisibility();
    }
}

void AHorizonStarField::BuildStars()
{
    if (!Stars || bStarsBuilt || !Stars->GetStaticMesh())
    {
        return;
    }

    Stars->ClearInstances();
    FRandomStream Random(RandomSeed);
    const int32 SafeCount = FMath::Clamp(StarCount, 50, 3000);
    const float SafeRadius = FMath::Max(10000.0f, SkyRadius);
    const float SafeScale = FMath::Clamp(StarScale, 0.2f, 5.0f);

    for (int32 Index = 0; Index < SafeCount; ++Index)
    {
        // Uniformly distribute points over the upper hemisphere.
        const float Azimuth = Random.FRandRange(0.0f, 2.0f * PI);
        const float Z = Random.FRandRange(0.04f, 1.0f);
        const float Ring = FMath::Sqrt(1.0f - Z * Z);
        const FVector Direction(FMath::Cos(Azimuth) * Ring,
            FMath::Sin(Azimuth) * Ring, Z);

        const FVector Location = Direction * SafeRadius;
        const float SizeVariation = Random.FRandRange(0.55f, 1.45f) * SafeScale;
        const FTransform StarTransform(FRotator::ZeroRotator,
            Location, FVector(SizeVariation / 50.0f));
        Stars->AddInstance(StarTransform);
    }

    bStarsBuilt = true;
}

void AHorizonStarField::UpdateStarVisibility()
{
    if (!Stars || !DayNightController)
    {
        return;
    }

    const float Time = FMath::Frac(DayNightController->CurrentTimeOfDay);
    const bool bNight = (Time >= 0.76f) || (Time <= 0.24f);

    if (bNight != bLastNightState)
    {
        Stars->SetVisibility(bNight, true);
        bLastNightState = bNight;
    }
}
