#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonCityGenerator.generated.h"

class UHierarchicalInstancedStaticMeshComponent;

UCLASS()
class NEXORAHORIZON_API AHorizonCityGenerator : public AActor
{
    GENERATED_BODY()

public:
    AHorizonCityGenerator();

    virtual void OnConstruction(const FTransform& Transform) override;

    UFUNCTION(CallInEditor, Category="NEXORA|City")
    void GenerateCity();

    UPROPERTY(EditAnywhere, Category="NEXORA|City", meta=(ClampMin="1", ClampMax="20"))
    int32 BlocksPerSide = 5;

    UPROPERTY(EditAnywhere, Category="NEXORA|City", meta=(ClampMin="500.0"))
    float BlockSize = 900.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|City", meta=(ClampMin="100.0"))
    float StreetWidth = 180.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|City")
    int32 RandomSeed = 2026;

    UPROPERTY(EditAnywhere, Category="NEXORA|Street Furniture")
    bool bGenerateStreetLights = true;

    UPROPERTY(EditAnywhere, Category="NEXORA|Street Furniture", meta=(ClampMin="300.0"))
    float StreetLightSpacing = 700.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Buildings", meta=(ClampMin="300.0"))
    float MinBuildingHeight = 350.0f;

    UPROPERTY(EditAnywhere, Category="NEXORA|Buildings", meta=(ClampMin="300.0"))
    float MaxBuildingHeight = 1500.0f;

private:
    UPROPERTY(VisibleAnywhere, Category="NEXORA|City")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|City")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Roads;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|City")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Sidewalks;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|City")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Buildings;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|Street Furniture")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> StreetLightPoles;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|Street Furniture")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> StreetLightArms;

    UPROPERTY(VisibleAnywhere, Category="NEXORA|Street Furniture")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> StreetLightHeads;

    void AddBox(UHierarchicalInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const;
};
