#include "HorizonGameMode.h"

#include "HorizonCharacter.h"
#include "HorizonMobileHUD.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "HorizonCityGenerator.h"
#include "HorizonPopulationManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AHorizonGameMode::AHorizonGameMode()
{
    DefaultPawnClass = AHorizonCharacter::StaticClass();
}

void AHorizonGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh)
    {
        const FTransform FloorTransform(FRotator::ZeroRotator, FVector(0.0f, 0.0f, -60.0f), FVector(100.0f, 100.0f, 0.5f));
        AStaticMeshActor* Floor = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), FloorTransform.GetLocation(), FloorTransform.Rotator());
        if (Floor && Floor->GetStaticMeshComponent())
        {
            Floor->SetActorScale3D(FVector(100.0f, 100.0f, 0.5f));
            Floor->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
            Floor->GetStaticMeshComponent()->SetMobility(EComponentMobility::Static);
            Floor->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        }
    }

    AHorizonCityGenerator* City = World->SpawnActorDeferred<AHorizonCityGenerator>(AHorizonCityGenerator::StaticClass(), FTransform::Identity);
    if (City)
    {
        City->BlocksPerSide = 2;
        City->BlockSize = 700.0f;
        City->StreetWidth = 180.0f;
        City->bGenerateStreetLights = false;
        City->MinBuildingHeight = 500.0f;
        City->MaxBuildingHeight = 1200.0f;
        City->FinishSpawning(FTransform::Identity);
    }

    // Load a lightweight data-driven demo population and its sample residences.
    World->SpawnActor<AHorizonPopulationManager>(
        AHorizonPopulationManager::StaticClass(), FTransform::Identity);
}


void AHorizonGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (IsValid(NewPlayer))
    {
        if (UHorizonMobileHUD* MobileHUD = CreateWidget<UHorizonMobileHUD>(NewPlayer, UHorizonMobileHUD::StaticClass()))
        {
            MobileHUD->AddToPlayerScreen(10);
            NewPlayer->SetInputMode(FInputModeGameAndUI());
            NewPlayer->bShowMouseCursor = false;
        }
    }
}

AActor* AHorizonGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if (IsValid(RuntimePlayerStart))
    {
        return RuntimePlayerStart;
    }

    if (UWorld* World = GetWorld())
    {
        const FTransform StartTransform(FRotator::ZeroRotator, FVector(0.0f, 0.0f, 140.0f), FRotator::ZeroRotator);
        RuntimePlayerStart = World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), StartTransform.GetLocation(), StartTransform.Rotator());
    }

    return RuntimePlayerStart;
}
