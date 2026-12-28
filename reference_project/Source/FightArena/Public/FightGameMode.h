#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FightAppTypes.h"
#include "Core/FightCore.h"
#include "FightGameMode.generated.h"

UCLASS()
class FIGHTARENA_API AFightGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFightGameMode();

    virtual void Tick(float DeltaSeconds) override;

    FightApp::Screen GetScreen() const { return Screen; }
    const FightCore::Simulation& GetSimulation() const { return Simulation; }
    int32 GetSelectedP1() const { return SelectedP1; }
    int32 GetSelectedP2() const { return SelectedP2; }
    FightCore::Difficulty GetSelectedDifficulty() const { return SelectedDifficulty; }
    float GetShakeX() const { return ShakeX; }
    float GetShakeY() const { return ShakeY; }
    bool IsAutoRun() const { return bAutoRun; }

private:
    FightApp::Screen Screen = FightApp::Screen::Title;
    FightCore::Simulation Simulation;
    int32 SelectedP1 = 0;
    int32 SelectedP2 = 1;
    FightCore::Difficulty SelectedDifficulty = FightCore::Difficulty::Fighter;
    float Accumulator = 0.0f;
    float ShakeTime = 0.0f;
    float ShakeMagnitude = 0.0f;
    float ShakeX = 0.0f;
    float ShakeY = 0.0f;
    int32 PrevYSound[2] = { 0, 0 };

    // -fightauto: in-game scripted self-test (reads no keyboard; logs [AUTO] PASS/FAIL lines)
    bool bAutoRun = false;
    int32 AutoPhaseTicks = 0;
    int32 AutoPassed = 0;
    int32 AutoFailed = 0;

    class AFightPlayerController* GetFightController() const;
    void UpdateTitle(AFightPlayerController* Controller);
    void UpdateCharacterSelect(AFightPlayerController* Controller);
    void UpdateFight(float DeltaSeconds, AFightPlayerController* Controller);
    void StartFight();
    void UpdateShake(float DeltaSeconds);
    void RunAutoSequence();
    void AutoCheck(const TCHAR* Name, bool bOk, const FString& Detail);
};