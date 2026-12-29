#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HorizonWaterInteractionComponent.generated.h"

class AHorizonWaterBody;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHorizonWaterStateChanged, bool, bIsInWater, bool, bIsUnderwater);

UCLASS(ClassGroup=(NEXORA), meta=(BlueprintSpawnableComponent))
class NEXORAHORIZON_API UHorizonWaterInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UHorizonWaterInteractionComponent();

    UFUNCTION(BlueprintPure, Category="NEXORA|Water")
    bool IsInWater() const { return bInWater; }

    UFUNCTION(BlueprintPure, Category="NEXORA|Water")
    bool IsUnderwater() const { return bUnderwater; }

    UFUNCTION(BlueprintPure, Category="NEXORA|Water")
    float GetCurrentWaterDepth() const { return CurrentWaterDepth; }

    /** Call from Enhanced Input/Blueprint axis events while swimming. Values are clamped to -1..1. */
    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void ApplySwimInput(float Forward, float Right, float Vertical);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void SetSwimSpeed(float NewSpeed);

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water")
    FHorizonWaterStateChanged OnWaterStateChanged;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.05", ClampMax="2.0"))
    float DetectionInterval = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="300.0"))
    float SurfaceTolerance = 80.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="100.0"))
    float UnderwaterThreshold = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Swimming", meta=(ClampMin="100.0", ClampMax="1200.0"))
    float SwimSpeed = 300.0f;

protected:
    virtual void BeginPlay() override;

private:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    void UpdateWaterState();

    TWeakObjectPtr<AHorizonWaterBody> CurrentWaterBody;
    float DetectionAccumulator = 0.0f;
    float CurrentWaterDepth = 0.0f;
    bool bInWater = false;
    bool bUnderwater = false;
};
