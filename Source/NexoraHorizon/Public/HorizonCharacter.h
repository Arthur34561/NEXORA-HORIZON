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

    UPROPERTY(EditAnywhere, Category="NEXORA|Vehicle", meta=(ClampMin="100.0"))
    float VehicleInteractionRange = 450.0f;

    bool bIsFirstPerson = false;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void MoveSwimVertical(float Value);
    void StartSprint();
    void StopSprint();
    void ToggleCameraPerspective();
    void InteractWithVehicle();
};
