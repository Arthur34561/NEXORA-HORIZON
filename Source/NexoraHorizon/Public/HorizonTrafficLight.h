#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonTrafficLight.generated.h"

class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EHorizonTrafficSignal : uint8
{
    Green,
    Yellow,
    Red
};

UCLASS()
class NEXORAHORIZON_API AHorizonTrafficLight : public AActor
{
    GENERATED_BODY()

public:
    AHorizonTrafficLight();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Traffic")
    bool ShouldStopForTraffic(const FVector& VehicleLocation, const FVector& VehicleForward, float DetectionDistance) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Traffic")
    EHorizonTrafficSignal GetSignalState() const { return SignalState; }

    UFUNCTION(BlueprintCallable, Category="NEXORA|Traffic")
    void SetCoordinatedSignal(EHorizonTrafficSignal NewState);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Traffic")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Traffic")
    TObjectPtr<UStaticMeshComponent> SignalMesh;

    UPROPERTY(EditAnywhere, Category="Traffic|Cycle", meta=(ClampMin="1.0"))
    float GreenDuration = 14.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Cycle", meta=(ClampMin="1.0"))
    float YellowDuration = 3.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Cycle", meta=(ClampMin="1.0"))
    float RedDuration = 14.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Cycle")
    bool bStartGreen = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Traffic", meta=(AllowPrivateAccess="true"))
    EHorizonTrafficSignal SignalState = EHorizonTrafficSignal::Green;

    bool bExternallyControlled = false;
    float PhaseTime = 0.0f;
    void AdvanceSignal();
};
