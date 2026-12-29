#include "HorizonResidentNPC.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "UObject/ConstructorHelpers.h"

AHorizonResidentNPC::AHorizonResidentNPC()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.0f;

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
    CurrentActivity = FText::FromString(TEXT("Em casa"));

    const bool bIsYoungerResident = Data.Age < 18;
    const float BodyHeight = bIsYoungerResident ? 0.48f : 0.58f;
    BodyMesh->SetRelativeScale3D(FVector(0.34f, 0.24f, BodyHeight));
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, bIsYoungerResident ? 154.0f : 174.0f));
    Nameplate->SetRelativeLocation(FVector(0.0f, 0.0f, bIsYoungerResident ? 195.0f : 215.0f));
    UpdateNameplate();
}

void AHorizonResidentNPC::UpdateNameplate()
{
    const FString Role = ResidentData.Occupation.IsEmpty()
        ? TEXT("Morador")
        : ResidentData.Occupation.ToString();
    const FString Label = FString::Printf(
        TEXT("%s\n%d anos | %s\n%s"),
        *ResidentData.FullName.ToString(),
        ResidentData.Age,
        *Role,
        *CurrentActivity.ToString());
    Nameplate->SetText(FText::FromString(Label));
}

void AHorizonResidentNPC::SetRoutineDestination(const FVector& Destination, const FText& Activity)
{
    if (bSocializing) return;

    HomeInteraction = EHorizonHomeInteraction::None;
    HomeInteractionTime = 0.0f;
    const bool bSameDestination = FVector::DistSquared2D(RoutineDestination, Destination) < FMath::Square(50.0f);
    CurrentActivity = Activity;
    UpdateNameplate();

    if (bSameDestination && (bHasRoutineDestination || FVector::DistSquared2D(GetActorLocation(), Destination) <= FMath::Square(20.0f)))
    {
        return;
    }

    RoutineDestination = Destination;
    NavigationPoints.Reset();
    CurrentNavigationPoint = 0;
    bUsingNavigationPath = false;

    if (UNavigationSystemV1* NavigationSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
    {
        UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(
            this, GetActorLocation(), RoutineDestination, this);
        if (Path && Path->IsValid() && !Path->IsPartial() && Path->PathPoints.Num() > 1)
        {
            NavigationPoints = Path->PathPoints;
            CurrentNavigationPoint = 1;
            bUsingNavigationPath = true;
        }
    }

    // If no complete NavMesh route exists, retain the prototype's direct movement fallback.
    bHasRoutineDestination = FVector::DistSquared2D(GetActorLocation(), RoutineDestination) > FMath::Square(20.0f);
}

void AHorizonResidentNPC::SetHomeInteraction(
    EHorizonHomeInteraction Interaction,
    const FVector& Target,
    const FText& Activity)
{
    if (bSocializing || Interaction == EHorizonHomeInteraction::None)
    {
        return;
    }

    const bool bSameInteraction = HomeInteraction == Interaction
        && FVector::DistSquared2D(RoutineDestination, Target) <= FMath::Square(50.0f);
    SetRoutineDestination(Target, Activity);
    HomeInteraction = Interaction;
    if (!bSameInteraction)
    {
        HomeInteractionTime = (Interaction == EHorizonHomeInteraction::Sleeping)
            ? -1.0f : 24.0f;
        HomeAnimationTime = 0.0f;
    }
    UpdateNameplate();
}

void AHorizonResidentNPC::StartSocialInteraction(const FText& PartnerName, const FText& DialogueLine, const FVector& PartnerLocation)
{
    if (!IsAvailableForSocial()) return;

    HomeInteraction = EHorizonHomeInteraction::None;
    bSocializing = true;
    SocialInteractionTimeRemaining = 8.0f;
    SocialPartnerLocation = PartnerLocation;
    CurrentActivity = FText::FromString(FString::Printf(
        TEXT("%s: %s"), *PartnerName.ToString(), *DialogueLine.ToString()));
    UpdateNameplate();
}

void AHorizonResidentNPC::UpdateWalkAnimation(float DeltaSeconds, bool bWalking)
{
    if (bWalking)
    {
        WalkAnimationTime += DeltaSeconds * 7.5f;
        const float Swing = FMath::Sin(WalkAnimationTime) * 22.0f;
        LeftLegMesh->SetRelativeRotation(FRotator(Swing, 0.0f, 0.0f));
        RightLegMesh->SetRelativeRotation(FRotator(-Swing, 0.0f, 0.0f));
        BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f + FMath::Abs(FMath::Sin(WalkAnimationTime * 2.0f)) * 2.5f));
    }
    else
    {
        LeftLegMesh->SetRelativeRotation(FRotator::ZeroRotator);
        RightLegMesh->SetRelativeRotation(FRotator::ZeroRotator);
        BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f));
        BodyMesh->SetRelativeRotation(FRotator::ZeroRotator);
        HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, ResidentData.Age < 18 ? 154.0f : 174.0f));
        HeadMesh->SetRelativeRotation(FRotator::ZeroRotator);
    }
}

