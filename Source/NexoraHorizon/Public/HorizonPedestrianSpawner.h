#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonPedestrianSpawner.generated.h"

class USplineComponent;
class AHorizonPedestrian;

UCLASS()
class NEXORAHORIZON_API AHorizonPedestrianSpawner : public AActor
{
    GENERATED_BODY()

public:
    AHorizonPedestrianSpawner();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditInstanceOnly, Category="Pedestrians|Spawner")
    TObjectPtr<USplineComponent> SpawnRoute;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner")
    TSubclassOf<AHorizonPedestrian> PedestrianClass;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner", meta=(ClampMin="0", ClampMax="40"))
    int32 PedestrianCount = 6;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner", meta=(ClampMin="50.0"))
    float SpawnSpacing = 180.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner", meta=(ClampMin="0.0"))
    float FirstSpawnDistance = 0.0f;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner")
    int32 RandomSeed = 1701;

    UPROPERTY(EditAnywhere, Category="Pedestrians|Spawner", meta=(ClampMin="0.0"))
    float LateralJitter = 35.0f;
};
