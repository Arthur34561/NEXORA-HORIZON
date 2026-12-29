#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HorizonCharacter.generated.h"

class UCameraComponent;
class UHorizonWaterInteractionComponent;
class USpringArmComponent;

UCLASS()
class NEXORAHORIZON_API AHorizonCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AHorizonCharacter();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileJumpPressed();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileJumpReleased();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileSprintPressed();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileSprintReleased();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileToggleCamera();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Mobile")
    void MobileInteract();
    UFUNCTION(BlueprintCallable, Category="NEXORA|Camera")
    void SetCameraSensitivity(float Sensitivity);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> ThirdPersonBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> ThirdPersonCamera;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Water", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UHorizonWaterInteractionComponent> WaterInteraction;

    UPROPERTY(EditAnywhere, Category="Movement")
    float WalkSpeed = 420.0f;

    UPROPERTY(EditAnywhere, Category="Movement")
    float SprintSpeed = 700.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Camera", meta=(ClampMin="0.1", ClampMax="3.0"))
    float CameraYawSensitivity = 1.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Camera", meta=(ClampMin="0.1", ClampMax="3.0"))
    float CameraPitchSensitivity = 1.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Vehicle", meta=(ClampMin="100.0"))
    float VehicleInteractionRange = 450.0f;

    bool bIsFirstPerson = false;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void MoveSwimVertical(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void StartSprint();
    void StopSprint();
    void ToggleCameraPerspective();
    void InteractWithVehicle();
};
