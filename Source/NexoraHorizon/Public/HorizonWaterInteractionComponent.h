#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HorizonWaterInteractionComponent.generated.h"

class AHorizonWaterBody;
class UPostProcessComponent;\nclass UInstancedStaticMeshComponent;\nclass UStaticMesh;\n\nstruct FHorizonBubbleParticle\n{\n    FVector Position = FVector::ZeroVector;\n    FVector Velocity = FVector::ZeroVector;\n    float Age = 0.0f;\n    float Lifetime = 2.0f;\n};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHorizonWaterStateChanged, bool, bIsInWater, bool, bIsUnderwater);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHorizonOxygenChanged, float, OxygenPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHorizonOxygenDepleted);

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

    UFUNCTION(BlueprintPure, Category="NEXORA|Water|Oxygen")
    float GetOxygenPercent() const { return OxygenPercent; }

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void ApplySwimInput(float Forward, float Right, float Vertical);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void SetSwimSpeed(float NewSpeed);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Oxygen")
    void RefillOxygen();

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water")
    FHorizonWaterStateChanged OnWaterStateChanged;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Oxygen")
    FHorizonOxygenChanged OnOxygenChanged;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Oxygen")
    FHorizonOxygenDepleted OnOxygenDepleted;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.05", ClampMax="2.0"))
    float DetectionInterval = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="300.0"))
    float SurfaceTolerance = 80.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="100.0"))
    float UnderwaterThreshold = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Swimming", meta=(ClampMin="100.0", ClampMax="1200.0"))
    float SwimSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Oxygen", meta=(ClampMin="10.0", ClampMax="600.0"))
    float MaxOxygenSeconds = 60.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Oxygen", meta=(ClampMin="0.1", ClampMax="20.0"))
    float OxygenRecoveryMultiplier = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Visual", meta=(ClampMin="0.0", ClampMax="1.0"))
    float UnderwaterEffectBlend = 0.85f;

protected:
    virtual void BeginPlay() override;

private:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    void UpdateWaterState();
    void UpdateOxygen(float DeltaTime);
    void UpdateUnderwaterPostProcess();\n    void UpdateBubbleParticles(float DeltaTime);\n    void SpawnBubble();

    TWeakObjectPtr<AHorizonWaterBody> CurrentWaterBody;
    TObjectPtr<UPostProcessComponent> UnderwaterPostProcess;\n    TObjectPtr<UInstancedStaticMeshComponent> BubbleInstances;\n    TObjectPtr<UStaticMesh> BubbleMesh;\n    TArray<FHorizonBubbleParticle> BubbleParticles;\n    float BubbleSpawnAccumulator = 0.0f;

    float DetectionAccumulator = 0.0f;
    float OxygenEventAccumulator = 0.0f;
    float CurrentWaterDepth = 0.0f;
    float OxygenPercent = 100.0f;
    bool bInWater = false;
    bool bUnderwater = false;
    bool bOxygenDepletedBroadcast = false;
};
