#include "HorizonVegetationSpawner.h"
#include "HorizonBiomeManager.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "Materials/MaterialInterface.h"

AHorizonVegetationSpawner::AHorizonVegetationSpawner()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    TreeInstances = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("TreeInstances"));
    TreeInstances->SetupAttachment(SceneRoot);

    GrassInstances = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("GrassInstances"));
    GrassInstances->SetupAttachment(SceneRoot);

    TreeInstances->SetMobility(EComponentMobility::Static);
    GrassInstances->SetMobility(EComponentMobility::Static);
    TreeInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GrassInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TreeInstances->SetCastShadow(true);
    GrassInstances->SetCastShadow(false);
}

void AHorizonVegetationSpawner::BeginPlay()
{
    Super::BeginPlay();
    if (bAutoGenerateAtBeginPlay)
    {
        GenerateVegetation();
    }
}

void AHorizonVegetationSpawner::ConfigureInstances()
{
    if (TreeInstances)
    {
        TreeInstances->SetStaticMesh(TreeMesh);
        TreeInstances->SetCollisionEnabled(bEnableInstanceCollision ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
        if (TreeMaterial) TreeInstances->SetMaterial(0, TreeMaterial);
    }

    if (GrassInstances)
    {
        GrassInstances->SetStaticMesh(GrassMesh);
        GrassInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        if (GrassMaterial) GrassInstances->SetMaterial(0, GrassMaterial);
    }
}

void AHorizonVegetationSpawner::ClearVegetation()
{
    if (TreeInstances) TreeInstances->ClearInstances();
    if (GrassInstances) GrassInstances->ClearInstances();
}

bool AHorizonVegetationSpawner::FindGroundLocation(const FVector& Candidate, FVector& OutLocation) const
{
    if (!bTraceGround || !GetWorld())
    {
        OutLocation = FVector(Candidate.X, Candidate.Y, GetActorLocation().Z);
        return true;
    }

    FCollisionQueryParams Params(SCENE_QUERY_STAT(NexoraVegetationGround), false, this);
    Params.AddIgnoredActor(this);

    const FVector Start(Candidate.X, Candidate.Y, GetActorLocation().Z + GroundTraceHeight);
    const FVector End(Candidate.X, Candidate.Y, GetActorLocation().Z - GroundTraceDepth);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        OutLocation = Hit.ImpactPoint;
        return true;
    }

    return false;
}

float AHorizonVegetationSpawner::GetRegionalDensity(const FVector& Candidate) const
{
    const float Distance = FVector2D::Distance(
        FVector2D(Candidate.X, Candidate.Y),
        FVector2D(GetActorLocation().X, GetActorLocation().Y));

    if (Distance < FMath::Max(0.0f, ClearRadius))
    {
        return 0.0f;
    }

    const float Radius = FMath::Max(1.0f, SpawnRadius);
    const float EdgeStart = Radius * 0.72f;
    if (Distance <= EdgeStart)
    {
        return 1.0f;
    }

    const float EdgeAlpha = FMath::Clamp((Distance - EdgeStart) / FMath::Max(1.0f, Radius - EdgeStart), 0.0f, 1.0f);
    return FMath::Lerp(1.0f, FMath::Clamp(EdgeDensity, 0.0f, 1.0f), EdgeAlpha);
}

void AHorizonVegetationSpawner::GenerateVegetation()
{
    if (!TreeInstances || !GrassInstances)
    {
        return;
    }

    ConfigureInstances();
    ClearVegetation();

    FRandomStream Random(RandomSeed);
    const FVector Origin = GetActorLocation();
    const float SafeRadius = FMath::Max(500.0f, SpawnRadius);

    auto AddVegetationInstances = [this, &Random, &Origin, SafeRadius](
        UHierarchicalInstancedStaticMeshComponent* Component,
        int32 RequestedCount,
        const FVector2D& ScaleRange,
        float ZOffset,
        bool bIsTree)
    {
        if (!Component || !Component->GetStaticMesh() || RequestedCount <= 0)
        {
            return;
        }

        const int32 SafeCount = FMath::Clamp(RequestedCount, 0, bIsTree ? 500 : 3000);
        const int32 MaxAttempts = SafeCount * 8;
        int32 AddedCount = 0;

        for (int32 Attempt = 0; Attempt < MaxAttempts && AddedCount < SafeCount; ++Attempt)
        {
            const float Angle = Random.FRandRange(0.0f, 2.0f * PI);
            const float Distance = FMath::Sqrt(Random.FRand()) * SafeRadius;
            const FVector Candidate(
                Origin.X + FMath::Cos(Angle) * Distance,
                Origin.Y + FMath::Sin(Angle) * Distance,
                Origin.Z);

            const float BiomeDensity = BiomeManager ? BiomeManager->GetVegetationDensityAtLocation(Candidate) : 1.0f;
            const float PlacementDensity = FMath::Clamp(GetRegionalDensity(Candidate) * BiomeDensity, 0.0f, 1.0f);
            if (Random.FRand() > PlacementDensity)
            {
                continue;
            }

            FVector GroundLocation;
            if (!FindGroundLocation(Candidate, GroundLocation))
            {
                continue;
            }

            const float Scale = Random.FRandRange(
                FMath::Min(ScaleRange.X, ScaleRange.Y),
                FMath::Max(ScaleRange.X, ScaleRange.Y));
            const float Yaw = Random.FRandRange(0.0f, 360.0f);
            const FVector InstanceLocation = GroundLocation + FVector(0.0f, 0.0f, ZOffset);
            const FTransform InstanceTransform(FRotator(0.0f, Yaw, 0.0f), InstanceLocation, FVector(Scale));

            Component->AddInstance(InstanceTransform, true);
            ++AddedCount;
        }
    };

    AddVegetationInstances(TreeInstances, TreeCount, TreeScaleRange, 0.0f, true);
    AddVegetationInstances(GrassInstances, GrassCount, GrassScaleRange, 0.0f, false);
}
