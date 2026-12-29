#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonTrafficLight.h"
#include "HorizonIntersectionController.generated.h"

UENUM(BlueprintType)
enum class EHorizonIntersectionPhase : uint8
{
    GroupAGreen,
    GroupAYellow,
    AllRedAfterA,
    GroupBGreen,
    GroupBYellow,
    AllRedAfterB
};

UCLASS()
class NEXORAHORIZON_API AHorizonIntersectionController : public AActor
{
    GENERATED_BODY()

public:
    AHorizonIntersectionController();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="Intersection|Network")
    void SetNetworkOffset(float OffsetSeconds);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditInstanceOnly, Category="Intersection|Signals")
    TArray<TObjectPtr<AHorizonTrafficLight>> GroupA;

    UPROPERTY(EditInstanceOnly, Category="Intersection|Signals")
    TArray<TObjectPtr<AHorizonTrafficLight>> GroupB;

    UPROPERTY(EditAnywhere, Category="Intersection|Timing", meta=(ClampMin="1.0"))
    float GreenDuration = 16.0f;

    UPROPERTY(EditAnywhere, Category="Intersection|Timing", meta=(ClampMin="1.0"))
    float YellowDuration = 3.0f;

    UPROPERTY(EditAnywhere, Category="Intersection|Timing", meta=(ClampMin="0.5"))
    float AllRedClearance = 1.5f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Intersection", meta=(AllowPrivateAccess="true"))
    EHorizonIntersectionPhase CurrentPhase = EHorizonIntersectionPhase::GroupAGreen;

    float PhaseElapsed = 0.0f;

    void ApplyPhase();
    void AdvancePhase();
    float GetDurationForPhase(EHorizonIntersectionPhase Phase) const;
    void SetGroup(TArray<TObjectPtr<AHorizonTrafficLight>>& Group, EHorizonTrafficSignal State);
};
