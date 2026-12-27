#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StarterGameMode.generated.h"

/**
 * Starter game mode.
 *
 * TODO(R-01): round timer, best-of-three state machine.
 * TODO(R-02): meter and three distinct special moves.
 * TODO(R-03): guard, chip damage, guard meter break.
 * TODO(R-04): combo counter and cancel windows.
 * TODO(R-05): throw and knockdown / wake-up.
 * TODO(R-06): fighter state machine and arena clamp.
 * TODO(R-07): three AI difficulty levels.
 * TODO(R-08): fixed 60 Hz deterministic simulation step.
 * TODO(R-09): title / select / fight screens and HUD feedback.
 * TODO(R-10): robustness, draw handling, restart without leftover state.
 */
UCLASS()
class FIGHTARENASTARTER_API AStarterGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AStarterGameMode();

    virtual void Tick(float DeltaSeconds) override;

    /** Seconds since the game mode started ticking. Replace with the fixed-step accumulator (R-08). */
    float GetElapsedSeconds() const { return ElapsedSeconds; }

private:
    float ElapsedSeconds = 0.0f;
};