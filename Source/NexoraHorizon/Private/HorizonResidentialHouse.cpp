#include "HorizonResidentialHouse.h"

#include "HorizonHouseInterior.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AHorizonResidentialHouse::AHorizonResidentialHouse()
{
    PrimaryActorTick.bCanEverTick = true;

    ExteriorGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("ExteriorGeometry"));
    SetRootComponent(ExteriorGeometry);

    MidDetailGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("MidDetailGeometry"));
    MidDetailGeometry->SetupAttachment(ExteriorGeometry);
    MidDetailGeometry->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    NearDetailGeometry = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("NearDetailGeometry"));
    NearDetailGeometry->SetupAttachment(ExteriorGeometry);
    NearDetailGeometry->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        ExteriorGeometry->SetStaticMesh(CubeMesh.Object);
        MidDetailGeometry->SetStaticMesh(CubeMesh.Object);
        NearDetailGeometry->SetStaticMesh(CubeMesh.Object);
    }

    ExteriorGeometry->SetMobility(EComponentMobility::Static);
    MidDetailGeometry->SetMobility(EComponentMobility::Static);
    NearDetailGeometry->SetMobility(EComponentMobility::Static);
}

void AHorizonResidentialHouse::BeginPlay()
{
    Super::BeginPlay();

    if (HouseId.IsEmpty())
    {
        HouseId = FString::Printf(TEXT("house_%u"), GetUniqueID());
    }

    BuildExterior();
    UpdateDistanceState();
}

void AHorizonResidentialHouse::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (IsValid(LoadedInterior))
    {
        LoadedInterior->Destroy();
        LoadedInterior = nullptr;
    }

    Super::EndPlay(EndPlayReason);
}

void AHorizonResidentialHouse::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateDistanceState();
}

