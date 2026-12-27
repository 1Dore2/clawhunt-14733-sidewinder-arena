#include "StarterGameMode.h"

#include "Engine/World.h"
#include "StarterHUD.h"

AStarterGameMode::AStarterGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    HUDClass = AStarterHUD::StaticClass();
    DefaultPawnClass = nullptr;
}

void AStarterGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // TODO(R-08): replace the raw delta with a fixed 1/60 s accumulator and feed a
    // deterministic simulation. Do not tick gameplay with an unbounded DeltaSeconds.
    ElapsedSeconds += DeltaSeconds;
}