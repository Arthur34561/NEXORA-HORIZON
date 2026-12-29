#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HorizonGameMode.generated.h"

class APlayerController;
class APlayerStart;

UCLASS()
class NEXORAHORIZON_API AHorizonGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AHorizonGameMode();

protected:
    virtual void BeginPlay() override;
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<APlayerStart> RuntimePlayerStart;
};
