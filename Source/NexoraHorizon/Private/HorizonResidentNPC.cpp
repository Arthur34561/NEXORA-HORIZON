#include "HorizonResidentNPC.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHorizonResidentNPC::AHorizonResidentNPC()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    const ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    const ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    BodyMesh->SetupAttachment(SceneRoot);
    BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f));
    BodyMesh->SetRelativeScale3D(FVector(0.34f, 0.24f, 0.58f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BodyMesh->SetMobility(EComponentMobility::Movable);

    HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
    HeadMesh->SetupAttachment(SceneRoot);
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 174.0f));
    HeadMesh->SetRelativeScale3D(FVector(0.22f, 0.22f, 0.22f));
    HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    LeftLegMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftLeg"));
    LeftLegMesh->SetupAttachment(SceneRoot);
    LeftLegMesh->SetRelativeLocation(FVector(0.0f, -12.0f, 34.0f));
    LeftLegMesh->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.34f));
    LeftLegMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    RightLegMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightLeg"));
    RightLegMesh->SetupAttachment(SceneRoot);
    RightLegMesh->SetRelativeLocation(FVector(0.0f, 12.0f, 34.0f));
    RightLegMesh->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.34f));
    RightLegMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (CubeAsset.Succeeded())
    {
        BodyMesh->SetStaticMesh(CubeAsset.Object);
        LeftLegMesh->SetStaticMesh(CubeAsset.Object);
        RightLegMesh->SetStaticMesh(CubeAsset.Object);
    }
    if (SphereAsset.Succeeded())
    {
        HeadMesh->SetStaticMesh(SphereAsset.Object);
    }

    Nameplate = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Nameplate"));
    Nameplate->SetupAttachment(SceneRoot);
    Nameplate->SetRelativeLocation(FVector(0.0f, 0.0f, 215.0f));
    Nameplate->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));
    Nameplate->SetHorizontalAlignment(EHTA_Center);
    Nameplate->SetVerticalAlignment(EVRTA_TextCenter);
    Nameplate->SetWorldSize(30.0f);
    Nameplate->SetTextRenderColor(FColor(180, 225, 255));
    Nameplate->SetText(FText::FromString(TEXT("NEXORA NPC")));
    Nameplate->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHorizonResidentNPC::InitializeResident(const FHorizonResidentVisualData& Data)
{
    ResidentData = Data;

    const FString Role = Data.Occupation.IsEmpty()
        ? TEXT("Morador")
        : Data.Occupation.ToString();
    const FString Label = FString::Printf(
        TEXT("%s\n%d anos | %s"),
        *Data.FullName.ToString(),
        Data.Age,
        *Role);
    Nameplate->SetText(FText::FromString(Label));

    // Children use a shorter placeholder silhouette; authored character meshes can replace it later.
    const bool bIsYoungerResident = Data.Age < 18;
    const float BodyHeight = bIsYoungerResident ? 0.48f : 0.58f;
    BodyMesh->SetRelativeScale3D(FVector(0.34f, 0.24f, BodyHeight));
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, bIsYoungerResident ? 154.0f : 174.0f));
    Nameplate->SetRelativeLocation(FVector(0.0f, 0.0f, bIsYoungerResident ? 195.0f : 215.0f));
}
