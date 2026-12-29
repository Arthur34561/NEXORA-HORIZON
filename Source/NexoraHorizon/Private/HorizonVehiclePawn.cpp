#include "HorizonVehiclePawn.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "HorizonCharacter.h"

AHorizonVehiclePawn::AHorizonVehiclePawn()
{
    PrimaryActorTick.bCanEverTick = true;
    VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleMesh"));
    SetRootComponent(VehicleMesh);
    VehicleMesh->SetSimulatePhysics(true);
    VehicleMesh->SetCollisionProfileName(TEXT("PhysicsActor"));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
    CameraBoom->SetupAttachment(VehicleMesh);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 180.0f));
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 7.0f;

    VehicleCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleCamera"));
    VehicleCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    VehicleCamera->bUsePawnControlRotation = false;

    AutoPossessPlayer = EAutoReceiveInput::Disabled;
}

void AHorizonVehiclePawn::BeginPlay()
{
    Super::BeginPlay();
    if (VehicleMesh && VehicleMesh->GetStaticMesh())
    {
        VehicleMesh->SetSimulatePhysics(true);
    }
}

void AHorizonVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AHorizonVehiclePawn::MoveThrottle);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AHorizonVehiclePawn::MoveSteering);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AHorizonVehiclePawn::TurnVehicleCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AHorizonVehiclePawn::LookVehicleCamera);
    PlayerInputComponent->BindAction(TEXT("ExitVehicle"), IE_Pressed, this, &AHorizonVehiclePawn::ExitVehicle);
    PlayerInputComponent->BindAction(TEXT("Brake"), IE_Pressed, this, &AHorizonVehiclePawn::StartBrake);
    PlayerInputComponent->BindAction(TEXT("Brake"), IE_Released, this, &AHorizonVehiclePawn::StopBrake);
}

void AHorizonVehiclePawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ApplyDrivingForces();
}

bool AHorizonVehiclePawn::EnterVehicle(AHorizonCharacter* Character)
{
    if (!Character || DriverCharacter || !Character->GetController() || !VehicleMesh || !VehicleMesh->GetStaticMesh())
    {
        return false;
    }

    AController* PlayerController = Character->GetController();
    DriverCharacter = Character;
    Character->SetActorHiddenInGame(true);
    Character->SetActorEnableCollision(false);
    Character->SetActorLocation(GetActorLocation());
    PlayerController->Possess(this);
    return true;
}

void AHorizonVehiclePawn::ExitVehicle()
{
    if (!DriverCharacter)
    {
        return;
    }

    AController* PlayerController = GetController();
    AHorizonCharacter* Character = DriverCharacter;
    DriverCharacter = nullptr;
    ThrottleInput = 0.0f;
    SteeringInput = 0.0f;
    bBrakePressed = false;

    if (PlayerController)
    {
        PlayerController->Possess(Character);
    }

    const FVector ExitLocation = GetActorLocation() + GetActorRightVector() * ExitOffset + FVector(0.0f, 0.0f, 40.0f);
    Character->SetActorLocation(ExitLocation, false, nullptr, ETeleportType::TeleportPhysics);
    Character->SetActorHiddenInGame(false);
    Character->SetActorEnableCollision(true);
}

void AHorizonVehiclePawn::MoveThrottle(float Value)
{
    ThrottleInput = FMath::Clamp(Value, -1.0f, 1.0f);
}

void AHorizonVehiclePawn::TurnVehicleCamera(float Value)
{
    AddControllerYawInput(Value * CameraYawSensitivity);
}

void AHorizonVehiclePawn::LookVehicleCamera(float Value)
{
    AddControllerPitchInput(Value * CameraPitchSensitivity);
}

void AHorizonVehiclePawn::MoveSteering(float Value)
{
    SteeringInput = FMath::Clamp(Value, -1.0f, 1.0f);
}

void AHorizonVehiclePawn::StartBrake()
{
    bBrakePressed = true;
}

void AHorizonVehiclePawn::StopBrake()
{
    bBrakePressed = false;
}

void AHorizonVehiclePawn::ApplyDrivingForces()
{
    if (!VehicleMesh || !VehicleMesh->IsSimulatingPhysics())
    {
        return;
    }

    const FVector Velocity = VehicleMesh->GetPhysicsLinearVelocity();
    const FVector Forward = GetActorForwardVector();
    const float ForwardSpeed = FVector::DotProduct(Velocity, Forward);

    if (!FMath::IsNearlyZero(ThrottleInput) && (FMath::Abs(ForwardSpeed) < MaxDriveSpeed || FMath::Sign(ThrottleInput) != FMath::Sign(ForwardSpeed)))
    {
        VehicleMesh->AddForce(Forward * ThrottleInput * EngineForce);
    }

    if (bBrakePressed && !Velocity.IsNearlyZero())
    {
        VehicleMesh->AddForce(-Velocity.GetSafeNormal() * BrakeForce);
    }

    if (!FMath::IsNearlyZero(SteeringInput) && FMath::Abs(ForwardSpeed) > 80.0f)
    {
        const float Direction = FMath::Sign(ForwardSpeed);
        VehicleMesh->AddTorqueInRadians(FVector(0.0f, 0.0f, SteeringInput * SteeringTorque * Direction));
    }
}


void AHorizonVehiclePawn::MobileBrakePressed()
{
    StartBrake();
}

void AHorizonVehiclePawn::MobileBrakeReleased()
{
    StopBrake();
}

void AHorizonVehiclePawn::SetCameraSensitivity(float Sensitivity)
{
    CameraYawSensitivity = FMath::Clamp(Sensitivity, 0.1f, 3.0f);
    CameraPitchSensitivity = CameraYawSensitivity;
}

void AHorizonVehiclePawn::MobileExitVehicle()
{
    ExitVehicle();
}