void AHorizonResidentialHouse::AddBox(UHierarchicalInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const
{
    if (!Component || !Component->GetStaticMesh())
    {
        return;
    }

    const FVector SafeSize(
        FMath::Max(1.0f, Size.X),
        FMath::Max(1.0f, Size.Y),
        FMath::Max(1.0f, Size.Z));

    Component->AddInstance(FTransform(FRotator::ZeroRotator, Center, SafeSize / 100.0f));
}

void AHorizonResidentialHouse::BuildExterior()
{
    if (!ExteriorGeometry || !MidDetailGeometry || !NearDetailGeometry
        || !ExteriorGeometry->GetStaticMesh() || ExteriorGeometry->GetInstanceCount() > 0)
    {
        return;
    }

    // A low-cost shell with a real central entrance instead of a solid cube.
    AddBox(ExteriorGeometry, FVector(0.0f, 0.0f, 8.0f), FVector(900.0f, 700.0f, 16.0f));
    AddBox(ExteriorGeometry, FVector(-440.0f, 0.0f, 250.0f), FVector(20.0f, 700.0f, 500.0f));
    AddBox(ExteriorGeometry, FVector(440.0f, 0.0f, 250.0f), FVector(20.0f, 700.0f, 500.0f));
    AddBox(ExteriorGeometry, FVector(0.0f, 340.0f, 250.0f), FVector(900.0f, 20.0f, 500.0f));
    AddBox(ExteriorGeometry, FVector(-350.0f, -340.0f, 250.0f), FVector(200.0f, 20.0f, 500.0f));
    AddBox(ExteriorGeometry, FVector(350.0f, -340.0f, 250.0f), FVector(200.0f, 20.0f, 500.0f));
    AddBox(ExteriorGeometry, FVector(0.0f, -340.0f, 475.0f), FVector(500.0f, 20.0f, 50.0f));
    AddBox(ExteriorGeometry, FVector(0.0f, 0.0f, 515.0f), FVector(940.0f, 740.0f, 30.0f));

    // Medium-distance facade features.
    AddBox(MidDetailGeometry, FVector(0.0f, -355.0f, 250.0f), FVector(180.0f, 12.0f, 130.0f));
    AddBox(MidDetailGeometry, FVector(-300.0f, -355.0f, 250.0f), FVector(100.0f, 12.0f, 130.0f));
    AddBox(MidDetailGeometry, FVector(300.0f, -355.0f, 250.0f), FVector(100.0f, 12.0f, 130.0f));

    // Near-only trim and entrance details.
    AddBox(NearDetailGeometry, FVector(0.0f, -360.0f, 95.0f), FVector(115.0f, 18.0f, 190.0f));
    AddBox(NearDetailGeometry, FVector(0.0f, -372.0f, 200.0f), FVector(150.0f, 24.0f, 18.0f));
    AddBox(NearDetailGeometry, FVector(-420.0f, 0.0f, 35.0f), FVector(45.0f, 45.0f, 70.0f));
}

void AHorizonResidentialHouse::UpdateDistanceState()
{
    UWorld* World = GetWorld();
    APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
    APawn* PlayerPawn = PC ? PC->GetPawn() : nullptr;
    if (!PlayerPawn)
    {
        return;
    }

    const float DistanceSquared = FVector::DistSquared(PlayerPawn->GetActorLocation(), GetActorLocation());
    const float LoadDistance = FMath::Max(100.0f, InteriorLoadDistance);
    const float UnloadDistance = FMath::Max(LoadDistance, InteriorUnloadDistance);

    // Hysteresis prevents repeated spawn/destroy when the player stands on the boundary.
    const bool bInteriorIsLoaded = IsValid(LoadedInterior);
    const bool bShouldLoadInterior = bInteriorIsLoaded
        ? DistanceSquared <= FMath::Square(UnloadDistance)
        : DistanceSquared <= FMath::Square(LoadDistance);
    UpdateInterior(bShouldLoadInterior);

    const float NearDistance = FMath::Max(LoadDistance, NearDetailDistance);
    const float MidDistance = FMath::Max(NearDistance, MidDetailDistance);
    EHorizonHouseDetailLevel DesiredLevel = EHorizonHouseDetailLevel::Far;

    if (DistanceSquared <= FMath::Square(NearDistance))
    {
        DesiredLevel = EHorizonHouseDetailLevel::Near;
    }
    else if (DistanceSquared <= FMath::Square(MidDistance))
    {
        DesiredLevel = EHorizonHouseDetailLevel::Mid;
    }

    if (!bHasAppliedDetailLevel || DesiredLevel != CurrentDetailLevel)
    {
        ApplyDetailLevel(DesiredLevel);
    }
}

void AHorizonResidentialHouse::ApplyDetailLevel(EHorizonHouseDetailLevel NewLevel)
{
    CurrentDetailLevel = NewLevel;
    bHasAppliedDetailLevel = true;

    if (ExteriorGeometry)
    {
        ExteriorGeometry->SetVisibility(true, true);
    }
    if (MidDetailGeometry)
    {
        MidDetailGeometry->SetVisibility(NewLevel != EHorizonHouseDetailLevel::Far, true);
    }
    if (NearDetailGeometry)
    {
        NearDetailGeometry->SetVisibility(NewLevel == EHorizonHouseDetailLevel::Near, true);
    }
}

void AHorizonResidentialHouse::UpdateInterior(bool bShouldBeLoaded)
{
    if (bShouldBeLoaded)
    {
        if (!IsValid(LoadedInterior))
        {
            FActorSpawnParameters SpawnParams;
            SpawnParams.Owner = this;
            SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            LoadedInterior = GetWorld()->SpawnActor<AHorizonHouseInterior>(
                AHorizonHouseInterior::StaticClass(), GetActorTransform(), SpawnParams);
        }
        return;
    }

    if (IsValid(LoadedInterior))
    {
        LoadedInterior->Destroy();
        LoadedInterior = nullptr;
    }
}
