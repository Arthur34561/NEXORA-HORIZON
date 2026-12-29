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

UENUM(BlueprintType)
enum class EHorizonHomeInteraction : uint8
{
    None,
    Sitting,
    Reading,
    Hobby,
    Eating,
    Cooking,
    Sleeping,
    Bathroom
};

UCLASS()
class NEXORAHORIZON_API AHorizonResidentNPC : public AActor
{
    GENERATED_BODY()

public:
    AHorizonResidentNPC();

    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="NEXORA|NPC")
    void InitializeResident(const FHorizonResidentVisualData& Data);

    UFUNCTION(BlueprintCallable, Category="NEXORA|NPC|Routine")
    void SetRoutineDestination(const FVector& Destination, const FText& Activity);

    UFUNCTION(BlueprintCallable, Category="NEXORA|NPC|Home")
    void SetHomeInteraction(EHorizonHomeInteraction Interaction, const FVector& Target, const FText& Activity);

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC|Home")
    EHorizonHomeInteraction GetHomeInteraction() const { return HomeInteraction; }

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC|Home")
    bool IsPerformingHomeInteraction() const { return HomeInteraction != EHorizonHomeInteraction::None; }

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC")
    FString GetNPCId() const { return ResidentData.NPCId; }

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC")
    FText GetResidentName() const { return ResidentData.FullName; }

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC|Routine")
    FText GetCurrentActivity() const { return CurrentActivity; }

    UFUNCTION(BlueprintCallable, Category="NEXORA|NPC|Social")
    void StartSocialInteraction(const FText& PartnerName, const FText& DialogueLine, const FVector& PartnerLocation);

    UFUNCTION(BlueprintPure, Category="NEXORA|NPC|Social")
    bool IsAvailableForSocial() const { return !bHasRoutineDestination && !bSocializing; }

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

    UPROPERTY(VisibleAnywhere, Category="NEXORA|NPC|Routine")
    FText CurrentActivity;

    FVector RoutineDestination = FVector::ZeroVector;
    TArray<FVector> NavigationPoints;
    int32 CurrentNavigationPoint = 0;
    float WalkSpeed = 115.0f;
    float WalkAnimationTime = 0.0f;
    bool bHasRoutineDestination = false;
    bool bUsingNavigationPath = false;
    bool bSocializing = false;
    float SocialInteractionTimeRemaining = 0.0f;
    FVector SocialPartnerLocation = FVector::ZeroVector;
    EHorizonHomeInteraction HomeInteraction = EHorizonHomeInteraction::None;
    float HomeInteractionTime = 0.0f;
    float HomeAnimationTime = 0.0f;

    void UpdateNameplate();
    void UpdateHomeInteractionPose(float DeltaSeconds);
    void UpdateWalkAnimation(float DeltaSeconds, bool bWalking);
};
