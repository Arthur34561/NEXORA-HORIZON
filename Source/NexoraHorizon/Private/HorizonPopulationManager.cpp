#include "HorizonPopulationManager.h"

#include "HorizonResidentialHouse.h"
#include "HorizonResidentNPC.h"
#include "HorizonDayNightCycle.h"
#include "HorizonPopulationSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "Engine/World.h"

AHorizonPopulationManager::AHorizonPopulationManager()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 2.0f;
}

void AHorizonPopulationManager::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    CreateDemoPopulation();
    LoadSocialData();
    InitializeEconomy();
    InitializeCommerce();
    SpawnDemoResidences();
    SpawnDemoResidents();

    for (TActorIterator<AHorizonDayNightCycle> It(World); It; ++It)
    {
        DayNightCycle = *It;
        break;
    }

    UpdateNPCMilestones(true);
    PreviousEconomyTimeOfDay = DayNightCycle ? DayNightCycle->CurrentTimeOfDay : FallbackTimeOfDay;
    bHasPreviousEconomyTime = true;
    UpdateResidentSchedules();
    ValidateRelationships();
}

void AHorizonPopulationManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!DayNightCycle)
    {
        const float SafeDayLength = FMath::Max(30.0f, FallbackDayLengthSeconds);
        FallbackTimeOfDay = FMath::Frac(FallbackTimeOfDay + DeltaSeconds / SafeDayLength);
    }

    UpdateEconomyClock();

    ScheduleRefreshAccumulator += DeltaSeconds;
    if (ScheduleRefreshAccumulator >= 10.0f)
    {
        ScheduleRefreshAccumulator = 0.0f;
        UpdateResidentSchedules();
    }

    NeedsRefreshAccumulator += DeltaSeconds;
    if (NeedsRefreshAccumulator >= 30.0f)
    {
        NeedsRefreshAccumulator = 0.0f;
        UpdateNPCNeeds();
    }

    if (bSocialDataDirty)
    {
        SocialSaveAccumulator += DeltaSeconds;
        if (SocialSaveAccumulator >= 15.0f)
        {
            SaveSocialData();
        }
    }

    MilestoneRefreshAccumulator += DeltaSeconds;
    if (MilestoneRefreshAccumulator >= 20.0f)
    {
        MilestoneRefreshAccumulator = 0.0f;
        UpdateNPCMilestones();
    }

    FamilyMemoryRefreshAccumulator += DeltaSeconds;
    if (FamilyMemoryRefreshAccumulator >= 12.0f)
    {
        FamilyMemoryRefreshAccumulator = 0.0f;
        UpdateFamilyInteractions();
    }

    SocialRefreshAccumulator += DeltaSeconds;
    if (SocialRefreshAccumulator >= 6.0f)
    {
        SocialRefreshAccumulator = 0.0f;
        UpdateSocialInteractions();
    }
}

FVector AHorizonPopulationManager::GetHomeLocation(const FHorizonNPCProfile& Profile) const
{
    if (Profile.HouseId == TEXT("house_silva")) return FVector(1250.0f, -250.0f, 0.0f);
    if (Profile.HouseId == TEXT("house_beatriz")) return FVector(1250.0f, 750.0f, 0.0f);
    if (Profile.HouseId == TEXT("house_costa")) return FVector(2300.0f, -250.0f, 0.0f);
    return FVector(0.0f, 0.0f, 0.0f);
}

FVector AHorizonPopulationManager::GetBedLocation(const FHorizonNPCProfile& Profile) const
{
    if (Profile.HouseId == TEXT("house_silva")) return FVector(1065.0f, -125.0f, 0.0f);
    if (Profile.HouseId == TEXT("house_beatriz")) return FVector(1065.0f, 875.0f, 0.0f);
    if (Profile.HouseId == TEXT("house_costa")) return FVector(2115.0f, -125.0f, 0.0f);
    return GetHomeLocation(Profile);
}

FVector AHorizonPopulationManager::GetHomeInteractionLocation(
    const FHorizonNPCProfile& Profile,
    EHorizonHomeInteraction Interaction) const
{
    FVector Offset = FVector::ZeroVector;
    switch (Interaction)
    {
    case EHorizonHomeInteraction::Cooking:
        Offset = FVector(195.0f, 215.0f, 0.0f);
        break;
    case EHorizonHomeInteraction::Eating:
        Offset = FVector(5.0f, 125.0f, 0.0f);
        break;
    case EHorizonHomeInteraction::Sitting:
    case EHorizonHomeInteraction::Reading:
    case EHorizonHomeInteraction::Hobby:
        Offset = FVector(120.0f, -180.0f, 0.0f);
        break;
    case EHorizonHomeInteraction::Bathroom:
        Offset = FVector(-205.0f, -190.0f, 0.0f);
        break;
    default:
        return GetHomeLocation(Profile);
    }
    return GetHomeLocation(Profile) + FVector(0.0f, 0.0f, 0.0f)
        + Offset - FVector(0.0f, 0.0f, 0.0f);
}

bool AHorizonPopulationManager::GetWorkLocation(const FHorizonNPCProfile& Profile, FVector& OutLocation) const
{
    FString BusinessId = Profile.EmployerBusinessId;
    if (BusinessId.IsEmpty() && Profile.OwnedBusinessIds.Num() > 0)
    {
        BusinessId = Profile.OwnedBusinessIds[0];
    }

    if (BusinessId == TEXT("biz_silva_market"))
    {
        OutLocation = FVector(-850.0f, -250.0f, 0.0f);
        return true;
    }
    if (BusinessId == TEXT("biz_horizon_school"))
    {
        OutLocation = FVector(0.0f, 1050.0f, 0.0f);
        return true;
    }
    if (BusinessId == TEXT("biz_horizon_clinic"))
    {
        OutLocation = FVector(-1050.0f, 850.0f, 0.0f);
        return true;
    }
    if (BusinessId == TEXT("biz_costa_garage"))
    {
        OutLocation = FVector(2300.0f, 950.0f, 0.0f);
        return true;
    }
    return false;
}

void AHorizonPopulationManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (bSocialDataDirty)
    {
        SaveSocialData();
    }
    Super::EndPlay(EndPlayReason);
}

void AHorizonPopulationManager::LoadSocialData()
{
    static const FString SlotName = TEXT("NexoraHorizon_NPCSocial_v1");
    if (!UGameplayStatics::DoesSaveGameExist(SlotName, 0))
    {
        return;
    }

    USaveGame* LoadedObject = UGameplayStatics::LoadGameFromSlot(SlotName, 0);
    UHorizonPopulationSaveGame* SaveData = Cast<UHorizonPopulationSaveGame>(LoadedObject);
    if (!SaveData || (SaveData->SaveVersion < 1 || SaveData->SaveVersion > 9))
    {
        UE_LOG(LogTemp, Warning, TEXT("HORIZON NPC social save missing or unsupported."));
        return;
    }

    SocialBonds.Reset();
    for (const FHorizonSavedSocialBond& SavedBond : SaveData->SavedSocialBonds)
    {
        const bool bHasA = NPCs.ContainsByPredicate([&SavedBond](const FHorizonNPCProfile& Profile)
        {
            return Profile.NPCId == SavedBond.NPCIdA;
        });
        const bool bHasB = NPCs.ContainsByPredicate([&SavedBond](const FHorizonNPCProfile& Profile)
        {
            return Profile.NPCId == SavedBond.NPCIdB;
        });
        if (!bHasA || !bHasB || SavedBond.NPCIdA == SavedBond.NPCIdB)
        {
            continue;
        }

        FHorizonSocialBond Bond;
        Bond.NPCIdA = SavedBond.NPCIdA;
        Bond.NPCIdB = SavedBond.NPCIdB;
        Bond.Familiarity = FMath::Clamp(SavedBond.Familiarity, 0.0f, 100.0f);
        Bond.Friendship = FMath::Clamp(SavedBond.Friendship, 0.0f, 100.0f);
        Bond.InteractionCount = FMath::Max(0, SavedBond.InteractionCount);
        Bond.LastDialogueLine = SavedBond.LastDialogueLine;
        Bond.RelationshipStage = SavedBond.RelationshipStage;
        SocialBonds.Add(MoveTemp(Bond));
    }

    NPCMemoryEvents.Reset();
    if (SaveData->SaveVersion >= 2)
    {
        for (const FHorizonNPCMemoryEvent& SavedEvent : SaveData->SavedMemoryEvents)
        {
            const bool bKnownNPC = NPCs.ContainsByPredicate([&SavedEvent](const FHorizonNPCProfile& Profile)
            {
                return Profile.NPCId == SavedEvent.NPCId;
            });
            const bool bKnownRelatedNPC = SavedEvent.RelatedNPCId.IsEmpty() || NPCs.ContainsByPredicate([&SavedEvent](const FHorizonNPCProfile& Profile)
            {
                return Profile.NPCId == SavedEvent.RelatedNPCId;
            });
            if (!bKnownNPC || !bKnownRelatedNPC || SavedEvent.Summary.IsEmpty())
            {
                continue;
            }
            NPCMemoryEvents.Add(SavedEvent);
            NextMemorySequence = FMath::Max(NextMemorySequence, SavedEvent.Sequence + 1);
        }
    }

    NPCMilestoneStates.Reset();
    if (SaveData->SaveVersion >= 3)
    {
        for (const FHorizonSavedNPCMilestoneState& SavedState : SaveData->SavedNPCMilestoneStates)
        {
            if (NPCs.ContainsByPredicate([&SavedState](const FHorizonNPCProfile& Profile)
                { return Profile.NPCId == SavedState.NPCId; }))
            {
                NPCMilestoneStates.Add(SavedState);
            }
        }
    }

    NPCFinanceStates.Reset();
    BusinessFinanceStates.Reset();
    EconomyDayNumber = 0;
    if (SaveData->SaveVersion >= 4)
    {
        for (const FHorizonSavedNPCFinanceState& SavedState : SaveData->SavedNPCFinanceStates)
        {
            if (NPCs.ContainsByPredicate([&SavedState](const FHorizonNPCProfile& Profile)
                { return Profile.NPCId == SavedState.NPCId; }))
            {
                FHorizonSavedNPCFinanceState& State = NPCFinanceStates.AddDefaulted_GetRef();
                State.NPCId = SavedState.NPCId;
                State.Balance = FMath::Clamp(SavedState.Balance, -1000000.0f, 100000000.0f);
            }
        }
        for (const FHorizonSavedBusinessFinanceState& SavedState : SaveData->SavedBusinessFinanceStates)
        {
            if (Businesses.ContainsByPredicate([&SavedState](const FHorizonBusinessRecord& Business)
                { return Business.BusinessId == SavedState.BusinessId; }))
            {
                FHorizonSavedBusinessFinanceState& State = BusinessFinanceStates.AddDefaulted_GetRef();
                State.BusinessId = SavedState.BusinessId;
                State.CashBalance = FMath::Clamp(SavedState.CashBalance, -1000000.0f, 100000000.0f);
            }
        }
        EconomyDayNumber = FMath::Max<int64>(0, SaveData->EconomyDayNumber);
        EconomyTransactions = SaveData->SavedEconomyTransactions;
        for (const FHorizonEconomyTransaction& Transaction : EconomyTransactions)
        {
            NextEconomyTransactionSequence = FMath::Max(NextEconomyTransactionSequence, Transaction.Sequence + 1);
        }
        if (SaveData->SaveVersion >= 5)
        {
            BusinessStocks = SaveData->SavedBusinessStocks;
            NPCInventories = SaveData->SavedNPCInventories;
        }
        if (SaveData->SaveVersion >= 6)
        {
            NPCShoppingStates = SaveData->SavedNPCShoppingStates;
        }
        if (SaveData->SaveVersion >= 7)
        {
            NPCNeedsStates = SaveData->SavedNPCNeedsStates;
            for (FHorizonNPCNeedsState& State : NPCNeedsStates)
            {
                State.Hunger = FMath::Clamp(State.Hunger, 0.0f, 100.0f);
                State.Energy = FMath::Clamp(State.Energy, 0.0f, 100.0f);
                State.Hygiene = SaveData->SaveVersion >= 9 ? FMath::Clamp(State.Hygiene, 0.0f, 100.0f) : 100.0f;
                State.Fun = SaveData->SaveVersion >= 9 ? FMath::Clamp(State.Fun, 0.0f, 100.0f) : 75.0f;
                State.Comfort = SaveData->SaveVersion >= 9 ? FMath::Clamp(State.Comfort, 0.0f, 100.0f) : 75.0f;
                State.Health = SaveData->SaveVersion >= 9 ? FMath::Clamp(State.Health, 0.0f, 100.0f) : 100.0f;
                State.Mood = SaveData->SaveVersion >= 9 ? FMath::Clamp(State.Mood, 0.0f, 100.0f) : 75.0f;
            }
        }
    }

    UE_LOG(LogTemp, Log, TEXT("HORIZON loaded %d social bonds and %d NPC memory events."),
        SocialBonds.Num(), NPCMemoryEvents.Num());
}

