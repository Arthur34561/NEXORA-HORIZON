#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonPopulationManager.generated.h"

class AHorizonResidentialHouse;
class AHorizonResidentNPC;

UENUM(BlueprintType)
enum class EHorizonMaritalStatus : uint8
{
    Single,
    Married,
    Divorced,
    Widowed
};

UENUM(BlueprintType)
enum class EHorizonLifeStage : uint8
{
    Child,
    Teen,
    Adult,
    Senior
};

USTRUCT(BlueprintType)
struct FHorizonNPCProfile
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString NPCId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText FullName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0", ClampMax="120"))
    int32 Age = 18;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    EHorizonMaritalStatus MaritalStatus = EHorizonMaritalStatus::Single;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString SpouseNPCId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FString> ParentNPCIds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FString> ChildNPCIds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString HouseId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText JobTitle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString EmployerBusinessId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FString> OwnedBusinessIds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString SchoolId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText SchoolName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText DailyRoutine;
};

USTRUCT(BlueprintType)
struct FHorizonBusinessRecord
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString BusinessId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText BusinessName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText BusinessType;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString OwnerNPCId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FString> EmployeeNPCIds;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString BusinessAddress;
};

UCLASS()
class NEXORAHORIZON_API AHorizonPopulationManager : public AActor
{
    GENERATED_BODY()

public:
    AHorizonPopulationManager();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Population")
    TArray<FHorizonNPCProfile> NPCs;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Economy")
    TArray<FHorizonBusinessRecord> Businesses;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Population")
    bool GetNPCProfile(const FString& NPCId, FHorizonNPCProfile& OutProfile) const;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Economy")
    bool GetBusiness(const FString& BusinessId, FHorizonBusinessRecord& OutBusiness) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Population")
    static EHorizonLifeStage GetLifeStage(int32 Age);

    UFUNCTION(BlueprintPure, Category="NEXORA|Population")
    bool IsEnrolledInSchool(const FString& NPCId) const;

protected:
    virtual void BeginPlay() override;

private:
    void CreateDemoPopulation();
    void SpawnDemoResidences();
    void SpawnDemoResidents();

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Population")
    TArray<TObjectPtr<AHorizonResidentNPC>> SpawnedResidents;
    void ValidateRelationships() const;
};
