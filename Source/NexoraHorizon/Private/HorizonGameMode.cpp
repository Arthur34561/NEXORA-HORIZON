#include "HorizonGameMode.h"
#include "HorizonCharacter.h"

AHorizonGameMode::AHorizonGameMode()
{
    DefaultPawnClass = AHorizonCharacter::StaticClass();
}