void AHorizonPopulationManager::SaveSocialData()
{
    static const FString SlotName = TEXT("NexoraHorizon_NPCSocial_v1");
    UHorizonPopulationSaveGame* SaveData = Cast<UHorizonPopulationSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UHorizonPopulationSaveGame::StaticClass()));
    if (!SaveData)
    {
        UE_LOG(LogTemp, Warning, TEXT("HORIZON could not create NPC social save."));
        return;
    }

    SaveData->SaveVersion = 9;
    SaveData->SavedSocialBonds.Reserve(SocialBonds.Num());
    for (const FHorizonSocialBond& Bond : SocialBonds)
    {
        FHorizonSavedSocialBond& SavedBond = SaveData->SavedSocialBonds.AddDefaulted_GetRef();
        SavedBond.NPCIdA = Bond.NPCIdA;
        SavedBond.NPCIdB = Bond.NPCIdB;
        SavedBond.Familiarity = FMath::Clamp(Bond.Familiarity, 0.0f, 100.0f);
        SavedBond.Friendship = FMath::Clamp(Bond.Friendship, 0.0f, 100.0f);
        SavedBond.InteractionCount = FMath::Max(0, Bond.InteractionCount);
        SavedBond.LastDialogueLine = Bond.LastDialogueLine;
        SavedBond.RelationshipStage = Bond.RelationshipStage;
    }

    SaveData->SavedMemoryEvents = NPCMemoryEvents;
    SaveData->SavedNPCMilestoneStates = NPCMilestoneStates;
    SaveData->SavedNPCFinanceStates = NPCFinanceStates;
    SaveData->SavedBusinessFinanceStates = BusinessFinanceStates;
    SaveData->EconomyDayNumber = EconomyDayNumber;
    SaveData->SavedEconomyTransactions = EconomyTransactions;
    SaveData->SavedBusinessStocks = BusinessStocks;
    SaveData->SavedNPCInventories = NPCInventories;
    SaveData->SavedNPCShoppingStates = NPCShoppingStates;
    SaveData->SavedNPCNeedsStates = NPCNeedsStates;

    if (UGameplayStatics::SaveGameToSlot(SaveData, SlotName, 0))
    {
        bSocialDataDirty = false;
        SocialSaveAccumulator = 0.0f;
        UE_LOG(LogTemp, Log, TEXT("HORIZON saved %d persistent NPC social bonds."), SocialBonds.Num());
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("HORIZON failed to save NPC social bonds; will retry."));
        SocialSaveAccumulator = 0.0f;
    }
}

void AHorizonPopulationManager::RecordNPCMemoryEvent(
    const FString& NPCId,
    const FString& RelatedNPCId,
    const FText& EventType,
    const FText& Summary)
{
    if (NPCId.IsEmpty() || Summary.IsEmpty())
    {
        return;
    }

    const bool bKnownNPC = NPCs.ContainsByPredicate([&NPCId](const FHorizonNPCProfile& Profile)
    {
        return Profile.NPCId == NPCId;
    });
    if (!bKnownNPC)
    {
        return;
    }

    FHorizonNPCMemoryEvent& Event = NPCMemoryEvents.AddDefaulted_GetRef();
    Event.NPCId = NPCId;
    Event.RelatedNPCId = RelatedNPCId;
    Event.EventType = EventType;
    Event.Summary = Summary;
    Event.TimestampUtc = FDateTime::UtcNow().ToUnixTimestamp();
    Event.Sequence = NextMemorySequence++;

    constexpr int32 MaxEventsPerNPC = 12;
    int32 NPCEventCount = 0;
    for (const FHorizonNPCMemoryEvent& Candidate : NPCMemoryEvents)
    {
        if (Candidate.NPCId == NPCId)
        {
            ++NPCEventCount;
        }
    }

    while (NPCEventCount > MaxEventsPerNPC)
    {
        const int32 OldestIndex = NPCMemoryEvents.IndexOfByPredicate([&NPCId](const FHorizonNPCMemoryEvent& Candidate)
        {
            return Candidate.NPCId == NPCId;
        });
        if (OldestIndex == INDEX_NONE)
        {
            break;
        }
        NPCMemoryEvents.RemoveAt(OldestIndex, 1, EAllowShrinking::No);
        --NPCEventCount;
    }

    bSocialDataDirty = true;
}

TArray<FHorizonNPCMemoryEvent> AHorizonPopulationManager::GetNPCMemoryEvents(
    const FString& NPCId,
    int32 MaxEvents) const
{
    TArray<FHorizonNPCMemoryEvent> Result;
    const int32 SafeMaxEvents = FMath::Clamp(MaxEvents, 0, 12);
    if (SafeMaxEvents == 0)
    {
        return Result;
    }

    for (int32 Index = NPCMemoryEvents.Num() - 1; Index >= 0 && Result.Num() < SafeMaxEvents; --Index)
    {
        if (NPCMemoryEvents[Index].NPCId == NPCId)
        {
            Result.Add(NPCMemoryEvents[Index]);
        }
    }
    return Result;
}

void AHorizonPopulationManager::UpdateNPCMilestones(bool bInitializeMissing)
{
    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        FHorizonSavedNPCMilestoneState* Previous = NPCMilestoneStates.FindByPredicate(
            [&Profile](const FHorizonSavedNPCMilestoneState& State)
            {
                return State.NPCId == Profile.NPCId;
            });

        if (!Previous)
        {
            FHorizonSavedNPCMilestoneState& NewState = NPCMilestoneStates.AddDefaulted_GetRef();
            NewState.NPCId = Profile.NPCId;
            NewState.Age = Profile.Age;
            NewState.JobTitle = Profile.JobTitle;
            NewState.EmployerBusinessId = Profile.EmployerBusinessId;
            NewState.SchoolId = Profile.SchoolId;
            NewState.SchoolName = Profile.SchoolName;
            if (!bInitializeMissing)
            {
                UE_LOG(LogTemp, Verbose, TEXT("HORIZON initialized milestone baseline for %s."), *Profile.NPCId);
            }
            continue;
        }

        if (Profile.Age == Previous->Age + 1)
        {
            const FText BirthdaySummary = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "BirthdayMilestone", "Completou {0} anos."),
                FText::AsNumber(Profile.Age));
            RecordNPCMemoryEvent(Profile.NPCId, FString(), FText::FromString(TEXT("Aniversário")), BirthdaySummary);
        }
        else if (Profile.Age < Previous->Age || Profile.Age > Previous->Age + 1)
        {
            UE_LOG(LogTemp, Warning, TEXT("HORIZON ignored non-sequential age change for %s (%d -> %d)."),
                *Profile.NPCId, Previous->Age, Profile.Age);
        }

        const bool bJobChanged = Previous->JobTitle.ToString() != Profile.JobTitle.ToString()
            || Previous->EmployerBusinessId != Profile.EmployerBusinessId;
        if (bJobChanged && (!Profile.JobTitle.IsEmpty() || !Profile.EmployerBusinessId.IsEmpty()))
        {
            const FText JobSummary = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "JobMilestone", "Mudou de trabalho ou função: {0}."),
                Profile.JobTitle.IsEmpty() ? FText::FromString(TEXT("sem cargo informado")) : Profile.JobTitle);
            RecordNPCMemoryEvent(Profile.NPCId, FString(), FText::FromString(TEXT("Trabalho")), JobSummary);
        }

        const bool bSchoolChanged = Previous->SchoolId != Profile.SchoolId
            || Previous->SchoolName.ToString() != Profile.SchoolName.ToString();
        if (bSchoolChanged && (!Profile.SchoolId.IsEmpty() || !Profile.SchoolName.IsEmpty()))
        {
            const FText SchoolSummary = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "SchoolMilestone", "Matrícula ou escola atualizada: {0}."),
                Profile.SchoolName.IsEmpty() ? FText::FromString(TEXT("instituição não informada")) : Profile.SchoolName);
            RecordNPCMemoryEvent(Profile.NPCId, FString(), FText::FromString(TEXT("Educação")), SchoolSummary);
        }

        Previous->Age = Profile.Age;
        Previous->JobTitle = Profile.JobTitle;
        Previous->EmployerBusinessId = Profile.EmployerBusinessId;
        Previous->SchoolId = Profile.SchoolId;
        Previous->SchoolName = Profile.SchoolName;
    }
}

