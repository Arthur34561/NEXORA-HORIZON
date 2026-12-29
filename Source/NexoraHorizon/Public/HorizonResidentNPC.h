#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonResidentNPC.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

USTRUCT(BlueprintType)
struct FHorizonResidentVisualData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="NEXORA|NPC")
    FString NPCId;

    UPROPERTY(BlueprintReadOnly, Category="NEXORA|NPC")
    FText FullName;

    UPROPERTY(BlueprintReadOnly, Category="NEXORA|NPC")
    int32 Age = 18;

    UPROPERTY(BlueprintReadOnly, Category="NEXORA|NPC")
    FText Occupation;
};

UCLASS()
class NEXORAHORIZON_API AHorizonResidentNPC : public AActor
{
    GENERATED_BODY()

public:
    AHorizonResidentNPC();

    UFUNCTION(BlueprintCallable, Category="NEXORA|NPC")
    void InitializeResident(const FHorizonResidentVisualData& Data);

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC")
    FString GetNPCId() const { return ResidentData.NPCId; }

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC")
    FText GetResidentName() const { return ResidentData.FullName; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<UStaticMeshComponent> BodyMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<UStaticMeshComponent> HeadMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<UStaticMeshComponent> LeftLegMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<UStaticMeshComponent> RightLegMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|NPC")
    TObjectPtr<UTextRenderComponent> Nameplate;

private:
    UPROPERTY(VisibleAnywhere, Category="NEXORA|NPC")
    FHorizonResidentVisualData ResidentData;
};
