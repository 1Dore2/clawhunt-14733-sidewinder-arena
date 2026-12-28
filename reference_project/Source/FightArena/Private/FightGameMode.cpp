#include "FightGameMode.h"

#include "FightArena.h"
#include "FightHUD.h"
#include "FightPlayerController.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "FightSounds.h"

#include "Windows/AllowWindowsPlatformTypes.h"
#include <windows.h>
#include <mmsystem.h>
#include "Windows/HideWindowsPlatformTypes.h"

namespace
{
constexpr float FixedStep = 1.0f / static_cast<float>(FightCore::TicksPerSecond);

// CC0 sound effects (Kenney Impact Sounds) embedded as WAV bytes, played through winmm PlaySound.
void PlayFightSound(int32 Id)
{
    if (Id < 0 || Id >= 7)
    {
        return;
    }
    const FightSounds::FSoundData& S = FightSounds::kTable[Id];
    PlaySoundA(reinterpret_cast<LPCSTR>(S.Wav), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}
}

AFightGameMode::AFightGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PlayerControllerClass = AFightPlayerController::StaticClass();
    HUDClass = AFightHUD::StaticClass();
    DefaultPawnClass = nullptr;
    bAutoRun = FParse::Param(FCommandLine::Get(), TEXT("fightauto"));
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

    if (bAutoRun)
    {
        // -fightauto: drive the screens without a keyboard and log every transition.
        ++AutoPhaseTicks;
        if (Screen == FightApp::Screen::Title)
        {
            if (AutoPhaseTicks == 30)
            {
                UE_LOG(LogFightArena, Log, TEXT("[AUTO] SCREEN title"));
            }
            if (AutoPhaseTicks > 75)
            {
                Screen = FightApp::Screen::CharacterSelect;
                AutoPhaseTicks = 0;
                UE_LOG(LogFightArena, Log, TEXT("[AUTO] SCREEN select"));
            }
        }
        else if (Screen == FightApp::Screen::CharacterSelect)
        {
            if (AutoPhaseTicks > 75)
            {
                StartFight();
                AutoPhaseTicks = 0;
            }
        }
        return;
    }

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
    uint32 Seed = static_cast<uint32>(FPlatformTime::Cycles64() & 0xffffffffu);
    if (bAutoRun)
    {
        SelectedP1 = 0; // Kaia (projectile special, used by the special self-test)
        SelectedP2 = 1; // Riven
        SelectedDifficulty = FightCore::Difficulty::Fighter;
        Seed = 12345u;
    }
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
    if (bAutoRun)
    {
        RunAutoSequence();
    }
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
                if (Event.Move == FightCore::MoveId::Throw)
                {
                    PlayFightSound(5);
                }
                else if (Event.Value >= 60)
                {
                    PlayFightSound(1);
                }
                else
                {
                    PlayFightSound(0);
                }
            }
            else if (Event.Type == FightCore::EventType::Block)
            {
                PlayFightSound(2);
            }
            else if (Event.Type == FightCore::EventType::GuardBreak)
            {
                PlayFightSound(1);
            }
            else if (Event.Type == FightCore::EventType::KO)
            {
                PlayFightSound(3);
            }
            else if (Event.Type == FightCore::EventType::ProjectileSpawn)
            {
                PlayFightSound(4);
            }
        }

        if (Simulation.GetPhase() == FightCore::MatchPhase::MatchOver)
        {
            break;
        }
    }
    if (Simulation.GetHitstopTicks() == 0)
    {
        UpdateShake(DeltaSeconds);
    }

    for (int32 I = 0; I < 2; ++I)
    {
        const int32 YNow = Simulation.GetFighter(I).Y;
        if (PrevYSound[I] > 0 && YNow == 0)
        {
            PlayFightSound(6);
        }
        PrevYSound[I] = YNow;
    }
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

void AFightGameMode::AutoCheck(const TCHAR* Name, bool bOk, const FString& Detail)
{
    if (bOk)
    {
        ++AutoPassed;
    }
    else
    {
        ++AutoFailed;
    }
    UE_LOG(LogFightArena, Log, TEXT("[AUTO] %s %s | %s"), bOk ? TEXT("PASS") : TEXT("FAIL"), Name, *Detail);
}