bool AHorizonPopulationManager::AreFamilyMembers(
    const FHorizonNPCProfile& A,
    const FHorizonNPCProfile& B) const
{
    if (A.NPCId == B.NPCId)
    {
        return false;
    }

    if (A.SpouseNPCId == B.NPCId || B.SpouseNPCId == A.NPCId)
    {
        return true;
    }

    if (A.ChildNPCIds.Contains(B.NPCId) || B.ChildNPCIds.Contains(A.NPCId)
        || A.ParentNPCIds.Contains(B.NPCId) || B.ParentNPCIds.Contains(A.NPCId))
    {
        return true;
    }

    for (const FString& ParentId : A.ParentNPCIds)
    {
        if (B.ParentNPCIds.Contains(ParentId))
        {
            return true;
        }
    }

    return false;
}

void AHorizonPopulationManager::UpdateFamilyInteractions()
{
    UWorld* World = GetWorld();
    if (!World || SpawnedResidents.Num() < 2)
    {
        return;
    }

    const float Now = World->GetTimeSeconds();
    constexpr float FamilyRange = 260.0f;
    constexpr float FamilyMemoryCooldown = 300.0f;

    for (int32 IndexA = 0; IndexA < SpawnedResidents.Num(); ++IndexA)
    {
        AHorizonResidentNPC* ResidentA = SpawnedResidents[IndexA];
        if (!IsValid(ResidentA))
        {
            continue;
        }

        const FHorizonNPCProfile* ProfileA = NPCs.FindByPredicate(
            [ResidentA](const FHorizonNPCProfile& Profile)
            {
                return Profile.NPCId == ResidentA->GetNPCId();
            });
        if (!ProfileA)
        {
            continue;
        }

        for (int32 IndexB = IndexA + 1; IndexB < SpawnedResidents.Num(); ++IndexB)
        {
            AHorizonResidentNPC* ResidentB = SpawnedResidents[IndexB];
            if (!IsValid(ResidentB))
            {
                continue;
            }

            const FHorizonNPCProfile* ProfileB = NPCs.FindByPredicate(
                [ResidentB](const FHorizonNPCProfile& Profile)
                {
                    return Profile.NPCId == ResidentB->GetNPCId();
                });
            if (!ProfileB || !AreFamilyMembers(*ProfileA, *ProfileB))
            {
                continue;
            }

            if (FVector::DistSquared2D(ResidentA->GetActorLocation(), ResidentB->GetActorLocation())
                > FMath::Square(FamilyRange))
            {
                continue;
            }

            const FString IdA = ProfileA->NPCId;
            const FString IdB = ProfileB->NPCId;
            const FString PairKey = IdA < IdB ? IdA + TEXT("|") + IdB : IdB + TEXT("|") + IdA;
            const float* LastRecorded = LastFamilyMemoryTimes.Find(PairKey);
            if (LastRecorded && Now - *LastRecorded < FamilyMemoryCooldown)
            {
                continue;
            }

            const int64 UtcNow = FDateTime::UtcNow().ToUnixTimestamp();
            const int64 CooldownSeconds = static_cast<int64>(FamilyMemoryCooldown);
            const bool bRecentPersistedFamilyEvent = NPCMemoryEvents.ContainsByPredicate(
                [&IdA, &IdB, UtcNow, CooldownSeconds](const FHorizonNPCMemoryEvent& Event)
                {
                    const bool bSamePair = Event.EventType.ToString() == TEXT("Convívio familiar")
                        && ((Event.NPCId == IdA && Event.RelatedNPCId == IdB)
                            || (Event.NPCId == IdB && Event.RelatedNPCId == IdA));
                    return bSamePair && Event.TimestampUtc > 0
                        && UtcNow >= Event.TimestampUtc
                        && UtcNow - Event.TimestampUtc < CooldownSeconds;
                });
            if (bRecentPersistedFamilyEvent)
            {
                LastFamilyMemoryTimes.Add(PairKey, Now);
                continue;
            }

            const FText SummaryA = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "FamilyTimeA", "Passou um momento em família com {0}."),
                ProfileB->FullName);
            const FText SummaryB = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "FamilyTimeB", "Passou um momento em família com {0}."),
                ProfileA->FullName);

            RecordNPCMemoryEvent(IdA, IdB, FText::FromString(TEXT("Convívio familiar")), SummaryA);
            RecordNPCMemoryEvent(IdB, IdA, FText::FromString(TEXT("Convívio familiar")), SummaryB);
            LastFamilyMemoryTimes.Add(PairKey, Now);
        }
    }
}

void AHorizonPopulationManager::UpdateSocialInteractions()
{
    UWorld* World = GetWorld();
    if (!World || SpawnedResidents.Num() < 2) return;

    const float Now = World->GetTimeSeconds();
    for (int32 IndexA = 0; IndexA < SpawnedResidents.Num(); ++IndexA)
    {
        AHorizonResidentNPC* ResidentA = SpawnedResidents[IndexA];
        if (!IsValid(ResidentA) || !ResidentA->IsAvailableForSocial()) continue;

        for (int32 IndexB = IndexA + 1; IndexB < SpawnedResidents.Num(); ++IndexB)
        {
            AHorizonResidentNPC* ResidentB = SpawnedResidents[IndexB];
            if (!IsValid(ResidentB) || !ResidentB->IsAvailableForSocial()) continue;

            if (FVector::DistSquared2D(ResidentA->GetActorLocation(), ResidentB->GetActorLocation()) > FMath::Square(350.0f))
            {
                continue;
            }

            const FString IdA = ResidentA->GetNPCId();
            const FString IdB = ResidentB->GetNPCId();
            const FString PairKey = IdA < IdB ? IdA + TEXT("|") + IdB : IdB + TEXT("|") + IdA;
            const float* LastInteraction = LastSocialInteractionTimes.Find(PairKey);
            if (LastInteraction && Now - *LastInteraction < 30.0f) continue;

            FHorizonSocialBond* Bond = SocialBonds.FindByPredicate(
                [&IdA, &IdB](const FHorizonSocialBond& Candidate)
                {
                    return (Candidate.NPCIdA == IdA && Candidate.NPCIdB == IdB)
                        || (Candidate.NPCIdA == IdB && Candidate.NPCIdB == IdA);
                });

            if (!Bond)
            {
                FHorizonSocialBond NewBond;
                NewBond.NPCIdA = IdA < IdB ? IdA : IdB;
                NewBond.NPCIdB = IdA < IdB ? IdB : IdA;
                SocialBonds.Add(NewBond);
                Bond = &SocialBonds.Last();
            }

            const FHorizonNPCProfile* ProfileA = NPCs.FindByPredicate(
                [&IdA](const FHorizonNPCProfile& Candidate) { return Candidate.NPCId == IdA; });
            const FHorizonNPCProfile* ProfileB = NPCs.FindByPredicate(
                [&IdB](const FHorizonNPCProfile& Candidate) { return Candidate.NPCId == IdB; });
            const float Sociability = ProfileA && ProfileB
                ? (ProfileA->Sociability + ProfileB->Sociability) * 0.5f : 0.5f;
            const float Curiosity = ProfileA && ProfileB
                ? (ProfileA->Curiosity + ProfileB->Curiosity) * 0.5f : 0.5f;
            const float Patience = ProfileA && ProfileB
                ? (ProfileA->Patience + ProfileB->Patience) * 0.5f : 0.5f;
            const float Humor = ProfileA && ProfileB
                ? (ProfileA->Humor + ProfileB->Humor) * 0.5f : 0.5f;
            const FText Topics[] = {
                FText::FromString(TEXT("Como foi seu dia?")),
                FText::FromString(TEXT("A cidade está movimentada hoje.")),
                FText::FromString(TEXT("Conhece algum lugar interessante por aqui?")),
                FText::FromString(TEXT("O que você gosta de fazer no tempo livre?")),
                FText::FromString(TEXT("Tem alguma novidade no bairro?"))
            };
            const int32 TopicCount = UE_ARRAY_COUNT(Topics);
            const int32 TopicIndex = (GetTypeHash(PairKey) + (Bond ? Bond->InteractionCount : 0)
                + (Sociability > 0.65f ? 1 : 0) + (Curiosity > 0.65f ? 2 : 0)
                + (Patience > 0.65f ? 3 : 0) + (Humor > 0.65f ? 1 : 0)) % TopicCount;
            const FText DialogueLine = Topics[TopicIndex];
            ResidentA->StartSocialInteraction(ResidentB->GetResidentName(), DialogueLine, ResidentB->GetActorLocation());
            ResidentB->StartSocialInteraction(ResidentA->GetResidentName(), DialogueLine, ResidentA->GetActorLocation());
            LastSocialInteractionTimes.Add(PairKey, Now);

            Bond->Familiarity = FMath::Min(100.0f, Bond->Familiarity + 5.0f);
            Bond->Friendship = FMath::Min(100.0f, Bond->Friendship + 1.0f + Sociability);
            ++Bond->InteractionCount;
            bSocialDataDirty = true;
            Bond->LastDialogueLine = DialogueLine;
            const FText PreviousStage = Bond->RelationshipStage;
            if (Bond->Friendship >= 80.0f)
            {
                Bond->RelationshipStage = FText::FromString(TEXT("Amizade próxima"));
            }
            else if (Bond->Friendship >= 50.0f)
            {
                Bond->RelationshipStage = FText::FromString(TEXT("Amigos"));
            }
            else if (Bond->Friendship >= 20.0f)
            {
                Bond->RelationshipStage = FText::FromString(TEXT("Conhecidos"));
            }
            else
            {
                Bond->RelationshipStage = FText::FromString(TEXT("Primeiro contato"));
            }

            const FHorizonNPCProfile* MemoryProfileA = NPCs.FindByPredicate([&IdA](const FHorizonNPCProfile& Profile)
            {
                return Profile.NPCId == IdA;
            });
            const FHorizonNPCProfile* MemoryProfileB = NPCs.FindByPredicate([&IdB](const FHorizonNPCProfile& Profile)
            {
                return Profile.NPCId == IdB;
            });
            const FText NameA = MemoryProfileA ? MemoryProfileA->FullName : FText::FromString(IdA);
            const FText NameB = MemoryProfileB ? MemoryProfileB->FullName : FText::FromString(IdB);
            const FText MemorySummaryA = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "ConversationA", "Conversou com {0}: {1}"),
                NameB, DialogueLine);
            const FText MemorySummaryB = FText::Format(
                NSLOCTEXT("HorizonNPCMemory", "ConversationB", "Conversou com {0}: {1}"),
                NameA, DialogueLine);
            RecordNPCMemoryEvent(IdA, IdB, FText::FromString(TEXT("Conversa")), MemorySummaryA);
            RecordNPCMemoryEvent(IdB, IdA, FText::FromString(TEXT("Conversa")), MemorySummaryB);

            if (!PreviousStage.IsEmpty() && PreviousStage.ToString() != Bond->RelationshipStage.ToString())
            {
                const FText MilestoneA = FText::Format(
                    NSLOCTEXT("HorizonNPCMemory", "FriendshipMilestoneA", "A amizade com {0} evoluiu para: {1}"),
                    NameB, Bond->RelationshipStage);
                const FText MilestoneB = FText::Format(
                    NSLOCTEXT("HorizonNPCMemory", "FriendshipMilestoneB", "A amizade com {0} evoluiu para: {1}"),
                    NameA, Bond->RelationshipStage);
                RecordNPCMemoryEvent(IdA, IdB, FText::FromString(TEXT("Marco social")), MilestoneA);
                RecordNPCMemoryEvent(IdB, IdA, FText::FromString(TEXT("Marco social")), MilestoneB);
            }

            UE_LOG(LogTemp, Log, TEXT("HORIZON social interaction: %s <-> %s (friendship %.0f)"),
                *IdA, *IdB, Bond->Friendship);
            break;
        }
    }
}

