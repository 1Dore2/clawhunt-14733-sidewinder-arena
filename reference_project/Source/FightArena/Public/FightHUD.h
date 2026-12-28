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

    // HP bar "damage lag" (ghost health that drains after a delay) and landing dust.
    int32 GhostHealth[2] = { 0, 0 };
    int32 GhostTimer[2] = { 0, 0 };
    int32 PrevHealthHUD[2] = { 0, 0 };
    int32 PrevYHUD[2] = { 0, 0 };
    int32 DustTimer[2] = { 0, 0 };
    float DustX[2] = { 0.0f, 0.0f };

    // Screen-shake / hit flash smoothing for HUD effects.
    float LastDamageFlash = 0.0f;

    // 2.5D camera: smooth zoom + pan that follows the fighters.
    float CamZoomCur = 1.0f;
    float CamCenterCur = 640.0f;
};
