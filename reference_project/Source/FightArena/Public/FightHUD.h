#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "FightHUD.generated.h"

UCLASS()
class FIGHTARENA_API AFightHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
