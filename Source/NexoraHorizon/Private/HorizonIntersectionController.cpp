#include "HorizonIntersectionController.h"

AHorizonIntersectionController::AHorizonIntersectionController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AHorizonIntersectionController::BeginPlay()
{
    Super::BeginPlay();
    PhaseElapsed = 0.0f;
    CurrentPhase = EHorizonIntersectionPhase::GroupAGreen;
    ApplyPhase();
}

float AHorizonIntersectionController::GetDurationForPhase(EHorizonIntersectionPhase Phase) const
{
    switch (Phase)
    {
        case EHorizonIntersectionPhase::GroupAGreen:
        case EHorizonIntersectionPhase::GroupBGreen:
            return FMath::Max(1.0f, GreenDuration);
        case EHorizonIntersectionPhase::GroupAYellow:
        case EHorizonIntersectionPhase::GroupBYellow:
            return FMath::Max(1.0f, YellowDuration);
        default:
            return FMath::Max(0.5f, AllRedClearance);
    }
}

void AHorizonIntersectionController::SetNetworkOffset(float OffsetSeconds)
{
    const float CycleDuration = 2.0f * (
        FMath::Max(1.0f, GreenDuration) +
        FMath::Max(1.0f, YellowDuration) +
        FMath::Max(0.5f, AllRedClearance));

    float Remaining = FMath::Fmod(OffsetSeconds, CycleDuration);
    if (Remaining < 0.0f)
    {
        Remaining += CycleDuration;
    }

    CurrentPhase = EHorizonIntersectionPhase::GroupAGreen;
    PhaseElapsed = 0.0f;

    while (Remaining >= GetDurationForPhase(CurrentPhase))
    {
        Remaining -= GetDurationForPhase(CurrentPhase);
        AdvancePhase();
    }

    PhaseElapsed = Remaining;
    ApplyPhase();
}

void AHorizonIntersectionController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (DeltaSeconds <= 0.0f)
    {
        return;
    }

    PhaseElapsed += DeltaSeconds;
    if (PhaseElapsed >= GetDurationForPhase(CurrentPhase))
    {
        PhaseElapsed = 0.0f;
        AdvancePhase();
        ApplyPhase();
    }
}

void AHorizonIntersectionController::SetGroup(
    TArray<TObjectPtr<AHorizonTrafficLight>>& Group,
    EHorizonTrafficSignal State)
{
    for (AHorizonTrafficLight* Light : Group)
    {
        if (IsValid(Light))
        {
            Light->SetCoordinatedSignal(State);
        }
    }
}

void AHorizonIntersectionController::ApplyPhase()
{
    switch (CurrentPhase)
    {
        case EHorizonIntersectionPhase::GroupAGreen:
            SetGroup(GroupA, EHorizonTrafficSignal::Green);
            SetGroup(GroupB, EHorizonTrafficSignal::Red);
            break;
        case EHorizonIntersectionPhase::GroupAYellow:
            SetGroup(GroupA, EHorizonTrafficSignal::Yellow);
            SetGroup(GroupB, EHorizonTrafficSignal::Red);
            break;
        case EHorizonIntersectionPhase::AllRedAfterA:
        case EHorizonIntersectionPhase::AllRedAfterB:
            SetGroup(GroupA, EHorizonTrafficSignal::Red);
            SetGroup(GroupB, EHorizonTrafficSignal::Red);
            break;
        case EHorizonIntersectionPhase::GroupBGreen:
            SetGroup(GroupA, EHorizonTrafficSignal::Red);
            SetGroup(GroupB, EHorizonTrafficSignal::Green);
            break;
        case EHorizonIntersectionPhase::GroupBYellow:
            SetGroup(GroupA, EHorizonTrafficSignal::Red);
            SetGroup(GroupB, EHorizonTrafficSignal::Yellow);
            break;
        default:
            SetGroup(GroupA, EHorizonTrafficSignal::Red);
            SetGroup(GroupB, EHorizonTrafficSignal::Red);
            break;
    }
}

void AHorizonIntersectionController::AdvancePhase()
{
    switch (CurrentPhase)
    {
        case EHorizonIntersectionPhase::GroupAGreen: CurrentPhase = EHorizonIntersectionPhase::GroupAYellow; break;
        case EHorizonIntersectionPhase::GroupAYellow: CurrentPhase = EHorizonIntersectionPhase::AllRedAfterA; break;
        case EHorizonIntersectionPhase::AllRedAfterA: CurrentPhase = EHorizonIntersectionPhase::GroupBGreen; break;
        case EHorizonIntersectionPhase::GroupBGreen: CurrentPhase = EHorizonIntersectionPhase::GroupBYellow; break;
        case EHorizonIntersectionPhase::GroupBYellow: CurrentPhase = EHorizonIntersectionPhase::AllRedAfterB; break;
        default: CurrentPhase = EHorizonIntersectionPhase::GroupAGreen; break;
    }
}
