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

void AHorizonIntersectionController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (DeltaSeconds <= 0.0f)
    {
        return;
    }

    PhaseElapsed += DeltaSeconds;
    float PhaseDuration = GreenDuration;
    switch (CurrentPhase)
    {
        case EHorizonIntersectionPhase::GroupAGreen:
        case EHorizonIntersectionPhase::GroupBGreen:
            PhaseDuration = GreenDuration;
            break;
        case EHorizonIntersectionPhase::GroupAYellow:
        case EHorizonIntersectionPhase::GroupBYellow:
            PhaseDuration = YellowDuration;
            break;
        default:
            PhaseDuration = AllRedClearance;
            break;
    }

    if (PhaseElapsed >= FMath::Max(0.5f, PhaseDuration))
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