void AHorizonPopulationManager::UpdateResidentSchedules()
{
    const float TimeOfDay = DayNightCycle
        ? DayNightCycle->CurrentTimeOfDay
        : FallbackTimeOfDay;
    const float Hour = FMath::Frac(TimeOfDay) * 24.0f;

    const bool bSchoolHours = Hour >= 7.5f && Hour < 14.0f;
    const bool bWorkHours = Hour >= 8.0f && Hour < 17.0f;

    for (AHorizonResidentNPC* Resident : SpawnedResidents)
    {
        if (!IsValid(Resident)) continue;

        const FHorizonNPCProfile* Profile = NPCs.FindByPredicate(
            [Resident](const FHorizonNPCProfile& Candidate)
            {
                return Candidate.NPCId == Resident->GetNPCId();
            });
        if (!Profile) continue;

        FVector Destination = GetHomeLocation(*Profile);
        FText Activity = FText::FromString(TEXT("Em casa"));
        EHorizonHomeInteraction HomeAction = EHorizonHomeInteraction::None;
        bool bShoppingTrip = false;

        // Adult residents make at most one autonomous grocery visit per simulated day.
        if (Profile->Age >= 18 && !bWorkHours && Hour >= 17.0f && Hour < 21.0f)
        {
            FHorizonSavedNPCShoppingState* ShoppingState = NPCShoppingStates.FindByPredicate(
                [Profile](const FHorizonSavedNPCShoppingState& State)
                {
                    return State.NPCId == Profile->NPCId;
                });
            if (!ShoppingState)
            {
                ShoppingState = &NPCShoppingStates.AddDefaulted_GetRef();
                ShoppingState->NPCId = Profile->NPCId;
                ShoppingState->LastShoppingDay = -1;
                bSocialDataDirty = true;
            }

            if (ShoppingState->PendingProductId.IsEmpty()
                && ShoppingState->LastShoppingDay < EconomyDayNumber)
            {
                const int32 FoodOnHand = GetNPCItemQuantity(Profile->NPCId, TEXT("food_bread"))
                    + GetNPCItemQuantity(Profile->NPCId, TEXT("food_apple"));
                if (FoodOnHand < 2)
                {
                    ShoppingState->PendingProductId = TEXT("food_bread");
                    bSocialDataDirty = true;
                }
                else
                {
                    ShoppingState->LastShoppingDay = EconomyDayNumber;
                    bSocialDataDirty = true;
                }
            }

            if (!ShoppingState->PendingProductId.IsEmpty())
            {
                bShoppingTrip = true;
                const FVector MarketLocation(-850.0f, -250.0f, 0.0f);
                Destination = MarketLocation;
                Activity = FText::FromString(TEXT("Indo ao Mercado Silva"));

                if (FVector::DistSquared2D(Resident->GetActorLocation(), MarketLocation) <= FMath::Square(180.0f))
                {
                    FText PurchaseMessage;
                    const bool bPurchased = PurchaseProduct(
                        Profile->NPCId, TEXT("biz_silva_market"),
                        ShoppingState->PendingProductId, 2, PurchaseMessage);
                    ShoppingState->LastShoppingDay = EconomyDayNumber;
                    ShoppingState->PendingProductId.Reset();
                    bSocialDataDirty = true;
                    bShoppingTrip = false;

                    if (bPurchased)
                    {
                        RecordNPCMemoryEvent(
                            Profile->NPCId, TEXT("biz_silva_market"),
                            FText::FromString(TEXT("Compra autônoma")),
                            FText::FromString(TEXT("Visitou o Mercado Silva e comprou alimentos para casa.")));
                        Destination = GetHomeLocation(*Profile);
                        Activity = FText::FromString(TEXT("Voltando para casa após as compras"));
                    }
                    else
                    {
                        Activity = FText::FromString(TEXT("Não conseguiu concluir as compras"));
                    }
                }
            }
        }

        const bool bStudent = Profile->Age >= 5 && Profile->Age <= 17 && !Profile->SchoolId.IsEmpty();
        const bool bGoingToSchool = bStudent && bSchoolHours;
        bool bGoingToWork = false;
        if (bGoingToSchool)
        {
            Destination = FVector(0.0f, 1050.0f, 0.0f);
            Activity = FText::FromString(TEXT("Indo para a escola / estudando"));
        }
        else if (Profile->Age >= 18 && bWorkHours)
        {
            FVector WorkLocation;
            if (GetWorkLocation(*Profile, WorkLocation))
            {
                Destination = WorkLocation;
                Activity = FText::FromString(TEXT("Indo para o trabalho / trabalhando"));
                bGoingToWork = true;
            }
        }

        const bool bNightTime = Hour >= SleepStartHour || Hour < WakeUpHour;
        if (bNightTime)
        {
            Destination = GetBedLocation(*Profile);
            const bool bAtBed = FVector::DistSquared2D(
                Resident->GetActorLocation(), Destination) <= FMath::Square(75.0f);
            Activity = bAtBed
                ? FText::FromString(TEXT("Dormindo"))
                : FText::FromString(TEXT("Indo para o quarto"));
            HomeAction = EHorizonHomeInteraction::Sleeping;
        }
        else if (!bGoingToSchool && !bGoingToWork && !bShoppingTrip)
        {
            const int32 FoodOnHand = GetNPCItemQuantity(Profile->NPCId, TEXT("food_bread"))
                + GetNPCItemQuantity(Profile->NPCId, TEXT("food_apple"));
            float Hunger = 100.0f;
            float Energy = 100.0f;
            GetNPCNeeds(Profile->NPCId, Hunger, Energy);

            if (Hour >= 6.0f && Hour < 6.5f)
            {
                HomeAction = EHorizonHomeInteraction::Bathroom;
                Activity = FText::FromString(TEXT("Usando o banheiro"));
            }
            else if (Hour >= 6.5f && Hour < 7.5f && FoodOnHand > 0)
            {
                HomeAction = EHorizonHomeInteraction::Eating;
                Activity = FText::FromString(TEXT("Tomando café da manhã"));
            }
            else if (Hour >= 17.0f && Hour < 18.0f && FoodOnHand > 0)
            {
                HomeAction = EHorizonHomeInteraction::Cooking;
                Activity = FText::FromString(TEXT("Preparando o jantar"));
            }
            else if (Hour >= 18.0f && Hour < 19.5f && FoodOnHand > 0 && Hunger < 90.0f)
            {
                HomeAction = EHorizonHomeInteraction::Eating;
                Activity = FText::FromString(TEXT("Jantando"));
            }
            else if (Hour >= 19.5f && Hour < 21.0f)
            {
                const float RestNeed = 100.0f - Energy;
                const float CuriosityScore = FMath::Clamp(Profile->Curiosity, 0.0f, 1.0f);
                const float HumorScore = FMath::Clamp(Profile->Humor, 0.0f, 1.0f);
                const float PatienceScore = FMath::Clamp(Profile->Patience, 0.0f, 1.0f);

                if (RestNeed >= 65.0f || (PatienceScore >= 0.72f && RestNeed >= 25.0f))
                {
                    HomeAction = EHorizonHomeInteraction::Sitting;
                    Activity = FText::FromString(TEXT("Descansando na sala"));
                }
                else if (CuriosityScore >= 0.58f)
                {
                    HomeAction = EHorizonHomeInteraction::Reading;
                    Activity = FText::FromString(TEXT("Lendo ou aprendendo algo"));
                }
                else if (HumorScore >= 0.58f)
                {
                    HomeAction = EHorizonHomeInteraction::Hobby;
                    Activity = FText::FromString(TEXT("Praticando um passatempo"));
                }
                else
                {
                    HomeAction = EHorizonHomeInteraction::Sitting;
                    Activity = FText::FromString(TEXT("Passando um tempo tranquilo"));
                }
            }
            else if (Hour >= 21.0f && Hour < 22.0f)
            {
                HomeAction = EHorizonHomeInteraction::Bathroom;
                Activity = FText::FromString(TEXT("Preparando-se para dormir"));
            }
        }

        FString ActivityKey = TEXT("home");
        if (HomeAction == EHorizonHomeInteraction::Sleeping)
        {
            ActivityKey = TEXT("sleep");
        }
        else if (Activity.ToString().Contains(TEXT("escola")))
        {
            ActivityKey = TEXT("school");
        }
        else if (Activity.ToString().Contains(TEXT("trabalho")))
        {
            ActivityKey = TEXT("work");
        }

        FHorizonSavedNPCMilestoneState* RoutineState = NPCMilestoneStates.FindByPredicate(
            [Profile](const FHorizonSavedNPCMilestoneState& State)
            {
                return State.NPCId == Profile->NPCId;
            });
        if (RoutineState)
        {
            if (!RoutineState->LastRoutineActivity.IsEmpty()
                && RoutineState->LastRoutineActivity != ActivityKey)
            {
                FText RoutineSummary;
                if (ActivityKey == TEXT("sleep"))
                {
                    RoutineSummary = FText::FromString(TEXT("Foi para casa e iniciou o período de descanso noturno."));
                }
                else if (ActivityKey == TEXT("school"))
                {
                    RoutineSummary = FText::Format(
                        NSLOCTEXT("HorizonNPCMemory", "StartedSchoolRoutine", "Começou a rotina escolar: {0}."),
                        Profile->SchoolName.IsEmpty() ? FText::FromString(TEXT("escola")) : Profile->SchoolName);
                }
                else if (ActivityKey == TEXT("work"))
                {
                    RoutineSummary = FText::Format(
                        NSLOCTEXT("HorizonNPCMemory", "StartedWorkRoutine", "Começou a rotina de trabalho: {0}."),
                        Profile->JobTitle.IsEmpty() ? FText::FromString(TEXT("trabalho")) : Profile->JobTitle);
                }
                else
                {
                    RoutineSummary = FText::FromString(TEXT("Retornou para casa após sua atividade diária."));
                }

                RecordNPCMemoryEvent(
                    Profile->NPCId,
                    FString(),
                    FText::FromString(TEXT("Rotina diária")),
                    RoutineSummary);
            }

            RoutineState->LastRoutineActivity = ActivityKey;
        }

        if (HomeAction != EHorizonHomeInteraction::None)
        {
            Resident->SetHomeInteraction(HomeAction, Destination, Activity);
        }
        else
        {
            Resident->SetRoutineDestination(Destination, Activity);
        }
    }
}

