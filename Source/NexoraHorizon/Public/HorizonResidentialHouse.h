#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonResidentialHouse.generated.h"

class AHorizonHouseInterior;
class UHierarchicalInstancedStaticMeshComponent;

UENUM(BlueprintType)
enum class EHorizonHouseDetailLevel : uint8
{
    Near,
    Mid,
    Far
};

UCLASS()
class NEXORAHORIZON_API AHorizonResidentialHouse : public AActor
{
    GENERATED_BODY()

public:
    AHorizonResidentialHouse();

    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="NEXORA|Ownership")
    FString HouseId;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="NEXORA|Ownership")
    FString OwnerNPCId;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="NEXORA|Ownership")
    FText OwnerNPCName;

    UPROPERTY(EditAnywhere, Category="NEXORA|Streaming", meta=(ClampMin="100.0"))
    float InteriorLoadDistance = 1800.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Streaming", meta=(ClampMin="100.0"))
    float InteriorUnloadDistance = 2200.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Streaming", meta=(ClampMin="100.0"))
    float NearDetailDistance = 2500.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Streaming", meta=(ClampMin="100.0"))
    float MidDetailDistance = 6000.0f;

    UFUNCTION(BlueprintPure, Category="NEXORA|Ownership")
    bool HasAssignedOwner() const { return !OwnerNPCId.IsEmpty(); }

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    UPROPERTY(VisibleAnywhere, Category="NEXORA|House")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> ExteriorGeometry;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|House")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> MidDetailGeometry;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|House")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> NearDetailGeometry;

    UPROPERTY(Transient)
    TObjectPtr<AHorizonHouseInterior> LoadedInterior;

    EHorizonHouseDetailLevel CurrentDetailLevel = EHorizonHouseDetailLevel::Near;
    bool bHasAppliedDetailLevel = false;

    void AddBox(UHierarchicalInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const;
    void BuildExterior();
    void UpdateDistanceState();
    void ApplyDetailLevel(EHorizonHouseDetailLevel NewLevel);
    void UpdateInterior(bool bShouldBeLoaded);
};
