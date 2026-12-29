#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonPedestrianSignal.generated.h"

class UStaticMeshComponent;
class USceneComponent;

UENUM(BlueprintType)
enum class EHorizonPedestrianSignalState : uint8
{
    Stop,
    Walk,
    FlashingClearance
};

UCLASS()
class NEXORAHORIZON_API AHorizonPedestrianSignal : public AActor
{
    GENERATED_BODY()

public:
    AHorizonPedestrianSignal();

    UFUNCTION(BlueprintCallable, Category="NEXORA|Pedestrians")
    void SetPedestrianState(EHorizonPedestrianSignalState NewState);

    UFUNCTION(BlueprintPure, Category="NEXORA|Pedestrians")
    EHorizonPedestrianSignalState GetPedestrianState() const { return SignalState; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category="Pedestrians")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Pedestrians")
    TObjectPtr<UStaticMeshComponent> SignalMesh;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Signal")
    EHorizonPedestrianSignalState InitialState = EHorizonPedestrianSignalState::Stop;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pedestrians|Signal", meta=(AllowPrivateAccess="true"))
    EHorizonPedestrianSignalState SignalState = EHorizonPedestrianSignalState::Stop;
};
