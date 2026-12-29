#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "HorizonPopulationSaveGame.generated.h"

USTRUCT()
struct FHorizonSavedSocialBond
{
    GENERATED_BODY()

    UPROPERTY(SaveGame)
    FString NPCIdA;

    UPROPERTY(SaveGame)
    FString NPCIdB;

    UPROPERTY(SaveGame)
    float Familiarity = 0.0f;

    UPROPERTY(SaveGame)
    float Friendship = 0.0f;

    UPROPERTY(SaveGame)
    int32 InteractionCount = 0;

    UPROPERTY(SaveGame)
    FText LastDialogueLine;

    UPROPERTY(SaveGame)
    FText RelationshipStage;
};

USTRUCT(BlueprintType)
struct FHorizonNPCMemoryEvent
{
    GENERATED_BODY()

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString NPCId;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString RelatedNPCId;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FText EventType;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FText Summary;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    int64 TimestampUtc = 0;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    int64 Sequence = 0;
};

USTRUCT()
struct FHorizonSavedNPCMilestoneState
{
    GENERATED_BODY()

    UPROPERTY(SaveGame)
    FString NPCId;

    UPROPERTY(SaveGame)
    int32 Age = 0;

    UPROPERTY(SaveGame)
    FText JobTitle;

    UPROPERTY(SaveGame)
    FString EmployerBusinessId;

    UPROPERTY(SaveGame)
    FString SchoolId;

    UPROPERTY(SaveGame)
    FText SchoolName;

    UPROPERTY(SaveGame)
    FString LastRoutineActivity;
};

USTRUCT()
struct FHorizonSavedNPCFinanceState
{
    GENERATED_BODY()
    UPROPERTY(SaveGame)
    FString NPCId;
    UPROPERTY(SaveGame)
    float Balance = 500.0f;
};

USTRUCT()
struct FHorizonSavedBusinessFinanceState
{
    GENERATED_BODY()
    UPROPERTY(SaveGame)
    FString BusinessId;
    UPROPERTY(SaveGame)
    float CashBalance = 2500.0f;
};

USTRUCT(BlueprintType)
struct FHorizonEconomyTransaction
{
    GENERATED_BODY()

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString AccountId;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString RelatedAccountId;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FText Category;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    FText Description;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Amount = 0.0f;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    int64 DayNumber = 0;

    UPROPERTY(SaveGame, BlueprintReadOnly)
    int64 Sequence = 0;
};

USTRUCT(BlueprintType)
struct FHorizonShopProduct
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadOnly, SaveGame)
    FString ProductId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, SaveGame)
    FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, SaveGame)
    FText Category;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, SaveGame)
    float UnitPrice = 0.0f;
};

USTRUCT(BlueprintType)
struct FHorizonSavedBusinessStock
{
    GENERATED_BODY()
    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString BusinessId;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString ProductId;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    int32 Quantity = 0;
};

USTRUCT(BlueprintType)
struct FHorizonSavedNPCInventoryItem
{
    GENERATED_BODY()
    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString NPCId;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString ProductId;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    int32 Quantity = 0;
};

USTRUCT()
struct FHorizonSavedNPCShoppingState
{
    GENERATED_BODY()
    UPROPERTY(SaveGame)
    FString NPCId;
    UPROPERTY(SaveGame)
    int64 LastShoppingDay = -1;
    UPROPERTY(SaveGame)
    FString PendingProductId;
};

USTRUCT(BlueprintType)
struct FHorizonNPCNeedsState
{
    GENERATED_BODY()
    UPROPERTY(SaveGame, BlueprintReadOnly)
    FString NPCId;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Hunger = 100.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Energy = 100.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Hygiene = 100.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Fun = 75.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Comfort = 75.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Health = 100.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    float Mood = 75.0f;
    UPROPERTY(SaveGame, BlueprintReadOnly)
    bool bSleeping = false;
};

UCLASS()
class NEXORAHORIZON_API UHorizonPopulationSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(SaveGame)
    int32 SaveVersion = 9;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedSocialBond> SavedSocialBonds;

    UPROPERTY(SaveGame)
    TArray<FHorizonNPCMemoryEvent> SavedMemoryEvents;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedNPCMilestoneState> SavedNPCMilestoneStates;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedNPCFinanceState> SavedNPCFinanceStates;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedBusinessFinanceState> SavedBusinessFinanceStates;

    UPROPERTY(SaveGame)
    int64 EconomyDayNumber = 0;

    UPROPERTY(SaveGame)
    TArray<FHorizonEconomyTransaction> SavedEconomyTransactions;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedBusinessStock> SavedBusinessStocks;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedNPCInventoryItem> SavedNPCInventories;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedNPCShoppingState> SavedNPCShoppingStates;

    UPROPERTY(SaveGame)
    TArray<FHorizonNPCNeedsState> SavedNPCNeedsStates;
};
