#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HorizonVehiclePawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class AHorizonCharacter;

UCLASS()
class NEXORAHORIZON_API AHorizonVehiclePawn : public APawn
{
    GENERATED_BODY()

public:
    AHorizonVehiclePawn();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle")
    bool EnterVehicle(AHorizonCharacter* Character);

    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle")
    void ExitVehicle();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle|Mobile")
    void MobileBrakePressed();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle|Mobile")
    void MobileBrakeReleased();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle|Mobile")
    void MobileExitVehicle();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Vehicle|Camera")
    void SetCameraSensitivity(float Sensitivity);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Vehicle", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UStaticMeshComponent> VehicleMesh;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Camera")
    TObjectPtr<UCameraComponent> VehicleCamera;

    UPROPERTY(EditAnywhere, Category="Vehicle|Driving", meta=(ClampMin="0.0"))
    float EngineForce = 950000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Driving", meta=(ClampMin="0.0"))
    float MaxDriveSpeed = 2600.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Driving", meta=(ClampMin="0.0"))
    float SteeringTorque = 180000000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Driving", meta=(ClampMin="0.0"))
    float BrakeForce = 450000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Camera", meta=(ClampMin="0.1", ClampMax="3.0"))
    float CameraYawSensitivity = 1.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Camera", meta=(ClampMin="0.1", ClampMax="3.0"))
    float CameraPitchSensitivity = 1.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Interaction", meta=(ClampMin="0.0"))
    float ExitOffset = 260.0f;

    UPROPERTY()
    TObjectPtr<AHorizonCharacter> DriverCharacter;

    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    bool bBrakePressed = false;

    void MoveThrottle(float Value);
    void MoveSteering(float Value);
    void TurnVehicleCamera(float Value);
    void LookVehicleCamera(float Value);
    void StartBrake();
    void StopBrake();
    void ApplyDrivingForces();
};
