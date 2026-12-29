#include "HorizonCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "HorizonWaterInteractionComponent.h"
#include "HorizonVehiclePawn.h"

AHorizonCharacter::AHorizonCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    WaterInteraction = CreateDefaultSubobject<UHorizonWaterInteractionComponent>(TEXT("HorizonWaterInteraction"));

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

    ThirdPersonBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("ThirdPersonBoom"));
    ThirdPersonBoom->SetupAttachment(RootComponent);
    ThirdPersonBoom->TargetArmLength = 360.0f;
    ThirdPersonBoom->bUsePawnControlRotation = true;

    ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
    ThirdPersonCamera->SetupAttachment(ThirdPersonBoom, USpringArmComponent::SocketName);
    ThirdPersonCamera->bUsePawnControlRotation = false;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->SetActive(false);

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AHorizonCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AHorizonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AHorizonCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AHorizonCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("SwimVertical"), this, &AHorizonCharacter::MoveSwimVertical);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AHorizonCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AHorizonCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AHorizonCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AHorizonCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("ToggleCamera"), IE_Pressed, this, &AHorizonCharacter::ToggleCameraPerspective);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AHorizonCharacter::InteractWithVehicle);
}

void AHorizonCharacter::MoveForward(float Value)
{
    if (WaterInteraction && WaterInteraction->IsInWater())
    {
        WaterInteraction->ApplySwimInput(Value, 0.0f, 0.0f);
        return;
    }
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AHorizonCharacter::MoveRight(float Value)
{
    if (WaterInteraction && WaterInteraction->IsInWater())
    {
        WaterInteraction->ApplySwimInput(0.0f, Value, 0.0f);
        return;
    }
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AHorizonCharacter::TurnCamera(float Value)
{
    AddControllerYawInput(Value * CameraYawSensitivity);
}

void AHorizonCharacter::LookCamera(float Value)
{
    AddControllerPitchInput(Value * CameraPitchSensitivity);
}

void AHorizonCharacter::MoveSwimVertical(float Value)
{
    if (WaterInteraction && WaterInteraction->IsInWater() && !FMath::IsNearlyZero(Value))
    {
        WaterInteraction->ApplySwimInput(0.0f, 0.0f, Value);
    }
}

void AHorizonCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AHorizonCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AHorizonCharacter::ToggleCameraPerspective()
{
    bIsFirstPerson = !bIsFirstPerson;
    FirstPersonCamera->SetActive(bIsFirstPerson);
    ThirdPersonCamera->SetActive(!bIsFirstPerson);
    bUseControllerRotationYaw = bIsFirstPerson;
    GetCharacterMovement()->bOrientRotationToMovement = !bIsFirstPerson;
}

void AHorizonCharacter::InteractWithVehicle()
{
    if (!Controller || !GetWorld())
    {
        return;
    }

    const FVector Start = Controller->GetPawn() ? Controller->GetPawn()->GetActorLocation() + FVector(0.0f, 0.0f, 50.0f) : GetActorLocation();
    const FVector End = Start + Controller->GetControlRotation().Vector() * VehicleInteractionRange;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(VehicleInteraction), false, this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AHorizonVehiclePawn* Vehicle = Cast<AHorizonVehiclePawn>(Hit.GetActor()))
        {
            Vehicle->EnterVehicle(this);
        }
    }
}

void AHorizonCharacter::MobileJumpPressed()
{
    Jump();
}

void AHorizonCharacter::MobileJumpReleased()
{
    StopJumping();
}

void AHorizonCharacter::MobileSprintPressed()
{
    StartSprint();
}

void AHorizonCharacter::MobileSprintReleased()
{
    StopSprint();
}

void AHorizonCharacter::MobileToggleCamera()
{
    ToggleCameraPerspective();
}

void AHorizonCharacter::SetCameraSensitivity(float Sensitivity)
{
    CameraYawSensitivity = FMath::Clamp(Sensitivity, 0.1f, 3.0f);
    CameraPitchSensitivity = CameraYawSensitivity;
}

void AHorizonCharacter::MobileInteract()
{
    InteractWithVehicle();
}
