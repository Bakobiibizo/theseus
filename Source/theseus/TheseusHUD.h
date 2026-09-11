#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TheseusHUD.generated.h"

UCLASS()
class THESEUS_API ATheseusHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
