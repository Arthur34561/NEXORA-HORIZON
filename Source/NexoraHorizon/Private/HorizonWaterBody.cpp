#include "HorizonWaterBody.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AHorizonWaterBody::AHorizonWaterBody()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    WaterSurface = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WaterSurface"));
    WaterSurface->SetupAttachment(SceneRoot);
    WaterSurface->SetMobility(EComponentMobility::Movable);
    WaterSurface->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WaterSurface->SetGenerateOverlapEvents(false);
    WaterSurface->SetCastShadow(false);
}

void AHorizonWaterBody::RefreshWaterSurface()
{
    if (!WaterSurface)
    {
        return;
    }

    UStaticMesh* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
    if (!Plane)
    {
        return;
    }

    WaterSurface->SetStaticMesh(Plane);
    WaterSurface->SetRelativeLocation(FVector::ZeroVector);
    WaterSurface->SetRelativeRotation(FRotator::ZeroRotator);
    WaterSurface->SetRelativeScale3D(FVector(
        FMath::Max(500.0f, SurfaceSize.X) / 100.0f,
        FMath::Max(500.0f, SurfaceSize.Y) / 100.0f,
        1.0f));

    if (WaterMaterial)
    {
        WaterSurface->SetMaterial(0, WaterMaterial);
    }

    WaterSurface->SetCollisionEnabled(bEnableCollision ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
    WaterSurface->SetGenerateOverlapEvents(bEnableCollision && bGenerateOverlapEvents);
}

bool AHorizonWaterBody::ContainsWorldPoint(FVector WorldPoint) const
{
    const FVector Local = GetActorTransform().InverseTransformPosition(WorldPoint);
    const float HalfX = FMath::Max(500.0f, SurfaceSize.X) * 0.5f;
    const float HalfY = FMath::Max(500.0f, SurfaceSize.Y) * 0.5f;
    return FMath::Abs(Local.X) <= HalfX && FMath::Abs(Local.Y) <= HalfY;
}

float AHorizonWaterBody::GetWaterSurfaceHeight() const
{
    return GetActorLocation().Z;
}
