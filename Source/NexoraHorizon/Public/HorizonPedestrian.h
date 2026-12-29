#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonPedestrian.generated.h"

class USplineComponent;
class UStaticMeshComponent;
class AHorizonPedestrianSignal;

UCLASS()
class NEXORAHORIZON_API AHorizonPedestrian : public AActor
{
    GENERATED_BODY()

public:
    AHorizonPedestrian();

    UFUNCTION(BlueprintPure, Category="NEXORA|Pedestrians")
    float GetCurrentWalkSpeed() const { return CurrentWalkSpeed; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Pedestrians")
    TObjectPtr<UStaticMeshComponent> PedestrianMesh;

    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Route")
    TObjectPtr<USplineComponent> WalkingRoute;

    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Crosswalk")
    TObjectPtr<AHorizonPedestrianSignal> CrossingSignal;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Movement", meta=(ClampMin="0.0"))
    float WalkSpeed = 150.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Movement", meta=(ClampMin="0.0"))
    float Acceleration = 300.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Crosswalk", meta=(ClampMin="0.0"))
    float SignalDetectionDistance = 280.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Route", meta=(ClampMin="0.0"))
    float RouteStartDistance = 0.0f;

    float CurrentWalkSpeed = 0.0f;
    float RouteDistance = 0.0f;
};