void AFightGameMode::RunAutoSequence()
{
    using namespace FightCore;
    const Input Empty;

    auto MakeLight = []() { Input I; I.Light = true; return I; };
    auto MakeHeavy = []() { Input I; I.Heavy = true; return I; };
    auto MakeThrow = []() { Input I; I.Throw = true; return I; };
    auto MakeSpecial = []() { Input I; I.Special = true; return I; };
    auto MakeJump = []() { Input I; I.Jump = true; return I; };
    auto MakeGuard = []() { Input I; I.Guard = true; return I; };

    // ---- 1. Round intro -> fighting ----
    int32 Safety = 0;
    while (Simulation.GetPhase() == MatchPhase::RoundIntro && Safety++ < 600)
    {
        Simulation.Step(Empty);
    }
    AutoCheck(TEXT("R01_intro_to_fighting"), Simulation.GetPhase() == MatchPhase::Fighting,
        FString::Printf(TEXT("phase_reached_after_%d_ticks"), Safety));

    // Opponent is frozen for the rule probes; every probe re-positions both fighters.
    auto Frozen = [&](int32 X0, int32 X1)
    {
        Simulation.DebugSetAiFrozen(true);
        Simulation.DebugSetAiInputOverride(false, Empty);
        Simulation.DebugForceNeutral(0);
        Simulation.DebugForceNeutral(1);
        Simulation.DebugClearProjectiles();
        Simulation.DebugSetPosition(0, X0);
        Simulation.DebugSetPosition(1, X1);
        Simulation.DebugSetHealth(0, 1000);
        Simulation.DebugSetHealth(1, 1000);
        Simulation.DebugSetGuard(0, 100);
        Simulation.DebugSetGuard(1, 100);
        Simulation.DebugSetMeter(0, 0);
    };

    // ---- 2. R-04: Light cancels into Heavy, 2 HIT COMBO ----
    Frozen(500, 590);
    bool bLightHit = false;
    for (int32 F = 0; F < 30 && !bLightHit; ++F)
    {
        Simulation.Step(F == 0 ? MakeLight() : Empty);
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Light)
            {
                bLightHit = true;
            }
        }
    }
    bool bHeavyHit = false;
    int32 HeavyDamage = 0;
    int32 ComboAtHeavy = 0;
    if (bLightHit)
    {
        Simulation.Step(MakeHeavy());
        for (int32 F = 0; F < 40 && !bHeavyHit; ++F)
        {
            if (F > 0)
            {
                Simulation.Step(Empty);
            }
            for (const Event& E : Simulation.GetEvents())
            {
                if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Heavy)
                {
                    bHeavyHit = true;
                    HeavyDamage = E.Value;
                    ComboAtHeavy = Simulation.GetComboCount(0);
                }
            }
        }
    }
    AutoCheck(TEXT("R04_light_heavy_combo"),
        bLightHit && bHeavyHit && HeavyDamage == 76 && ComboAtHeavy == 2,
        FString::Printf(TEXT("lightHit=%d heavyHit=%d heavyDamage=%d comboCount=%d"), bLightHit, bHeavyHit, HeavyDamage, ComboAtHeavy));

    // ---- 3. R-03: Guard chips + GuardMeter drops ----
    Frozen(500, 610);
    Simulation.DebugSetAiInputOverride(true, MakeHeavy());
    const int32 GuardBefore = Simulation.GetFighter(0).GuardMeter;
    bool bBlock = false;
    int32 ChipValue = 0;
    for (int32 F = 0; F < 40 && !bBlock; ++F)
    {
        Simulation.Step(MakeGuard());
        if (F == 0)
        {
            Simulation.DebugSetAiInputOverride(true, Empty);
        }
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::Block && E.Victim == 0)
            {
                bBlock = true;
                ChipValue = E.Value;
            }
        }
    }
    const int32 GuardAfter = Simulation.GetFighter(0).GuardMeter;
    AutoCheck(TEXT("R03_guard_chip_guardmeter"), bBlock && ChipValue > 0 && GuardAfter < GuardBefore,
        FString::Printf(TEXT("block=%d chip=%d guardBefore=%d guardAfter=%d"), bBlock, ChipValue, GuardBefore, GuardAfter));

    // ---- 4. R-05: Throw beats guard and knocks down ----
    Frozen(500, 580);
    Simulation.DebugSetAiInputOverride(true, MakeGuard());
    bool bThrowHit = false;
    bool bKnockdown = false;
    int32 ThrowValue = 0;
    for (int32 F = 0; F < 40 && !bThrowHit; ++F)
    {
        Simulation.Step(F == 0 ? MakeThrow() : Empty);
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Throw)
            {
                bThrowHit = true;
                ThrowValue = E.Value;
                bKnockdown = Simulation.GetFighter(1).State == ActorState::Knockdown;
            }
        }
    }
    AutoCheck(TEXT("R05_throw_vs_guard_knockdown"), bThrowHit && bKnockdown,
        FString::Printf(TEXT("throwHit=%d value=%d knockdown=%d"), bThrowHit, ThrowValue, bKnockdown));
    Simulation.DebugSetAiInputOverride(false, Empty);

    // ---- 5. R-06: Aerial only from the air ----
    Frozen(500, 600);
    Simulation.Step(MakeJump());
    Simulation.Step(Empty);
    Simulation.Step(Empty);
    const bool bAirborne = Simulation.GetFighter(0).Y > 0;
    bool bAerialHit = false;
    int32 AerialValue = 0;
    MoveId AerialMove = MoveId::None;
    for (int32 F = 0; F < 40 && !bAerialHit; ++F)
    {
        Simulation.Step(F == 0 ? MakeLight() : Empty);
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::Hit && E.Attacker == 0)
            {
                bAerialHit = true;
                AerialValue = E.Value;
                AerialMove = E.Move;
            }
        }
    }
    AutoCheck(TEXT("R06_jump_aerial_hit"), bAirborne && bAerialHit && AerialMove == MoveId::Aerial && AerialValue > 0,
        FString::Printf(TEXT("airborne=%d hit=%d move=%d value=%d"), bAirborne, bAerialHit, static_cast<int32>(AerialMove), AerialValue));

    // ---- 6. R-02: Special spends 50 meter and spawns the projectile that hits for 120 ----
    Frozen(380, 760);
    Simulation.DebugSetMeter(0, 50);
    Simulation.Step(MakeSpecial());
    const int32 MeterAfterSpecial = Simulation.GetFighter(0).Meter;
    bool bProjectileSpawned = false;
    bool bSpecialHit = false;
    int32 SpecialDamage = 0;
    for (int32 F = 0; F < 120 && !bSpecialHit; ++F)
    {
        if (F > 0)
        {
            Simulation.Step(Empty);
        }
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::ProjectileSpawn && E.Attacker == 0)
            {
                bProjectileSpawned = true;
            }
            if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Special)
            {
                bSpecialHit = true;
                SpecialDamage = E.Value;
            }
        }
    }
    AutoCheck(TEXT("R02_special_meter_projectile_120"), MeterAfterSpecial == 0 && bProjectileSpawned && bSpecialHit && SpecialDamage == 120,
        FString::Printf(TEXT("meterAfter=%d spawn=%d hit=%d damage=%d"), MeterAfterSpecial, bProjectileSpawned, bSpecialHit, SpecialDamage));

    // ---- 6b. R-02: meter below 50 cannot start the special ----
    Frozen(380, 760);
    Simulation.DebugSetMeter(0, 49);
    Simulation.Step(MakeSpecial());
    const bool bSpecialStartedAt49 = Simulation.GetFighter(0).State == ActorState::Attacking;
    for (int32 F = 0; F < 20; ++F)
    {
        Simulation.Step(Empty);
    }
    AutoCheck(TEXT("R02_special_meter_gate_49"),
        !bSpecialStartedAt49 && !Simulation.GetProjectile(0).Active && Simulation.GetFighter(0).Meter == 49,
        FString::Printf(TEXT("startedAt49=%d proj=%d meter=%d"), bSpecialStartedAt49, Simulation.GetProjectile(0).Active, Simulation.GetFighter(0).Meter));

    // ---- 6c. R-03: guard meter depletion -> GuardBreak + Hitstun ----
    Frozen(500, 610);
    Simulation.DebugSetGuard(0, 5);
    Simulation.DebugSetAiInputOverride(true, MakeHeavy());
    bool bGuardBreak = false;
    for (int32 F = 0; F < 40 && !bGuardBreak; ++F)
    {
        Simulation.Step(MakeGuard());
        if (F == 0)
        {
            Simulation.DebugSetAiInputOverride(true, Empty);
        }
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::GuardBreak && E.Victim == 0)
            {
                bGuardBreak = true;
            }
        }
    }
    AutoCheck(TEXT("R03_guardbreak_hitstun"), bGuardBreak && Simulation.GetFighter(0).State == ActorState::Hitstun,
        FString::Printf(TEXT("guardBreak=%d state=%d"), bGuardBreak, static_cast<int32>(Simulation.GetFighter(0).State)));
    Simulation.DebugSetAiInputOverride(false, Empty);

    // ---- 6d. R-05: throw out of range whiffs ----
    Frozen(400, 800);
    bool bThrowWhiffHit = false;
    for (int32 F = 0; F < 30; ++F)
    {
        Simulation.Step(F == 0 ? MakeThrow() : Empty);
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::Hit && E.Move == MoveId::Throw)
            {
                bThrowWhiffHit = true;
            }
        }
    }
    AutoCheck(TEXT("R05_throw_whiff_out_of_range"), !bThrowWhiffHit, FString::Printf(TEXT("throwHitAtRange480=%d"), bThrowWhiffHit));

    // ---- 6e. R-06: arena clamp at the right edge ----
    Frozen(1100, 900);
    for (int32 F = 0; F < 40; ++F)
    {
        Input Right;
        Right.Right = true;
        Simulation.Step(Right);
    }
    const int32 ClampedX = Simulation.GetFighter(0).X;
    AutoCheck(TEXT("R06_arena_clamp_right_edge"), ClampedX <= ArenaMaxX && ClampedX >= 1130,
        FString::Printf(TEXT("xAfterWalkingRight=%d max=%d"), ClampedX, ArenaMaxX));
    // ---- 7. R-01: KO ends the round, next round starts, second KO ends the match ----
    Frozen(500, 590);
    Simulation.DebugSetHealth(1, 5);
    bool bKO1 = false;
    for (int32 F = 0; F < 80 && !bKO1; ++F)
    {
        Simulation.Step(F == 0 ? MakeHeavy() : Empty);
        for (const Event& E : Simulation.GetEvents())
        {
            if (E.Type == EventType::KO)
            {
                bKO1 = true;
            }
        }
    }
    AutoCheck(TEXT("R01_first_ko_round_over"), bKO1 && Simulation.GetRoundWins(0) == 1 &&
        (Simulation.GetPhase() == MatchPhase::RoundOver || Simulation.GetPhase() == MatchPhase::MatchOver),
        FString::Printf(TEXT("ko=%d roundWins0=%d phase=%d"), bKO1, Simulation.GetRoundWins(0), static_cast<int32>(Simulation.GetPhase())));

    Safety = 0;
    while (Simulation.GetPhase() != MatchPhase::Fighting && Simulation.GetPhase() != MatchPhase::MatchOver && Safety++ < 1200)
    {
        Simulation.Step(Empty);
    }
    AutoCheck(TEXT("R01_next_round_starts"), Simulation.GetPhase() == MatchPhase::Fighting && Simulation.GetRoundNumber() == 2,
        FString::Printf(TEXT("phase=%d round=%d ticks=%d"), static_cast<int32>(Simulation.GetPhase()), Simulation.GetRoundNumber(), Safety));

    if (Simulation.GetPhase() == MatchPhase::Fighting)
    {
        Simulation.DebugSetAiFrozen(true);
        Simulation.DebugSetAiInputOverride(false, Empty);
        Simulation.DebugForceNeutral(0);
        Simulation.DebugForceNeutral(1);
        Simulation.DebugSetPosition(0, 500);
        Simulation.DebugSetPosition(1, 590);
        Simulation.DebugSetHealth(1, 5);
        bool bKO2 = false;
        for (int32 F = 0; F < 80 && !bKO2; ++F)
        {
            Simulation.Step(F == 0 ? MakeHeavy() : Empty);
            for (const Event& E : Simulation.GetEvents())
            {
                if (E.Type == EventType::KO)
                {
                    bKO2 = true;
                }
            }
        }
        int32 WaitOver = 0;
        while (Simulation.GetPhase() != MatchPhase::MatchOver && WaitOver++ < 300)
        {
            Simulation.Step(Empty);
        }
        AutoCheck(TEXT("R01_second_ko_match_over"), bKO2 && Simulation.GetPhase() == MatchPhase::MatchOver && Simulation.GetMatchWinner() == 0,
            FString::Printf(TEXT("ko=%d phase=%d matchWinner=%d waitTicks=%d"), bKO2, static_cast<int32>(Simulation.GetPhase()), Simulation.GetMatchWinner(), WaitOver));
    }

    // ---- 8. R-01: timeout (1 tick left) awards the round to the higher health ----
    Simulation.StartMatch(CharacterId::Kaia, CharacterId::Riven, FightCore::Difficulty::Fighter, 54321u);
    int32 IntroWait = 0;
    while (Simulation.GetPhase() == MatchPhase::RoundIntro && IntroWait++ < 600)
    {
        Simulation.Step(Empty);
    }
    Simulation.DebugSetAiFrozen(true);
    Simulation.DebugSetHealth(0, 800);
    Simulation.DebugSetHealth(1, 200);
    Simulation.DebugSetTimeLeft(1);
    Simulation.Step(Empty);
    AutoCheck(TEXT("R01_timeout_health_lead"),
        Simulation.GetPhase() == MatchPhase::RoundOver && Simulation.GetRoundWinner() == 0 && Simulation.GetRoundWins(0) == 1,
        FString::Printf(TEXT("phase=%d winner=%d wins0=%d"), static_cast<int32>(Simulation.GetPhase()), Simulation.GetRoundWinner(), Simulation.GetRoundWins(0)));
    UE_LOG(LogFightArena, Log, TEXT("[AUTO] SCREEN matchover"));
    UE_LOG(LogFightArena, Log, TEXT("[AUTO] SUMMARY passed=%d failed=%d"), AutoPassed, AutoFailed);
}