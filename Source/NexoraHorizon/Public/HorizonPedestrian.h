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

    UFUNCTION(BlueprintCallable, Category="NEXORA|Pedestrians")
    void InitializePedestrian(USplineComponent* InitialRoute, float StartDistance);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Pedestrians")
    TObjectPtr<UStaticMeshComponent> PedestrianMesh;

    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Route")
    TObjectPtr<USplineComponent> WalkingRoute;

    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Route")
    TArray<TObjectPtr<USplineComponent>> AlternativeRoutes;

    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Crosswalk")
    TObjectPtr<AHorizonPedestrianSignal> CrossingSignal;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Movement", meta=(ClampMin="0.0"))
    float WalkSpeed = 150.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Movement", meta=(ClampMin="0.0"))
    float Acceleration = 300.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Crosswalk", meta=(ClampMin="0.0"))
    float SignalDetectionDistance = 280.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Avoidance")
    bool bEnableObstacleAvoidance = true;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Avoidance", meta=(ClampMin="50.0"))
    float ObstacleDetectionDistance = 240.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Avoidance", meta=(ClampMin="10.0"))
    float ObstacleCheckRadius = 34.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Avoidance", meta=(ClampMin="0.0"))
    float FollowingDistance = 75.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Route", meta=(ClampMin="0.0"))
    float RouteStartDistance = 0.0f;

    float CurrentWalkSpeed = 0.0f;
    float RouteDistance = 0.0f;
    FRandomStream RouteRandom;
    void SelectAlternativeRoute();
};
