#include "FightGameMode.h"

#include "FightArena.h"
#include "FightHUD.h"
#include "FightPlayerController.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"

namespace
{
constexpr float FixedStep = 1.0f / static_cast<float>(FightCore::TicksPerSecond);
}

AFightGameMode::AFightGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PlayerControllerClass = AFightPlayerController::StaticClass();
    HUDClass = AFightHUD::StaticClass();
    DefaultPawnClass = nullptr;
}

AFightPlayerController* AFightGameMode::GetFightController() const
{
    if (!GetWorld())
    {
        return nullptr;
    }
    return Cast<AFightPlayerController>(GetWorld()->GetFirstPlayerController());
}

void AFightGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AFightPlayerController* Controller = GetFightController();
    if (!Controller)
    {
        return;
    }

    if (Screen == FightApp::Screen::Title)
    {
        UpdateTitle(Controller);
        return;
    }
    if (Screen == FightApp::Screen::CharacterSelect)
    {
        UpdateCharacterSelect(Controller);
        return;
    }
    UpdateFight(DeltaSeconds, Controller);
}

void AFightGameMode::UpdateTitle(AFightPlayerController* Controller)
{
    if (Controller->ConsumePress(FightApp::Button::Confirm))
    {
        Controller->ClearPresses();
        Screen = FightApp::Screen::CharacterSelect;
    }
}

void AFightGameMode::UpdateCharacterSelect(AFightPlayerController* Controller)
{
    if (Controller->ConsumePress(FightApp::Button::Back))
    {
        Controller->ClearPresses();
        Screen = FightApp::Screen::Title;
        return;
    }
    if (Controller->ConsumePress(FightApp::Button::MenuLeft))
    {
        SelectedP1 = (SelectedP1 + 2) % 3;
    }
    if (Controller->ConsumePress(FightApp::Button::MenuRight))
    {
        SelectedP1 = (SelectedP1 + 1) % 3;
    }
    if (Controller->ConsumePress(FightApp::Button::OppLeft))
    {
        SelectedP2 = (SelectedP2 + 2) % 3;
    }
    if (Controller->ConsumePress(FightApp::Button::OppRight))
    {
        SelectedP2 = (SelectedP2 + 1) % 3;
    }
    if (Controller->ConsumePress(FightApp::Button::Difficulty1))
    {
        SelectedDifficulty = FightCore::Difficulty::Rookie;
    }
    if (Controller->ConsumePress(FightApp::Button::Difficulty2))
    {
        SelectedDifficulty = FightCore::Difficulty::Fighter;
    }
    if (Controller->ConsumePress(FightApp::Button::Difficulty3))
    {
        SelectedDifficulty = FightCore::Difficulty::Master;
    }
    if (Controller->ConsumePress(FightApp::Button::Confirm))
    {
        Controller->ClearPresses();
        StartFight();
    }
}

void AFightGameMode::StartFight()
{
    const uint32 Seed = static_cast<uint32>(FPlatformTime::Cycles64() & 0xffffffffu);
    Simulation.StartMatch(
        static_cast<FightCore::CharacterId>(SelectedP1),
        static_cast<FightCore::CharacterId>(SelectedP2),
        SelectedDifficulty,
        Seed);
    Accumulator = 0.0f;
    ShakeTime = 0.0f;
    ShakeX = 0.0f;
    ShakeY = 0.0f;
    Screen = FightApp::Screen::Fight;
    UE_LOG(
        LogFightArena,
        Log,
        TEXT("Match start: P1=%d P2=%d Difficulty=%s Seed=%u"),
        SelectedP1,
        SelectedP2,
        UTF8_TO_TCHAR(FightCore::Simulation::DifficultyName(SelectedDifficulty)),
        Seed);
}

void AFightGameMode::UpdateFight(float DeltaSeconds, AFightPlayerController* Controller)
{
    if (Controller->ConsumePress(FightApp::Button::Back))
    {
        Controller->ClearPresses();
        Screen = FightApp::Screen::Title;
        return;
    }

    if (Simulation.GetPhase() == FightCore::MatchPhase::MatchOver)
    {
        if (Controller->ConsumePress(FightApp::Button::Confirm))
        {
            Controller->ClearPresses();
            Screen = FightApp::Screen::CharacterSelect;
            return;
        }
    }

    Accumulator += FMath::Min(DeltaSeconds, 0.1f);
    int32 Steps = 0;
    while (Accumulator >= FixedStep && Steps < 8)
    {
        FightCore::Input Input;
        Input.Left = Controller->IsHeldLeft();
        Input.Right = Controller->IsHeldRight();
        Input.Guard = Controller->IsHeldGuard();
        Input.Jump = Controller->ConsumePress(FightApp::Button::Jump);
        Input.Light = Controller->ConsumePress(FightApp::Button::Light);
        Input.Heavy = Controller->ConsumePress(FightApp::Button::Heavy);
        Input.Special = Controller->ConsumePress(FightApp::Button::Special);
        Input.Throw = Controller->ConsumePress(FightApp::Button::Throw);

        Simulation.Step(Input);
        Accumulator -= FixedStep;
        ++Steps;

        for (const FightCore::Event& Event : Simulation.GetEvents())
        {
            if (Event.Type == FightCore::EventType::Hit && Event.Value > 0)
            {
                ShakeTime = 0.12f;
                ShakeMagnitude = FMath::Clamp(3.0f + Event.Value * 0.08f, 4.0f, 13.0f);
            }
        }

        if (Simulation.GetPhase() == FightCore::MatchPhase::MatchOver)
        {
            break;
        }
    }
    UpdateShake(DeltaSeconds);
}

void AFightGameMode::UpdateShake(float DeltaSeconds)
{
    if (ShakeTime <= 0.0f)
    {
        ShakeX = 0.0f;
        ShakeY = 0.0f;
        return;
    }
    ShakeTime = FMath::Max(0.0f, ShakeTime - DeltaSeconds);
    const float Time = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    const float Fade = FMath::Clamp(ShakeTime / 0.12f, 0.0f, 1.0f);
    ShakeX = FMath::Sin(Time * 115.0f) * ShakeMagnitude * Fade;
    ShakeY = FMath::Cos(Time * 147.0f) * ShakeMagnitude * 0.55f * Fade;
}
