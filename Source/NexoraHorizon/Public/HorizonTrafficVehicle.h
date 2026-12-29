#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonTrafficVehicle.generated.h"

class USplineComponent;
class UStaticMeshComponent;
class AHorizonTrafficLight;

UCLASS()
class NEXORAHORIZON_API AHorizonTrafficVehicle : public AActor
{
    GENERATED_BODY()

public:
    AHorizonTrafficVehicle();

    UFUNCTION(BlueprintPure, Category="Traffic|Driving")
    float GetCurrentSpeed() const { return CurrentSpeed; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Traffic")
    TObjectPtr<UStaticMeshComponent> VehicleMesh;

    UPROPERTY(EditInstanceOnly, Category="Traffic|Route")
    TObjectPtr<USplineComponent> Route;

    UPROPERTY(EditInstanceOnly, Category="Traffic|Signals")
    TObjectPtr<AHorizonTrafficLight> TrafficLight;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float CruiseSpeed = 850.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float Acceleration = 420.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float BrakeDeceleration = 1500.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float StopDetectionDistance = 1300.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving")
    bool bEnableObstacleAvoidance = true;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="100.0"))
    float ObstacleDetectionDistance = 1100.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="10.0"))
    float ObstacleCheckRadius = 90.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float MinimumFollowingDistance = 320.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0", ClampMax="1.0"))
    float FollowingSpeedFactor = 1.0f;

    UPROPERTY(EditAnywhere, Category="Traffic|Driving", meta=(ClampMin="0.0"))
    float RouteStartDistance = 0.0f;

    float CurrentSpeed = 0.0f;
    float RouteDistance = 0.0f;
};
