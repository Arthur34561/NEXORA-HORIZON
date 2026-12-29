#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonWindController.generated.h"

class AHorizonWeatherController;
class UMaterialParameterCollection;
class UMaterialParameterCollectionInstance;
class USceneComponent;

/**
 * Publishes a lightweight global wind field to materials through a Material Parameter Collection.
 * Foliage/material graphs must consume these parameters to visibly sway.
 */
UCLASS()
class NEXORAHORIZON_API AHorizonWindController : public AActor
{
    GENERATED_BODY()

public:
    AHorizonWindController();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Wind")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind")
    TObjectPtr<UMaterialParameterCollection> WindParameters;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind")
    TObjectPtr<AHorizonWeatherController> WeatherController;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind|Parameters")
    FName WindDirectionParameter = TEXT("NEXORA_WindDirection");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind|Parameters")
    FName WindStrengthParameter = TEXT("NEXORA_WindStrength");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind|Parameters")
    FName WindGustParameter = TEXT("NEXORA_WindGust");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.0", ClampMax="1.0"))
    float BaseWindStrength = 0.18f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.0", ClampMax="1.0"))
    float RainWindBonus = 0.28f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.0", ClampMax="1.0"))
    float GustAmplitude = 0.16f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.01", ClampMax="2.0"))
    float GustFrequency = 0.22f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.0", ClampMax="360.0"))
    float WindDirectionYaw = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NEXORA|Wind", meta=(ClampMin="0.03", ClampMax="1.0"))
    float ParameterUpdateInterval = 0.1f;

private:
    UPROPERTY(Transient)
    TObjectPtr<UMaterialParameterCollectionInstance> WindCollectionInstance;

    float UpdateTimer = 0.0f;

    void UpdateWindParameters();
};