EHorizonLifeStage AHorizonPopulationManager::GetLifeStage(int32 Age)
{
    if (Age < 13) return EHorizonLifeStage::Child;
    if (Age < 18) return EHorizonLifeStage::Teen;
    if (Age < 60) return EHorizonLifeStage::Adult;
    return EHorizonLifeStage::Senior;
}

bool AHorizonPopulationManager::GetNPCProfile(const FString& NPCId, FHorizonNPCProfile& OutProfile) const
{
    const FHorizonNPCProfile* Found = NPCs.FindByPredicate(
        [&NPCId](const FHorizonNPCProfile& Profile) { return Profile.NPCId == NPCId; });
    if (!Found) return false;
    OutProfile = *Found;
    return true;
}

bool AHorizonPopulationManager::GetBusiness(const FString& BusinessId, FHorizonBusinessRecord& OutBusiness) const
{
    const FHorizonBusinessRecord* Found = Businesses.FindByPredicate(
        [&BusinessId](const FHorizonBusinessRecord& Business) { return Business.BusinessId == BusinessId; });
    if (!Found) return false;
    OutBusiness = *Found;
    return true;
}

bool AHorizonPopulationManager::IsEnrolledInSchool(const FString& NPCId) const
{
    const FHorizonNPCProfile* Found = NPCs.FindByPredicate(
        [&NPCId](const FHorizonNPCProfile& Profile) { return Profile.NPCId == NPCId; });
    return Found && Found->Age >= 5 && Found->Age <= 17 && !Found->SchoolId.IsEmpty();
}

bool AHorizonPopulationManager::GetNPCNeeds(const FString& NPCId, float& OutHunger, float& OutEnergy) const
{
    const FHorizonNPCNeedsState* State = NPCNeedsStates.FindByPredicate(
        [&NPCId](const FHorizonNPCNeedsState& Candidate) { return Candidate.NPCId == NPCId; });
    if (!State) return false;
    OutHunger = FMath::Clamp(State->Hunger, 0.0f, 100.0f);
    OutEnergy = FMath::Clamp(State->Energy, 0.0f, 100.0f);
    return true;
}

bool AHorizonPopulationManager::GetNPCWellbeing(
    const FString& NPCId,
    float& OutHygiene,
    float& OutFun,
    float& OutComfort,
    float& OutHealth,
    float& OutMood) const
{
    const FHorizonNPCNeedsState* State = NPCNeedsStates.FindByPredicate(
        [&NPCId](const FHorizonNPCNeedsState& Candidate) { return Candidate.NPCId == NPCId; });
    if (!State) return false;
    OutHygiene = FMath::Clamp(State->Hygiene, 0.0f, 100.0f);
    OutFun = FMath::Clamp(State->Fun, 0.0f, 100.0f);
    OutComfort = FMath::Clamp(State->Comfort, 0.0f, 100.0f);
    OutHealth = FMath::Clamp(State->Health, 0.0f, 100.0f);
    OutMood = FMath::Clamp(State->Mood, 0.0f, 100.0f);
    return true;
}

void AHorizonPopulationManager::UpdateNPCNeeds()
{
    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        FHorizonNPCNeedsState* Needs = NPCNeedsStates.FindByPredicate(
            [&Profile](const FHorizonNPCNeedsState& State) { return State.NPCId == Profile.NPCId; });
        if (!Needs) continue;

        Needs->Hunger = FMath::Clamp(Needs->Hunger - 2.5f, 0.0f, 100.0f);
        Needs->Hygiene = FMath::Clamp(Needs->Hygiene - 1.0f, 0.0f, 100.0f);
        Needs->Fun = FMath::Clamp(Needs->Fun - 0.8f, 0.0f, 100.0f);

        const float TimeOfDay = DayNightCycle
            ? DayNightCycle->CurrentTimeOfDay
            : FallbackTimeOfDay;
        const float Hour = FMath::Frac(TimeOfDay) * 24.0f;
        const bool bNightTime = Hour >= SleepStartHour || Hour < WakeUpHour;

        AHorizonResidentNPC* Resident = nullptr;
        for (AHorizonResidentNPC* Candidate : SpawnedResidents)
        {
            if (IsValid(Candidate) && Candidate->GetNPCId() == Profile.NPCId)
            {
                Resident = Candidate;
                break;
            }
        }

        const bool bAtHome = Resident
            && FVector::DistSquared2D(Resident->GetActorLocation(), GetHomeLocation(Profile)) <= FMath::Square(420.0f);
        const bool bAtBed = Resident
            && FVector::DistSquared2D(Resident->GetActorLocation(), GetBedLocation(Profile)) <= FMath::Square(75.0f);
        const bool bAtDining = Resident
            && FVector::DistSquared2D(Resident->GetActorLocation(),
                GetHomeInteractionLocation(Profile, EHorizonHomeInteraction::Eating)) <= FMath::Square(100.0f);

        const EHorizonHomeInteraction HomeAction = Resident
            ? Resident->GetHomeInteraction()
            : EHorizonHomeInteraction::None;
        const bool bUsingBathroom = HomeAction == EHorizonHomeInteraction::Bathroom;
        const bool bSitting = HomeAction == EHorizonHomeInteraction::Sitting
            || HomeAction == EHorizonHomeInteraction::Reading
            || HomeAction == EHorizonHomeInteraction::Hobby;
        const bool bCooking = HomeAction == EHorizonHomeInteraction::Cooking;
        const bool bEating = HomeAction == EHorizonHomeInteraction::Eating;

        if (bUsingBathroom)
        {
            Needs->Hygiene = FMath::Clamp(Needs->Hygiene + 28.0f, 0.0f, 100.0f);
        }

        if (bAtDining && Needs->Hunger <= 35.0f)
        {
            FString ProductToConsume;
            float RestoredHunger = 0.0f;
            if (GetNPCItemQuantity(Profile.NPCId, TEXT("food_bread")) > 0)
            {
                ProductToConsume = TEXT("food_bread");
                RestoredHunger = 35.0f;
            }
            else if (GetNPCItemQuantity(Profile.NPCId, TEXT("food_apple")) > 0)
            {
                ProductToConsume = TEXT("food_apple");
                RestoredHunger = 25.0f;
            }

            if (!ProductToConsume.IsEmpty())
            {
                FHorizonSavedNPCInventoryItem* Item = NPCInventories.FindByPredicate(
                    [&Profile, &ProductToConsume](const FHorizonSavedNPCInventoryItem& Candidate)
                    { return Candidate.NPCId == Profile.NPCId && Candidate.ProductId == ProductToConsume; });
                if (Item && Item->Quantity > 0)
                {
                    --Item->Quantity;
                    Needs->Hunger = FMath::Clamp(Needs->Hunger + RestoredHunger, 0.0f, 100.0f);
                    RecordNPCMemoryEvent(Profile.NPCId, FString(),
                        FText::FromString(TEXT("Alimentação")),
                        FText::FromString(TEXT("Comeu um alimento do próprio inventário.")));
                }
            }
        }

        Needs->bSleeping = bAtBed && bNightTime;
        if (Needs->bSleeping)
        {
            Needs->Energy = FMath::Clamp(Needs->Energy + 12.0f, 0.0f, 100.0f);
            Needs->Comfort = FMath::Clamp(Needs->Comfort + 3.0f, 0.0f, 100.0f);
        }
        else
        {
            Needs->Energy = FMath::Clamp(Needs->Energy - 1.5f, 0.0f, 100.0f);
        }

        if (bAtHome)
        {
            Needs->Comfort = FMath::Clamp(Needs->Comfort + 4.0f, 0.0f, 100.0f);
        }
        if (bSitting)
        {
            const float FunRecovery = HomeAction == EHorizonHomeInteraction::Hobby
                ? 11.0f
                : (HomeAction == EHorizonHomeInteraction::Reading ? 6.0f : 8.0f);
            Needs->Fun = FMath::Clamp(Needs->Fun + FunRecovery, 0.0f, 100.0f);
            Needs->Comfort = FMath::Clamp(Needs->Comfort + 5.0f, 0.0f, 100.0f);
        }
        if (bCooking || bEating)
        {
            Needs->Comfort = FMath::Clamp(Needs->Comfort + 1.0f, 0.0f, 100.0f);
        }

        if (Needs->Hunger < 15.0f || Needs->Hygiene < 15.0f)
        {
            Needs->Health = FMath::Clamp(Needs->Health - 1.0f, 0.0f, 100.0f);
        }
        else if (bAtHome && Needs->Hunger > 45.0f && Needs->Hygiene > 45.0f)
        {
            Needs->Health = FMath::Clamp(Needs->Health + 0.5f, 0.0f, 100.0f);
        }

        const float WellbeingAverage = (
            Needs->Hunger + Needs->Energy + Needs->Hygiene
            + Needs->Fun + Needs->Comfort + Needs->Health) / 6.0f;
        Needs->Mood = FMath::Clamp(WellbeingAverage, 0.0f, 100.0f);
        bSocialDataDirty = true;
    }
}