void AHorizonResidentNPC::UpdateHomeInteractionPose(float DeltaSeconds)
{
    if (HomeInteraction == EHorizonHomeInteraction::None || bHasRoutineDestination)
    {
        return;
    }

    HomeAnimationTime += DeltaSeconds;
    const float HeadBase = ResidentData.Age < 18 ? 154.0f : 174.0f;
    BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f));
    BodyMesh->SetRelativeRotation(FRotator::ZeroRotator);
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, HeadBase));
    HeadMesh->SetRelativeRotation(FRotator::ZeroRotator);
    LeftLegMesh->SetRelativeRotation(FRotator::ZeroRotator);
    RightLegMesh->SetRelativeRotation(FRotator::ZeroRotator);

    switch (HomeInteraction)
    {
    case EHorizonHomeInteraction::Sitting:
    case EHorizonHomeInteraction::Reading:
    case EHorizonHomeInteraction::Hobby:
        BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 78.0f));
        HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, HeadBase - 27.0f));
        LeftLegMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 18.0f));
        RightLegMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, -18.0f));
        break;

    case EHorizonHomeInteraction::Eating:
        HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f,
            HeadBase + FMath::Sin(HomeAnimationTime * 3.5f) * 3.0f));
        break;

    case EHorizonHomeInteraction::Cooking:
        BodyMesh->SetRelativeRotation(FRotator(0.0f, FMath::Sin(HomeAnimationTime * 1.5f) * 4.0f, 0.0f));
        HeadMesh->SetRelativeRotation(FRotator(FMath::Sin(HomeAnimationTime * 2.0f) * 3.0f, 0.0f, 0.0f));
        break;

    case EHorizonHomeInteraction::Sleeping:
        BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 62.0f));
        BodyMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
        HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, HeadBase - 35.0f));
        LeftLegMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 8.0f));
        RightLegMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, -8.0f));
        break;

    case EHorizonHomeInteraction::Bathroom:
        HeadMesh->SetRelativeRotation(FRotator(FMath::Sin(HomeAnimationTime * 1.2f) * 2.0f, 0.0f, 0.0f));
        break;

    default:
        break;
    }

    if (HomeInteractionTime > 0.0f)
    {
        HomeInteractionTime -= DeltaSeconds;
        if (HomeInteractionTime <= 0.0f)
        {
            HomeInteraction = EHorizonHomeInteraction::None;
            CurrentActivity = FText::FromString(TEXT("Em casa"));
            BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f));
            BodyMesh->SetRelativeRotation(FRotator::ZeroRotator);
            HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, HeadBase));
            HeadMesh->SetRelativeRotation(FRotator::ZeroRotator);
            LeftLegMesh->SetRelativeRotation(FRotator::ZeroRotator);
            RightLegMesh->SetRelativeRotation(FRotator::ZeroRotator);
            UpdateNameplate();
        }
    }
}

void AHorizonResidentNPC::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (bSocializing)
    {
        SocialInteractionTimeRemaining -= DeltaSeconds;
        FVector LookDirection = SocialPartnerLocation - GetActorLocation();
        LookDirection.Z = 0.0f;
        if (!LookDirection.IsNearlyZero())
        {
            SetActorRotation(FMath::RInterpTo(
                GetActorRotation(), LookDirection.Rotation(), DeltaSeconds, 5.0f));
        }
        UpdateWalkAnimation(DeltaSeconds, false);

        if (SocialInteractionTimeRemaining <= 0.0f)
        {
            bSocializing = false;
            CurrentActivity = FText::FromString(TEXT("Pausa social"));
            UpdateNameplate();
        }
        return;
    }

    if (!bHasRoutineDestination)
    {
        UpdateWalkAnimation(DeltaSeconds, false);
        UpdateHomeInteractionPose(DeltaSeconds);
        return;
    }

    FVector Target = RoutineDestination;
    if (bUsingNavigationPath && NavigationPoints.IsValidIndex(CurrentNavigationPoint))
    {
        Target = NavigationPoints[CurrentNavigationPoint];
    }
    Target.Z = GetActorLocation().Z;

    const FVector Current = GetActorLocation();
    const FVector Next = FMath::VInterpConstantTo(Current, Target, DeltaSeconds, WalkSpeed);
    const FVector Direction = Target - Current;
    SetActorLocation(Next, false);

    if (!Direction.IsNearlyZero(1.0f))
    {
        const FRotator DesiredRotation = Direction.Rotation();
        SetActorRotation(FMath::RInterpTo(GetActorRotation(), DesiredRotation, DeltaSeconds, 4.0f));
    }

    UpdateWalkAnimation(DeltaSeconds, true);

    if (FVector::DistSquared2D(Next, Target) <= FMath::Square(20.0f))
    {
        SetActorLocation(Target, false);
        if (bUsingNavigationPath && CurrentNavigationPoint + 1 < NavigationPoints.Num())
        {
            ++CurrentNavigationPoint;
        }
        else
        {
            bHasRoutineDestination = false;
            bUsingNavigationPath = false;
            NavigationPoints.Reset();
        }
    }
}
