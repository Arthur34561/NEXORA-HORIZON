#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonHouseInterior.generated.h"

class UHierarchicalInstancedStaticMeshComponent;

UCLASS()
class NEXORAHORIZON_API AHorizonHouseInterior : public AActor
{
    GENERATED_BODY()

public:
    AHorizonHouseInterior();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category="NEXORA|House")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> RoomGeometry;

    void AddBox(const FVector& Center, const FVector& Size);
    void BuildRoom();
};
