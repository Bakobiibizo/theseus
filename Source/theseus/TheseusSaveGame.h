#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TheseusSaveGame.generated.h"

UCLASS()
class THESEUS_API UTheseusSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 BestScore = 0;
    UPROPERTY() bool bMuted = false;
};