void AHorizonPopulationManager::InitializeEconomy()
{
    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        if (!NPCNeedsStates.ContainsByPredicate([&Profile](const FHorizonNPCNeedsState& State)
            { return State.NPCId == Profile.NPCId; }))
        {
            FHorizonNPCNeedsState& Needs = NPCNeedsStates.AddDefaulted_GetRef();
            Needs.NPCId = Profile.NPCId;
            Needs.Hunger = 100.0f;
            Needs.Energy = 100.0f;
            Needs.Hygiene = 100.0f;
            Needs.Fun = 75.0f;
            Needs.Comfort = 75.0f;
            Needs.Health = 100.0f;
            Needs.Mood = 75.0f;
            bSocialDataDirty = true;
        }
    }

    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        if (!NPCFinanceStates.ContainsByPredicate([&Profile](const FHorizonSavedNPCFinanceState& State)
            { return State.NPCId == Profile.NPCId; }))
        {
            FHorizonSavedNPCFinanceState& State = NPCFinanceStates.AddDefaulted_GetRef();
            State.NPCId = Profile.NPCId;
            State.Balance = 500.0f;
            bSocialDataDirty = true;
        }
    }

    for (const FHorizonBusinessRecord& Business : Businesses)
    {
        if (!BusinessFinanceStates.ContainsByPredicate([&Business](const FHorizonSavedBusinessFinanceState& State)
            { return State.BusinessId == Business.BusinessId; }))
        {
            FHorizonSavedBusinessFinanceState& State = BusinessFinanceStates.AddDefaulted_GetRef();
            State.BusinessId = Business.BusinessId;
            State.CashBalance = 2500.0f;
            bSocialDataDirty = true;
        }
    }
}

float AHorizonPopulationManager::GetDailySalary(const FHorizonNPCProfile& Profile) const
{
    if (Profile.Age < 18 || Profile.JobTitle.IsEmpty())
    {
        return 0.0f;
    }

    const FString Job = Profile.JobTitle.ToString().ToLower();
    if (Job.Contains(TEXT("médic")) || Job.Contains(TEXT("medic"))) return 180.0f;
    if (Job.Contains(TEXT("professor")) || Job.Contains(TEXT("professora"))) return 120.0f;
    if (Job.Contains(TEXT("mecânic")) || Job.Contains(TEXT("mecanic"))) return 115.0f;
    if (Job.Contains(TEXT("gerente")) || Job.Contains(TEXT("proprietário"))) return 140.0f;
    if (Job.Contains(TEXT("contador")) || Job.Contains(TEXT("contadora"))) return 130.0f;
    return 90.0f;
}

void AHorizonPopulationManager::UpdateEconomyClock()
{
    const float CurrentTime = FMath::Frac(
        DayNightCycle ? DayNightCycle->CurrentTimeOfDay : FallbackTimeOfDay);
    if (!bHasPreviousEconomyTime)
    {
        PreviousEconomyTimeOfDay = CurrentTime;
        bHasPreviousEconomyTime = true;
        return;
    }

    const bool bCrossedMidnight = PreviousEconomyTimeOfDay > 0.80f && CurrentTime < 0.20f;
    PreviousEconomyTimeOfDay = CurrentTime;
    if (bCrossedMidnight)
    {
        ++EconomyDayNumber;
        ProcessDailyEconomy();
        bSocialDataDirty = true;
        UE_LOG(LogTemp, Log, TEXT("HORIZON economy processed day %lld."), EconomyDayNumber);
    }
}

void AHorizonPopulationManager::ProcessDailyEconomy()
{
    TMap<FString, float> BusinessPayroll;
    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        if (!Profile.EmployerBusinessId.IsEmpty())
        {
            BusinessPayroll.FindOrAdd(Profile.EmployerBusinessId) += GetDailySalary(Profile);
        }
    }

    for (const FHorizonBusinessRecord& Business : Businesses)
    {
        FHorizonSavedBusinessFinanceState* BusinessState = BusinessFinanceStates.FindByPredicate(
            [&Business](const FHorizonSavedBusinessFinanceState& State)
            {
                return State.BusinessId == Business.BusinessId;
            });
        if (!BusinessState) continue;

        const FString Type = Business.BusinessType.ToString().ToLower();
        float DailyRevenue = 250.0f + Business.EmployeeNPCIds.Num() * 100.0f;
        float OperatingCost = 80.0f + Business.EmployeeNPCIds.Num() * 20.0f;
        if (Type.Contains(TEXT("mercado")))
        {
            DailyRevenue = 520.0f;
            OperatingCost = 120.0f;
        }
        else if (Type.Contains(TEXT("educação")) || Type.Contains(TEXT("educacao")))
        {
            DailyRevenue = 300.0f;
            OperatingCost = 100.0f;
        }
        else if (Type.Contains(TEXT("saúde")) || Type.Contains(TEXT("saude")))
        {
            DailyRevenue = 700.0f;
            OperatingCost = 200.0f;
        }
        else if (Type.Contains(TEXT("oficina")))
        {
            DailyRevenue = 430.0f;
            OperatingCost = 110.0f;
        }

        const float Payroll = BusinessPayroll.FindRef(Business.BusinessId);
        const float NetProfit = DailyRevenue - OperatingCost - Payroll;
        BusinessState->CashBalance += NetProfit;

        const FText BusinessReport = FText::Format(
            NSLOCTEXT("HorizonEconomy", "BusinessDailyReport", "Resultado diário: receita {0}, custos operacionais {1}, folha salarial {2} créditos."),
            FText::AsNumber(FMath::RoundToInt(DailyRevenue)),
            FText::AsNumber(FMath::RoundToInt(OperatingCost)),
            FText::AsNumber(FMath::RoundToInt(Payroll)));
        RecordEconomyTransaction(Business.BusinessId, FString(),
            FText::FromString(TEXT("Operação empresarial")), BusinessReport, NetProfit);

        const float OwnerDividend = FMath::Max(0.0f, NetProfit) * 0.20f;
        if (OwnerDividend > 0.0f)
        {
            FHorizonSavedNPCFinanceState* OwnerState = NPCFinanceStates.FindByPredicate(
                [&Business](const FHorizonSavedNPCFinanceState& State)
                {
                    return State.NPCId == Business.OwnerNPCId;
                });
            if (OwnerState)
            {
                OwnerState->Balance += OwnerDividend;
                BusinessState->CashBalance -= OwnerDividend;
                const FText DividendDescription = FText::Format(
                    NSLOCTEXT("HorizonEconomy", "OwnerDividend", "Distribuição de lucro da empresa: {0} créditos."),
                    FText::AsNumber(FMath::RoundToInt(OwnerDividend)));
                RecordEconomyTransaction(
                    Business.OwnerNPCId,
                    Business.BusinessId,
                    FText::FromString(TEXT("Lucro")),
                    DividendDescription,
                    OwnerDividend);
            }
        }
    }

    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        if (Profile.Age < 18) continue;

        FHorizonSavedNPCFinanceState* Finance = NPCFinanceStates.FindByPredicate(
            [&Profile](const FHorizonSavedNPCFinanceState& State)
            {
                return State.NPCId == Profile.NPCId;
            });
        if (!Finance) continue;

        float Income = 0.0f;
        const bool bHasEmployer = !Profile.EmployerBusinessId.IsEmpty()
            && Businesses.ContainsByPredicate([&Profile](const FHorizonBusinessRecord& Business)
                { return Business.BusinessId == Profile.EmployerBusinessId; });
        if (bHasEmployer || (Profile.EmployerBusinessId.IsEmpty() && !Profile.JobTitle.IsEmpty()))
        {
            Income = GetDailySalary(Profile);
        }

        constexpr float DailyLivingCost = 25.0f;
        Finance->Balance += Income - DailyLivingCost;

        if (Income > 0.0f)
        {
            const FText IncomeDescription = FText::Format(
                NSLOCTEXT("HorizonEconomy", "SalaryTransaction", "Receita diária de trabalho: {0} créditos."),
                FText::AsNumber(FMath::RoundToInt(Income)));
            RecordEconomyTransaction(Profile.NPCId, Profile.EmployerBusinessId,
                FText::FromString(TEXT("Renda")), IncomeDescription, Income);
        }

        const FText ExpenseDescription = FText::Format(
            NSLOCTEXT("HorizonEconomy", "LivingExpenseTransaction", "Despesas pessoais do dia: {0} créditos."),
            FText::AsNumber(FMath::RoundToInt(DailyLivingCost)));
        RecordEconomyTransaction(Profile.NPCId, FString(),
            FText::FromString(TEXT("Despesa")), ExpenseDescription, -DailyLivingCost);
    }
}

bool AHorizonPopulationManager::GetNPCBalance(const FString& NPCId, float& OutBalance) const
{
    const FHorizonSavedNPCFinanceState* State = NPCFinanceStates.FindByPredicate(
        [&NPCId](const FHorizonSavedNPCFinanceState& Candidate)
        {
            return Candidate.NPCId == NPCId;
        });
    if (!State) return false;
    OutBalance = State->Balance;
    return true;
}

bool AHorizonPopulationManager::GetBusinessBalance(const FString& BusinessId, float& OutBalance) const
{
    const FHorizonSavedBusinessFinanceState* State = BusinessFinanceStates.FindByPredicate(
        [&BusinessId](const FHorizonSavedBusinessFinanceState& Candidate)
        {
            return Candidate.BusinessId == BusinessId;
        });
    if (!State) return false;
    OutBalance = State->CashBalance;
    return true;
}

void AHorizonPopulationManager::RecordEconomyTransaction(
    const FString& AccountId,
    const FString& RelatedAccountId,
    const FText& Category,
    const FText& Description,
    float Amount)
{
    if (AccountId.IsEmpty() || Description.IsEmpty() || FMath::IsNearlyZero(Amount))
    {
        return;
    }

    const bool bKnownNPC = NPCs.ContainsByPredicate([&AccountId](const FHorizonNPCProfile& Profile)
        { return Profile.NPCId == AccountId; });
    const bool bKnownBusiness = Businesses.ContainsByPredicate([&AccountId](const FHorizonBusinessRecord& Business)
        { return Business.BusinessId == AccountId; });
    if (!bKnownNPC && !bKnownBusiness)
    {
        return;
    }

    FHorizonEconomyTransaction& Transaction = EconomyTransactions.AddDefaulted_GetRef();
    Transaction.AccountId = AccountId;
    Transaction.RelatedAccountId = RelatedAccountId;
    Transaction.Category = Category;
    Transaction.Description = Description;
    Transaction.Amount = Amount;
    Transaction.DayNumber = EconomyDayNumber;
    Transaction.Sequence = NextEconomyTransactionSequence++;

    constexpr int32 MaxEconomyTransactions = 100;
    if (EconomyTransactions.Num() > MaxEconomyTransactions)
    {
        EconomyTransactions.RemoveAt(0, EconomyTransactions.Num() - MaxEconomyTransactions, EAllowShrinking::No);
    }
    bSocialDataDirty = true;
}

