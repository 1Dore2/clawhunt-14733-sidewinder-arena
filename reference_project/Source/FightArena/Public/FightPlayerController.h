#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FightAppTypes.h"
#include "FightPlayerController.generated.h"

UCLASS()
class FIGHTARENA_API AFightPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AFightPlayerController();

    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

    bool IsHeldLeft() const { return bHeldLeft; }
    bool IsHeldRight() const { return bHeldRight; }
    bool IsHeldGuard() const { return bHeldGuard; }

    bool ConsumePress(FightApp::Button Button);
    void ClearPresses() { PressedMask = 0; }

private:
    bool bHeldLeft = false;
    bool bHeldRight = false;
    bool bHeldGuard = false;
    uint32 PressedMask = 0;

    void Queue(FightApp::Button Button);
    void OnLeftPressed();
    void OnLeftReleased();
    void OnRightPressed();
    void OnRightReleased();
    void OnGuardPressed();
    void OnGuardReleased();
    void OnJumpPressed();
    void OnLightPressed();
    void OnHeavyPressed();
    void OnSpecialPressed();
    void OnThrowPressed();
    void OnConfirmPressed();
    void OnBackPressed();
    void OnOppLeftPressed();
    void OnOppRightPressed();
    void OnDifficulty1Pressed();
    void OnDifficulty2Pressed();
    void OnDifficulty3Pressed();
};
