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

UCLASS()
class NEXORAHORIZON_API UHorizonPopulationSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(SaveGame)
    int32 SaveVersion = 2;

    UPROPERTY(SaveGame)
    TArray<FHorizonSavedSocialBond> SavedSocialBonds;

    UPROPERTY(SaveGame)
    TArray<FHorizonNPCMemoryEvent> SavedMemoryEvents;
};