TArray<FHorizonEconomyTransaction> AHorizonPopulationManager::GetEconomyTransactions(
    const FString& AccountId,
    int32 MaxTransactions) const
{
    TArray<FHorizonEconomyTransaction> Result;
    const int32 SafeMax = FMath::Clamp(MaxTransactions, 0, 50);
    if (AccountId.IsEmpty() || SafeMax == 0)
    {
        return Result;
    }

    for (int32 Index = EconomyTransactions.Num() - 1; Index >= 0 && Result.Num() < SafeMax; --Index)
    {
        if (EconomyTransactions[Index].AccountId == AccountId)
        {
            Result.Add(EconomyTransactions[Index]);
        }
    }
    return Result;
}

void AHorizonPopulationManager::InitializeCommerce()
{
    if (ShopCatalog.IsEmpty())
    {
        auto AddProduct = [this](const TCHAR* Id, const TCHAR* Name, const TCHAR* Category, float Price)
        {
            FHorizonShopProduct& Product = ShopCatalog.AddDefaulted_GetRef();
            Product.ProductId = Id;
            Product.DisplayName = FText::FromString(Name);
            Product.Category = FText::FromString(Category);
            Product.UnitPrice = Price;
        };
        AddProduct(TEXT("food_bread"), TEXT("Pão"), TEXT("Alimentos"), 8.0f);
        AddProduct(TEXT("food_milk"), TEXT("Leite"), TEXT("Alimentos"), 9.5f);
        AddProduct(TEXT("food_apple"), TEXT("Maçã"), TEXT("Alimentos"), 3.0f);
        AddProduct(TEXT("drink_water"), TEXT("Água"), TEXT("Bebidas"), 4.0f);
        AddProduct(TEXT("home_soap"), TEXT("Sabão"), TEXT("Casa"), 6.0f);
        AddProduct(TEXT("auto_tire"), TEXT("Pneu"), TEXT("Peças automotivas"), 180.0f);
        AddProduct(TEXT("auto_battery"), TEXT("Bateria"), TEXT("Peças automotivas"), 320.0f);
        AddProduct(TEXT("auto_engine_part"), TEXT("Peça de motor"), TEXT("Peças automotivas"), 95.0f);
    }

    for (const FHorizonBusinessRecord& Business : Businesses)
    {
        for (const FHorizonShopProduct& Product : ShopCatalog)
        {
            if (!IsProductSoldByBusiness(Business, Product.ProductId)) continue;
            const bool bHasStock = BusinessStocks.ContainsByPredicate(
                [&Business, &Product](const FHorizonSavedBusinessStock& Stock)
                {
                    return Stock.BusinessId == Business.BusinessId && Stock.ProductId == Product.ProductId;
                });
            if (!bHasStock)
            {
                FHorizonSavedBusinessStock& Stock = BusinessStocks.AddDefaulted_GetRef();
                Stock.BusinessId = Business.BusinessId;
                Stock.ProductId = Product.ProductId;
                Stock.Quantity = 20;
                bSocialDataDirty = true;
            }
        }
    }
}

bool AHorizonPopulationManager::IsProductSoldByBusiness(const FHorizonBusinessRecord& Business, const FString& ProductId) const
{
    const FString Type = Business.BusinessType.ToString().ToLower();
    if (Type.Contains(TEXT("mercado")))
        return ProductId.StartsWith(TEXT("food_")) || ProductId.StartsWith(TEXT("drink_")) || ProductId.StartsWith(TEXT("home_"));
    if (Type.Contains(TEXT("oficina")))
        return ProductId.StartsWith(TEXT("auto_"));
    return false;
}

TArray<FHorizonShopProduct> AHorizonPopulationManager::GetShopCatalog(const FString& BusinessId) const
{
    TArray<FHorizonShopProduct> Result;
    const FHorizonBusinessRecord* Business = Businesses.FindByPredicate(
        [&BusinessId](const FHorizonBusinessRecord& Candidate) { return Candidate.BusinessId == BusinessId; });
    if (!Business) return Result;
    for (const FHorizonShopProduct& Product : ShopCatalog)
        if (IsProductSoldByBusiness(*Business, Product.ProductId)) Result.Add(Product);
    return Result;
}

int32 AHorizonPopulationManager::GetNPCItemQuantity(const FString& NPCId, const FString& ProductId) const
{
    const FHorizonSavedNPCInventoryItem* Item = NPCInventories.FindByPredicate(
        [&NPCId, &ProductId](const FHorizonSavedNPCInventoryItem& Candidate)
        {
            return Candidate.NPCId == NPCId && Candidate.ProductId == ProductId;
        });
    return Item ? Item->Quantity : 0;
}

int32 AHorizonPopulationManager::GetBusinessStock(const FString& BusinessId, const FString& ProductId) const
{
    const FHorizonSavedBusinessStock* Stock = BusinessStocks.FindByPredicate(
        [&BusinessId, &ProductId](const FHorizonSavedBusinessStock& Candidate)
        {
            return Candidate.BusinessId == BusinessId && Candidate.ProductId == ProductId;
        });
    return Stock ? Stock->Quantity : 0;
}

bool AHorizonPopulationManager::PurchaseProduct(
    const FString& NPCId, const FString& BusinessId, const FString& ProductId, int32 Quantity, FText& OutMessage)
{
    if (Quantity < 1 || Quantity > 20)
    {
        OutMessage = FText::FromString(TEXT("Quantidade inválida. Escolha entre 1 e 20 unidades."));
        return false;
    }

    const FHorizonNPCProfile* Buyer = NPCs.FindByPredicate(
        [&NPCId](const FHorizonNPCProfile& Candidate) { return Candidate.NPCId == NPCId; });
    const FHorizonBusinessRecord* Business = Businesses.FindByPredicate(
        [&BusinessId](const FHorizonBusinessRecord& Candidate) { return Candidate.BusinessId == BusinessId; });
    const FHorizonShopProduct* Product = ShopCatalog.FindByPredicate(
        [&ProductId](const FHorizonShopProduct& Candidate) { return Candidate.ProductId == ProductId; });
    if (!Buyer || !Business || !Product || !IsProductSoldByBusiness(*Business, ProductId))
    {
        OutMessage = FText::FromString(TEXT("Morador, loja ou produto inválido."));
        return false;
    }

    FHorizonSavedBusinessStock* Stock = BusinessStocks.FindByPredicate(
        [&BusinessId, &ProductId](const FHorizonSavedBusinessStock& Candidate)
        { return Candidate.BusinessId == BusinessId && Candidate.ProductId == ProductId; });
    FHorizonSavedNPCFinanceState* Wallet = NPCFinanceStates.FindByPredicate(
        [&NPCId](const FHorizonSavedNPCFinanceState& Candidate) { return Candidate.NPCId == NPCId; });
    FHorizonSavedBusinessFinanceState* BusinessWallet = BusinessFinanceStates.FindByPredicate(
        [&BusinessId](const FHorizonSavedBusinessFinanceState& Candidate) { return Candidate.BusinessId == BusinessId; });
    if (!Stock || !Wallet || !BusinessWallet)
    {
        OutMessage = FText::FromString(TEXT("Dados de estoque ou conta indisponíveis."));
        return false;
    }
    if (Stock->Quantity < Quantity)
    {
        OutMessage = FText::FromString(TEXT("Estoque insuficiente."));
        return false;
    }

    const float TotalPrice = Product->UnitPrice * Quantity;
    if (Wallet->Balance + KINDA_SMALL_NUMBER < TotalPrice)
    {
        OutMessage = FText::FromString(TEXT("Saldo insuficiente."));
        return false;
    }

    FHorizonSavedNPCInventoryItem* InventoryItem = NPCInventories.FindByPredicate(
        [&NPCId, &ProductId](const FHorizonSavedNPCInventoryItem& Candidate)
        { return Candidate.NPCId == NPCId && Candidate.ProductId == ProductId; });

    Wallet->Balance -= TotalPrice;
    BusinessWallet->CashBalance += TotalPrice;
    Stock->Quantity -= Quantity;
    if (InventoryItem)
    {
        InventoryItem->Quantity += Quantity;
    }
    else
    {
        FHorizonSavedNPCInventoryItem& NewItem = NPCInventories.AddDefaulted_GetRef();
        NewItem.NPCId = NPCId;
        NewItem.ProductId = ProductId;
        NewItem.Quantity = Quantity;
    }

    const FText PurchaseDescription = FText::Format(
        NSLOCTEXT("HorizonCommerce", "PurchaseDescription", "Compra de {0} unidade(s) de {1} por {2} créditos."),
        FText::AsNumber(Quantity), Product->DisplayName, FText::AsNumber(FMath::RoundToInt(TotalPrice)));
    RecordEconomyTransaction(NPCId, BusinessId, FText::FromString(TEXT("Compra")), PurchaseDescription, -TotalPrice);
    RecordEconomyTransaction(BusinessId, NPCId, FText::FromString(TEXT("Venda")), PurchaseDescription, TotalPrice);
    OutMessage = PurchaseDescription;
    bSocialDataDirty = true;
    return true;
}

