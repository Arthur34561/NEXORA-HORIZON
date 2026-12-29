#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HorizonPopulationSaveGame.h"
#include "HorizonResidentNPC.h"
#include "HorizonPopulationManager.generated.h"

class AHorizonResidentialHouse;
class AHorizonResidentNPC;
class AHorizonDayNightCycle;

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

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="NEXORA|Personality", meta=(ClampMin="0.0", ClampMax="1.0"))
    float Sociability = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="NEXORA|Personality", meta=(ClampMin="0.0", ClampMax="1.0"))
    float Curiosity = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="NEXORA|Personality", meta=(ClampMin="0.0", ClampMax="1.0"))
    float Patience = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="NEXORA|Personality", meta=(ClampMin="0.0", ClampMax="1.0"))
    float Humor = 0.5f;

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
struct FHorizonSocialBond
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    FString NPCIdA;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    FString NPCIdB;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    float Familiarity = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    float Friendship = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    int32 InteractionCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    FText LastDialogueLine;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    FText RelationshipStage;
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

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Social")
    TArray<FHorizonSocialBond> SocialBonds;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NEXORA|Memory")
    TArray<FHorizonNPCMemoryEvent> NPCMemoryEvents;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Memory")
    TArray<FHorizonNPCMemoryEvent> GetNPCMemoryEvents(const FString& NPCId, int32 MaxEvents = 12) const;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Population")
    bool GetNPCProfile(const FString& NPCId, FHorizonNPCProfile& OutProfile) const;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Economy")
    bool GetBusiness(const FString& BusinessId, FHorizonBusinessRecord& OutBusiness) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Population")
    static EHorizonLifeStage GetLifeStage(int32 Age);

    UFUNCTION(BlueprintPure, Category="NEXORA|Population")
    bool IsEnrolledInSchool(const FString& NPCId) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Economy")
    bool GetNPCBalance(const FString& NPCId, float& OutBalance) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Economy")
    bool GetBusinessBalance(const FString& BusinessId, float& OutBalance) const;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Economy")
    TArray<FHorizonEconomyTransaction> GetEconomyTransactions(const FString& AccountId, int32 MaxTransactions = 20) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Commerce")
    TArray<FHorizonShopProduct> GetShopCatalog(const FString& BusinessId) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Commerce")
    int32 GetNPCItemQuantity(const FString& NPCId, const FString& ProductId) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Needs")
    bool GetNPCNeeds(const FString& NPCId, float& OutHunger, float& OutEnergy) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Needs")
    bool GetNPCWellbeing(const FString& NPCId, float& OutHygiene, float& OutFun, float& OutComfort, float& OutHealth, float& OutMood) const;

    UFUNCTION(BlueprintPure, Category="NEXORA|Commerce")
    int32 GetBusinessStock(const FString& BusinessId, const FString& ProductId) const;

    UFUNCTION(BlueprintCallable, Category="NEXORA|Commerce")
    bool PurchaseProduct(const FString& NPCId, const FString& BusinessId, const FString& ProductId, int32 Quantity, FText& OutMessage);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    void CreateDemoPopulation();
    void SpawnDemoResidences();
    void SpawnDemoResidents();
    void UpdateResidentSchedules();
    void UpdateNPCNeeds();
    void UpdateSocialInteractions();
    void UpdateFamilyInteractions();
    void UpdateNPCMilestones(bool bInitializeMissing = false);
    void InitializeEconomy();
    void InitializeCommerce();
    bool IsProductSoldByBusiness(const FHorizonBusinessRecord& Business, const FString& ProductId) const;
    void UpdateEconomyClock();
    void ProcessDailyEconomy();
    float GetDailySalary(const FHorizonNPCProfile& Profile) const;
    void RecordEconomyTransaction(const FString& AccountId, const FString& RelatedAccountId, const FText& Category, const FText& Description, float Amount);
    bool AreFamilyMembers(const FHorizonNPCProfile& A, const FHorizonNPCProfile& B) const;
    void LoadSocialData();
    void SaveSocialData();
    void RecordNPCMemoryEvent(const FString& NPCId, const FString& RelatedNPCId, const FText& EventType, const FText& Summary);
    FVector GetHomeLocation(const FHorizonNPCProfile& Profile) const;
    FVector GetBedLocation(const FHorizonNPCProfile& Profile) const;
    FVector GetHomeInteractionLocation(const FHorizonNPCProfile& Profile, EHorizonHomeInteraction Interaction) const;
    bool GetWorkLocation(const FHorizonNPCProfile& Profile, FVector& OutLocation) const;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Population")
    TObjectPtr<AHorizonDayNightCycle> DayNightCycle;

    UPROPERTY(EditDefaultsOnly, Category="NEXORA|Population|Schedule", meta=(ClampMin="30.0"))
    float FallbackDayLengthSeconds = 1200.0f;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Population|Schedule")
    float FallbackTimeOfDay = 0.32f;

    float ScheduleRefreshAccumulator = 0.0f;
    float SocialRefreshAccumulator = 0.0f;
    float SocialSaveAccumulator = 0.0f;
    bool bSocialDataDirty = false;
    int64 NextMemorySequence = 1;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Social")
    TMap<FString, float> LastSocialInteractionTimes;
    TMap<FString, float> LastFamilyMemoryTimes;
    float FamilyMemoryRefreshAccumulator = 0.0f;
    float MilestoneRefreshAccumulator = 0.0f;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Memory")
    TArray<FHorizonSavedNPCMilestoneState> NPCMilestoneStates;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Economy")
    TArray<FHorizonSavedNPCFinanceState> NPCFinanceStates;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Economy")
    TArray<FHorizonSavedBusinessFinanceState> BusinessFinanceStates;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Economy")
    TArray<FHorizonEconomyTransaction> EconomyTransactions;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Commerce")
    TArray<FHorizonShopProduct> ShopCatalog;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Commerce")
    TArray<FHorizonSavedBusinessStock> BusinessStocks;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Commerce")
    TArray<FHorizonSavedNPCInventoryItem> NPCInventories;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Commerce")
    TArray<FHorizonSavedNPCShoppingState> NPCShoppingStates;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Needs")
    TArray<FHorizonNPCNeedsState> NPCNeedsStates;

    UPROPERTY(EditDefaultsOnly, Category="NEXORA|Population|Schedule", meta=(ClampMin="0.0", ClampMax="23.0"))
    float SleepStartHour = 22.0f;

    UPROPERTY(EditDefaultsOnly, Category="NEXORA|Population|Schedule", meta=(ClampMin="0.0", ClampMax="23.0"))
    float WakeUpHour = 6.0f;

    float NeedsRefreshAccumulator = 0.0f;
    int64 EconomyDayNumber = 0;
    int64 NextEconomyTransactionSequence = 1;
    float PreviousEconomyTimeOfDay = 0.0f;
    bool bHasPreviousEconomyTime = false;

    UPROPERTY(VisibleInstanceOnly, Category="NEXORA|Population")
    TArray<TObjectPtr<AHorizonResidentNPC>> SpawnedResidents;
    void ValidateRelationships() const;
};
