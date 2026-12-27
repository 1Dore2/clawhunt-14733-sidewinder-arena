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

    // Last core X per fighter, used to detect walking (the core moves X directly, not via VX).
    int32 LastFighterX[2] = { 0, 0 };
    bool bLastXValid[2] = { false, false };
};