void AHorizonPopulationManager::CreateDemoPopulation()
{
    if (NPCs.Num() > 0) return;

    // Demo family: two married parents, two children, and one single adult neighbour.
    FHorizonNPCProfile Alex;
    Alex.NPCId = TEXT("npc_alex_silva");
    Alex.FullName = FText::FromString(TEXT("Alex Silva"));
    Alex.Age = 36;
    Alex.MaritalStatus = EHorizonMaritalStatus::Married;
    Alex.SpouseNPCId = TEXT("npc_marina_silva");
    Alex.ChildNPCIds = { TEXT("npc_lia_silva"), TEXT("npc_noah_silva") };
    Alex.HouseId = TEXT("house_silva");
    Alex.JobTitle = FText::FromString(TEXT("Proprietário e gerente"));
    Alex.OwnedBusinessIds = { TEXT("biz_silva_market") };
    Alex.DailyRoutine = FText::FromString(TEXT("Abre o mercado pela manhã; retorna para casa à noite."));
    NPCs.Add(Alex);

    FHorizonNPCProfile Marina;
    Marina.NPCId = TEXT("npc_marina_silva");
    Marina.FullName = FText::FromString(TEXT("Marina Silva"));
    Marina.Age = 34;
    Marina.MaritalStatus = EHorizonMaritalStatus::Married;
    Marina.SpouseNPCId = TEXT("npc_alex_silva");
    Marina.ChildNPCIds = { TEXT("npc_lia_silva"), TEXT("npc_noah_silva") };
    Marina.HouseId = TEXT("house_silva");
    Marina.JobTitle = FText::FromString(TEXT("Professora"));
    Marina.EmployerBusinessId = TEXT("biz_horizon_school");
    Marina.DailyRoutine = FText::FromString(TEXT("Trabalha na escola durante o dia; passa a noite com a família."));
    NPCs.Add(Marina);

    FHorizonNPCProfile Lia;
    Lia.NPCId = TEXT("npc_lia_silva");
    Lia.FullName = FText::FromString(TEXT("Lia Silva"));
    Lia.Age = 10;
    Lia.MaritalStatus = EHorizonMaritalStatus::Single;
    Lia.ParentNPCIds = { TEXT("npc_alex_silva"), TEXT("npc_marina_silva") };
    Lia.HouseId = TEXT("house_silva");
    Lia.SchoolId = TEXT("school_horizon");
    Lia.SchoolName = FText::FromString(TEXT("Escola Horizonte"));
    Lia.DailyRoutine = FText::FromString(TEXT("Vai à escola em dias letivos; brinca e estuda em casa depois das aulas."));
    NPCs.Add(Lia);

    FHorizonNPCProfile Noah;
    Noah.NPCId = TEXT("npc_noah_silva");
    Noah.FullName = FText::FromString(TEXT("Noah Silva"));
    Noah.Age = 15;
    Noah.MaritalStatus = EHorizonMaritalStatus::Single;
    Noah.ParentNPCIds = { TEXT("npc_alex_silva"), TEXT("npc_marina_silva") };
    Noah.HouseId = TEXT("house_silva");
    Noah.SchoolId = TEXT("school_horizon");
    Noah.SchoolName = FText::FromString(TEXT("Escola Horizonte"));
    Noah.DailyRoutine = FText::FromString(TEXT("Frequenta a escola; pratica esportes no fim da tarde."));
    NPCs.Add(Noah);

    FHorizonNPCProfile Beatriz;
    Beatriz.NPCId = TEXT("npc_beatriz_rocha");
    Beatriz.FullName = FText::FromString(TEXT("Beatriz Rocha"));
    Beatriz.Age = 28;
    Beatriz.MaritalStatus = EHorizonMaritalStatus::Single;
    Beatriz.HouseId = TEXT("house_beatriz");
    Beatriz.JobTitle = FText::FromString(TEXT("Médica"));
    Beatriz.EmployerBusinessId = TEXT("biz_horizon_clinic");
    Beatriz.DailyRoutine = FText::FromString(TEXT("Trabalha na clínica em turnos; tem tempo livre nos dias de folga."));
    NPCs.Add(Beatriz);

    FHorizonNPCProfile Davi;
    Davi.NPCId = TEXT("npc_davi_costa");
    Davi.FullName = FText::FromString(TEXT("Davi Costa"));
    Davi.Age = 42;
    Davi.MaritalStatus = EHorizonMaritalStatus::Married;
    Davi.SpouseNPCId = TEXT("npc_helena_costa");
    Davi.HouseId = TEXT("house_costa");
    Davi.JobTitle = FText::FromString(TEXT("Mecânico"));
    Davi.EmployerBusinessId = TEXT("biz_costa_garage");
    Davi.DailyRoutine = FText::FromString(TEXT("Trabalha na oficina durante o dia."));
    NPCs.Add(Davi);

    FHorizonNPCProfile Helena;
    Helena.NPCId = TEXT("npc_helena_costa");
    Helena.FullName = FText::FromString(TEXT("Helena Costa"));
    Helena.Age = 40;
    Helena.MaritalStatus = EHorizonMaritalStatus::Married;
    Helena.SpouseNPCId = TEXT("npc_davi_costa");
    Helena.HouseId = TEXT("house_costa");
    Helena.JobTitle = FText::FromString(TEXT("Contadora autônoma"));
    Helena.DailyRoutine = FText::FromString(TEXT("Atende clientes em horário comercial e administra as contas da família."));
    NPCs.Add(Helena);

    // Stable traits: the same NPC keeps the same personality between sessions.
    for (FHorizonNPCProfile& Profile : NPCs)
    {
        const uint32 Seed = GetTypeHash(Profile.NPCId);
        Profile.Sociability = 0.25f + float(Seed & 0xFF) / 255.0f * 0.70f;
        Profile.Curiosity = 0.20f + float((Seed >> 8) & 0xFF) / 255.0f * 0.75f;
        Profile.Patience = 0.20f + float((Seed >> 16) & 0xFF) / 255.0f * 0.75f;
        Profile.Humor = 0.10f + float((Seed >> 24) & 0xFF) / 255.0f * 0.80f;
    }

    FHorizonBusinessRecord Market;
    Market.BusinessId = TEXT("biz_silva_market");
    Market.BusinessName = FText::FromString(TEXT("Mercado Silva"));
    Market.BusinessType = FText::FromString(TEXT("Mercado de bairro"));
    Market.OwnerNPCId = Alex.NPCId;
    Market.EmployeeNPCIds = { Marina.NPCId };
    Market.BusinessAddress = TEXT("Distrito Central");
    Businesses.Add(Market);

    FHorizonBusinessRecord School;
    School.BusinessId = TEXT("biz_horizon_school");
    School.BusinessName = FText::FromString(TEXT("Escola Horizonte"));
    School.BusinessType = FText::FromString(TEXT("Educação"));
    School.OwnerNPCId = TEXT("city_horizon_council");
    School.EmployeeNPCIds = { Marina.NPCId };
    School.BusinessAddress = TEXT("Distrito Central");
    Businesses.Add(School);

    FHorizonBusinessRecord Clinic;
    Clinic.BusinessId = TEXT("biz_horizon_clinic");
    Clinic.BusinessName = FText::FromString(TEXT("Clínica Horizonte"));
    Clinic.BusinessType = FText::FromString(TEXT("Saúde"));
    Clinic.OwnerNPCId = TEXT("city_horizon_council");
    Clinic.EmployeeNPCIds = { Beatriz.NPCId };
    Clinic.BusinessAddress = TEXT("Distrito Central");
    Businesses.Add(Clinic);

    FHorizonBusinessRecord Garage;
    Garage.BusinessId = TEXT("biz_costa_garage");
    Garage.BusinessName = FText::FromString(TEXT("Oficina Costa"));
    Garage.BusinessType = FText::FromString(TEXT("Oficina mecânica"));
    Garage.OwnerNPCId = Davi.NPCId;
    Garage.EmployeeNPCIds = { Davi.NPCId };
    Garage.BusinessAddress = TEXT("Distrito Industrial");
    Businesses.Add(Garage);
}

void AHorizonPopulationManager::SpawnDemoResidences()
{
    UWorld* World = GetWorld();
    if (!World) return;

    struct FResidenceSeed
    {
        const TCHAR* HouseId;
        const TCHAR* OwnerId;
        const TCHAR* OwnerName;
        FVector Location;
    };

    const FResidenceSeed Seeds[] = {
        { TEXT("house_silva"), TEXT("npc_alex_silva"), TEXT("Alex Silva"), FVector(1250.0f, -300.0f, 0.0f) },
        { TEXT("house_beatriz"), TEXT("npc_beatriz_rocha"), TEXT("Beatriz Rocha"), FVector(1250.0f, 700.0f, 0.0f) },
        { TEXT("house_costa"), TEXT("npc_davi_costa"), TEXT("Davi Costa"), FVector(2300.0f, -300.0f, 0.0f) }
    };

    for (const FResidenceSeed& Seed : Seeds)
    {
        FActorSpawnParameters Params;
        Params.Owner = this;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AHorizonResidentialHouse* House = World->SpawnActor<AHorizonResidentialHouse>(
            AHorizonResidentialHouse::StaticClass(), Seed.Location, FRotator::ZeroRotator, Params);
        if (House)
        {
            House->HouseId = Seed.HouseId;
            House->OwnerNPCId = Seed.OwnerId;
            House->OwnerNPCName = FText::FromString(Seed.OwnerName);
        }
    }
}

void AHorizonPopulationManager::SpawnDemoResidents()
{
    UWorld* World = GetWorld();
    if (!World || NPCs.Num() == 0) return;

    struct FResidentSpawn
    {
        const TCHAR* NPCId;
        FVector Location;
    };

    const FResidentSpawn Seeds[] = {
        { TEXT("npc_alex_silva"), FVector(1250.0f, -520.0f, 0.0f) },
        { TEXT("npc_marina_silva"), FVector(1330.0f, -520.0f, 0.0f) },
        { TEXT("npc_lia_silva"), FVector(1250.0f, -650.0f, 0.0f) },
        { TEXT("npc_noah_silva"), FVector(1330.0f, -650.0f, 0.0f) },
        { TEXT("npc_beatriz_rocha"), FVector(1250.0f, 850.0f, 0.0f) },
        { TEXT("npc_davi_costa"), FVector(2300.0f, -520.0f, 0.0f) },
        { TEXT("npc_helena_costa"), FVector(2380.0f, -520.0f, 0.0f) }
    };

    for (const FResidentSpawn& Seed : Seeds)
    {
        const FHorizonNPCProfile* Profile = NPCs.FindByPredicate(
            [&Seed](const FHorizonNPCProfile& Candidate) { return Candidate.NPCId == Seed.NPCId; });
        if (!Profile) continue;

        FHorizonResidentVisualData VisualData;
        VisualData.NPCId = Profile->NPCId;
        VisualData.FullName = Profile->FullName;
        VisualData.Age = Profile->Age;
        VisualData.Occupation = Profile->Age < 18
            ? FText::FromString(TEXT("Estudante"))
            : Profile->JobTitle;

        FActorSpawnParameters Params;
        Params.Owner = this;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        AHorizonResidentNPC* Resident = World->SpawnActor<AHorizonResidentNPC>(
            AHorizonResidentNPC::StaticClass(), Seed.Location, FRotator::ZeroRotator, Params);
        if (Resident)
        {
            Resident->InitializeResident(VisualData);
            SpawnedResidents.Add(Resident);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("HORIZON visible residents spawned: %d"), SpawnedResidents.Num());
}

void AHorizonPopulationManager::ValidateRelationships() const
{
    for (const FHorizonNPCProfile& Profile : NPCs)
    {
        if (Profile.Age < 18 && !Profile.SchoolId.IsEmpty())
        {
            UE_LOG(LogTemp, Log, TEXT("HORIZON NPC %s (age %d) enrolled at %s"),
                *Profile.NPCId, Profile.Age, *Profile.SchoolName.ToString());
        }
        if (!Profile.SpouseNPCId.IsEmpty() && !NPCs.ContainsByPredicate(
            [&Profile](const FHorizonNPCProfile& Other) { return Other.NPCId == Profile.SpouseNPCId; }))
        {
            UE_LOG(LogTemp, Warning, TEXT("HORIZON NPC %s references a missing spouse %s"),
                *Profile.NPCId, *Profile.SpouseNPCId);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("HORIZON population ready: %d NPC profiles, %d businesses"),
        NPCs.Num(), Businesses.Num());
}
