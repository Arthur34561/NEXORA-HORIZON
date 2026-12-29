#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HorizonWaterInteractionComponent.generated.h"

class AHorizonWaterBody;
class UPostProcessComponent;
class UInstancedStaticMeshComponent;
class UStaticMesh;
class UAudioComponent;
class USoundBase;

struct FHorizonBubbleParticle
{
    FVector Position = FVector::ZeroVector;
    FVector Velocity = FVector::ZeroVector;
    float Age = 0.0f;
    float Lifetime = 2.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHorizonWaterStateChanged, bool, bIsInWater, bool, bIsUnderwater);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHorizonOxygenChanged, float, OxygenPercent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHorizonOxygenDepleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FHorizonSwimAnimationUpdate, float, HorizontalSpeed, float, VerticalSpeed, bool, bIsUnderwater);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHorizonWaterSurfaceChanged, bool, bNearSurface, float, CurrentDepth);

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

    UFUNCTION(BlueprintPure, Category="NEXORA|Water|Surface")
    bool IsNearWaterSurface() const { return bNearSurface; }

    UFUNCTION(BlueprintPure, Category="NEXORA|Water|Surface")
    float GetDistanceToWaterSurface() const { return CurrentWaterDepth; }

    UFUNCTION(BlueprintPure, Category="NEXORA|Water|Oxygen")
    float GetOxygenPercent() const { return OxygenPercent; }

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void ApplySwimInput(float Forward, float Right, float Vertical);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Swimming")
    void SetSwimSpeed(float NewSpeed);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Depth Control")
    void SetTargetWaterDepth(float TargetDepth);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Depth Control")
    void ClearTargetWaterDepth();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Water|Oxygen")
    void RefillOxygen();

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water")
    FHorizonWaterStateChanged OnWaterStateChanged;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Oxygen")
    FHorizonOxygenChanged OnOxygenChanged;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Oxygen")
    FHorizonOxygenDepleted OnOxygenDepleted;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Animation")
    FHorizonSwimAnimationUpdate OnSwimAnimationUpdate;

    UPROPERTY(BlueprintAssignable, Category="NEXORA|Water|Surface")
    FHorizonWaterSurfaceChanged OnWaterSurfaceChanged;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.05", ClampMax="2.0"))
    float DetectionInterval = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="300.0"))
    float SurfaceTolerance = 80.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Detection", meta=(ClampMin="0.0", ClampMax="100.0"))
    float UnderwaterThreshold = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Swimming", meta=(ClampMin="100.0", ClampMax="1200.0"))
    float SwimSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Animation", meta=(ClampMin="0.02", ClampMax="0.5"))
    float AnimationUpdateInterval = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Surface", meta=(ClampMin="10.0", ClampMax="500.0"))
    float SurfaceTransitionDepth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Depth Control", meta=(ClampMin="0.0", ClampMax="1.0"))
    float DepthHoldStrength = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Depth Control", meta=(ClampMin="5.0", ClampMax="100.0"))
    float DepthHoldTolerance = 25.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Visual", meta=(ClampMin="0.1", ClampMax="10.0"))
    float PostProcessTransitionSpeed = 3.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Oxygen", meta=(ClampMin="10.0", ClampMax="600.0"))
    float MaxOxygenSeconds = 60.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Oxygen", meta=(ClampMin="0.1", ClampMax="20.0"))
    float OxygenRecoveryMultiplier = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Visual", meta=(ClampMin="0.0", ClampMax="1.0"))
    float UnderwaterEffectBlend = 0.85f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Visual", meta=(ClampMin="0.0", ClampMax="1.0"))
    float UnderwaterTintStrength = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Bubbles", meta=(ClampMin="0.1", ClampMax="5.0"))
    float BubbleSpawnInterval = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Bubbles", meta=(ClampMin="1", ClampMax="40"))
    int32 MaxBubbleParticles = 16;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio")
    TObjectPtr<USoundBase> WaterEntrySound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio")
    TObjectPtr<USoundBase> WaterExitSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio")
    TObjectPtr<USoundBase> UnderwaterAmbientSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio")
    TObjectPtr<USoundBase> BreathWarningSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio", meta=(ClampMin="0.0", ClampMax="10.0"))
    float AudioFadeSeconds = 1.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio", meta=(ClampMin="1.0", ClampMax="60.0"))
    float BreathWarningInterval = 8.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Water|Audio", meta=(ClampMin="1.0", ClampMax="50.0"))
    float BreathWarningThreshold = 25.0f;

protected:
    virtual void BeginPlay() override;

private:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    void UpdateWaterState();
    void UpdateOxygen(float DeltaTime);
    void UpdateUnderwaterPostProcess();
    void UpdateBubbleParticles(float DeltaTime);
    void SpawnBubble();
    void UpdateWaterAudio(bool bWasInWater, bool bWasUnderwater);
    void UpdateBreathAudio(float DeltaTime);
    void UpdateSwimAnimation(float DeltaTime);
    void UpdateDepthHold();
    void UpdatePostProcessTransition(float DeltaTime);

    TWeakObjectPtr<AHorizonWaterBody> CurrentWaterBody;
    TObjectPtr<UPostProcessComponent> UnderwaterPostProcess;
    TObjectPtr<UInstancedStaticMeshComponent> BubbleInstances;
    TObjectPtr<UStaticMesh> BubbleMesh;
    TObjectPtr<UAudioComponent> UnderwaterAmbientAudio;
    TArray<FHorizonBubbleParticle> BubbleParticles;
    float BubbleSpawnAccumulator = 0.0f;
    float BreathAudioAccumulator = 0.0f;
    float AnimationUpdateAccumulator = 0.0f;
    float TargetWaterDepth = 0.0f;
    float TargetPostProcessBlend = 0.0f;

    float DetectionAccumulator = 0.0f;
    float OxygenEventAccumulator = 0.0f;
    float CurrentWaterDepth = 0.0f;
    float OxygenPercent = 100.0f;
    bool bInWater = false;
    bool bUnderwater = false;
    bool bNearSurface = false;
    bool bDepthHoldActive = false;
    bool bOxygenDepletedBroadcast = false;
};
