#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonTrafficNetworkCoordinator.generated.h"

class AHorizonIntersectionController;

USTRUCT(BlueprintType)
struct FHorizonIntersectionOffset
{
    GENERATED_BODY()

    UPROPERTY(EditInstanceOnly, Category="Intersection")
    TObjectPtr<AHorizonIntersectionController> Controller = nullptr;

    UPROPERTY(EditInstanceOnly, Category="Intersection", meta=(ClampMin="0.0"))
    float OffsetSeconds = 0.0f;
};

UCLASS()
class NEXORAHORIZON_API AHorizonTrafficNetworkCoordinator : public AActor
{
    GENERATED_BODY()

public:
    AHorizonTrafficNetworkCoordinator();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(EditInstanceOnly, Category="Traffic Network")
    TArray<FHorizonIntersectionOffset> Intersections;

    bool bOffsetsApplied = false;
};
