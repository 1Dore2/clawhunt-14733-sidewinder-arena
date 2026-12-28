#include "Core/FightCore.h"

#include <cstdio>
#include <cstring>
#include <string>

using namespace FightCore;

namespace
{
int Passed = 0;
int Failed = 0;

void Check(bool Condition, const char* TestId, const char* Message)
{
    if (Condition)
    {
        ++Passed;
        std::printf("[PASS] %s %s\n", TestId, Message);
    }
    else
    {
        ++Failed;
        std::printf("[FAIL] %s %s\n", TestId, Message);
    }
}

Input Empty()
{
    return Input{};
}

Input PressLight()
{
    Input I;
    I.Light = true;
    return I;
}

Input PressHeavy()
{
    Input I;
    I.Heavy = true;
    return I;
}

Input PressThrow()
{
    Input I;
    I.Throw = true;
    return I;
}

Input PressSpecial()
{
    Input I;
    I.Special = true;
    return I;
}

Input HoldGuard()
{
    Input I;
    I.Guard = true;
    return I;
}

void AdvanceToFighting(Simulation& Sim, bool bFreezeAi = true)
{
    Sim.DebugSetAiFrozen(bFreezeAi);
    const Input None = Empty();
    int GuardFrames = 0;
    while (Sim.GetPhase() == MatchPhase::RoundIntro && GuardFrames < 300)
    {
        Sim.Step(None);
        ++GuardFrames;
    }
}

bool HasEvent(const Simulation& Sim, EventType Type, int Attacker = -1, int Victim = -1)
{
    for (const Event& E : Sim.GetEvents())
    {
        if (E.Type == Type &&
            (Attacker < 0 || E.Attacker == Attacker) &&
            (Victim < 0 || E.Victim == Victim))
        {
            return true;
        }
    }
    return false;
}

const Event* FindEvent(const Simulation& Sim, EventType Type)
{
    for (const Event& E : Sim.GetEvents())
    {
        if (E.Type == Type)
        {
            return &E;
        }
    }
    return nullptr;
}

int StepUntilHit(
    Simulation& Sim,
    int AttackerIndex,
    int MaxFrames,
    Input FirstInput = Input{},
    Input EveryFrame = Input{},
    MoveId* OutMove = nullptr,
    int* OutDamage = nullptr)
{
    for (int Frame = 1; Frame <= MaxFrames; ++Frame)
    {
        const Input& In = Frame == 1 ? FirstInput : EveryFrame;
        Sim.Step(In);
        for (const Event& E : Sim.GetEvents())
        {
            if ((E.Type == EventType::Hit || E.Type == EventType::Block) &&
                E.Attacker == AttackerIndex)
            {
                if (OutMove)
                {
                    *OutMove = E.Move;
                }
                if (OutDamage)
                {
                    *OutDamage = E.Value;
                }
                return Frame;
            }
        }
    }
    return -1;
}

void AdvanceRoundFlow(Simulation& Sim, int Frames)
{
    for (int I = 0; I < Frames; ++I)
    {
        Sim.Step(Empty());
    }
}
}

int main()
{
    // TC-01: character/move table completeness.
    {
        bool bAllCharactersValid = true;
        for (int C = 0; C < 3; ++C)
        {
            const CharacterDef& Def = Simulation::GetCharacter(static_cast<CharacterId>(C));
            if (Def.MaxHealth <= 0 || Def.WalkSpeed <= 0 || Def.JumpSpeed <= 0 || Def.BodyHeight <= 0)
            {
                bAllCharactersValid = false;
            }
            for (int M = 0; M < MoveCount; ++M)
            {
                const MoveData& Move = Def.Moves[M];
                if (Move.Id == MoveId::None || Move.Name[0] == '\0' || Move.InputLabel[0] == '\0')
                {
                    bAllCharactersValid = false;
                }
                if (Move.Id != MoveId::Guard && Move.TotalFrames() <= 0)
                {
                    bAllCharactersValid = false;
                }
            }
            if (Def.GetMove(MoveId::Special).MeterCost != 50)
            {
                bAllCharactersValid = false;
            }
        }
        Check(bAllCharactersValid, "TC-01", "3 characters x 6 defined moves, valid frame data and 50-meter specials");
    }

    // TC-02: light attack connects and deals damage.
    int LightFrames = 0;
    int LightDamage = 0;
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 7);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        const int HealthBefore = Sim.GetFighter(1).Health;
        MoveId HitMove = MoveId::None;
        LightFrames = StepUntilHit(Sim, 0, 30, PressLight(), Empty(), &HitMove, &LightDamage);
        Check(
            LightFrames > 0 && HitMove == MoveId::Light && LightDamage > 0 &&
                Sim.GetFighter(1).Health == HealthBefore - LightDamage,
            "TC-02",
            "Light attack connects, reports Hit, and subtracts exact damage");
    }

    // TC-03: heavy has later contact and larger damage than light.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 8);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        int HeavyDamage = 0;
        MoveId HitMove = MoveId::None;
        const int HeavyFrames = StepUntilHit(Sim, 0, 40, PressHeavy(), Empty(), &HitMove, &HeavyDamage);
        Check(
            HeavyFrames > LightFrames && HeavyDamage > LightDamage && HitMove == MoveId::Heavy,
            "TC-03",
            "Heavy attack has longer startup and higher damage than light");
    }

    // TC-04: aerial attack only works while airborne and connects.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Riven, CharacterId::Kaia, Difficulty::Rookie, 9);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 600);
        Input Jump;
        Jump.Jump = true;
        Sim.Step(Jump);
        Sim.Step(Empty());
        Sim.Step(Empty());
        const bool bAirborne = Sim.GetFighter(0).Y > 0;
        MoveId HitMove = MoveId::None;
        const int Frames = StepUntilHit(Sim, 0, 40, PressLight(), Empty(), &HitMove);
        Check(
            bAirborne && Frames > 0 && HitMove == MoveId::Aerial,
            "TC-04",
            "Jump + attack starts and lands the aerial move while airborne");
    }

    // TC-05: guard reduces damage and builds blockstun / guard damage.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 10);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 610);
        Sim.DebugSetAiInputOverride(true, HoldGuard());
        const int GuardHealthBefore = Sim.GetFighter(1).Health;
        const int GuardMeterBefore = Sim.GetFighter(1).GuardMeter;
        bool bBlockedReal = false;
        int Chip = 0;
        for (int Frame = 0; Frame < 40 && !bBlockedReal; ++Frame)
        {
            Input In = HoldGuard();
            if (Frame == 0)
            {
                In.Heavy = true;
            }
            Sim.Step(In);
            for (const Event& E : Sim.GetEvents())
            {
                if (E.Type == EventType::Block && E.Attacker == 0)
                {
                    bBlockedReal = true;
                    Chip = E.Value;
                }
            }
        }
        Check(
            bBlockedReal && Chip > 0 && Chip < 85 &&
                Sim.GetFighter(1).Health == GuardHealthBefore - Chip &&
                Sim.GetFighter(1).GuardMeter < GuardMeterBefore,
            "TC-05",
            "Guard produces chip damage, Block event, and guard-meter loss");
    }

    // TC-06: throw works in range, ignores guard, knocks down, and misses at range.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 11);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 580);
        Sim.DebugSetAiInputOverride(true, HoldGuard());
        bool bThrowHit = false;
        bool bKnockdown = false;
        int ThrowDamage = 0;
        for (int Frame = 0; Frame < 40 && !bThrowHit; ++Frame)
        {
            Sim.Step(Frame == 0 ? PressThrow() : Empty());
            for (const Event& E : Sim.GetEvents())
            {
                if (E.Type == EventType::Hit && E.Move == MoveId::Throw && E.Attacker == 0)
                {
                    bThrowHit = true;
                    ThrowDamage = E.Value;
                    bKnockdown = Sim.GetFighter(1).State == ActorState::Knockdown;
                }
            }
        }

        Simulation MissSim;
        MissSim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 11);
        AdvanceToFighting(MissSim);
        MissSim.DebugSetPosition(0, 500);
        MissSim.DebugSetPosition(1, 650);
        const int MissFrames = StepUntilHit(MissSim, 0, 30, PressThrow(), Empty());
        Check(
            bThrowHit && ThrowDamage > 0 && bKnockdown && MissFrames < 0,
            "TC-06",
            "Throw is unblockable, causes knockdown in range, and whiffs outside range");
    }

    // TC-07: special requires meter, consumes 50, spawns a projectile, and damages.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 12);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 380);
        Sim.DebugSetPosition(1, 760);
        Sim.DebugSetMeter(0, 0);
        Sim.Step(PressSpecial());
        for (int Frame = 0; Frame < 15; ++Frame)
        {
            Sim.Step(Empty());
        }
        const bool bNoMeterNoSpawn = !Sim.GetProjectile(0).Active && Sim.GetFighter(0).State != ActorState::Attacking;

        Sim.DebugForceNeutral(0);
        Sim.DebugForceNeutral(1);
        Sim.DebugSetPosition(0, 380);
        Sim.DebugSetPosition(1, 760);
        Sim.DebugSetMeter(0, 50);
        const int HealthBefore = Sim.GetFighter(1).Health;
        bool bSpawned = false;
        bool bHit = false;
        for (int Frame = 0; Frame < 90 && !bHit; ++Frame)
        {
            Sim.Step(Frame == 0 ? PressSpecial() : Empty());
            bSpawned = bSpawned || HasEvent(Sim, EventType::ProjectileSpawn, 0);
            for (const Event& E : Sim.GetEvents())
            {
                if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Special)
                {
                    bHit = true;
                }
            }
        }
        Check(
            bNoMeterNoSpawn && bSpawned && bHit && Sim.GetFighter(0).Meter == 0 &&
                Sim.GetFighter(1).Health == HealthBefore - 120,
            "TC-07",
            "Special is meter-gated, consumes 50, spawns projectile, and deals 120");
    }

    // TC-08: light cancels into heavy and combo scaling applies.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 13);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        const int FirstFrames = StepUntilHit(Sim, 0, 20, PressLight(), Empty());
        Sim.Step(PressHeavy());
        bool bSecondHit = false;
        int SecondDamage = 0;
        for (int Frame = 0; Frame < 30 && !bSecondHit; ++Frame)
        {
            if (Frame > 0)
            {
                Sim.Step(Empty());
            }
            for (const Event& E : Sim.GetEvents())
            {
                if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Heavy)
                {
                    bSecondHit = true;
                    SecondDamage = E.Value;
                }
            }
        }
        Check(
            FirstFrames > 0 && bSecondHit && SecondDamage == 76 &&
                Sim.GetComboCount(0) == 2,
            "TC-08",
            "Light cancels into heavy; second hit is scaled to 76 and combo counter is 2");
        if (!(FirstFrames > 0 && bSecondHit && SecondDamage == 76 && Sim.GetComboCount(0) == 2))
        {
            std::printf(
                "[INFO] TC-08 first=%d second=%d secondDamage=%d combo=%d victimState=%d victimStun=%d\n",
                FirstFrames,
                bSecondHit ? 1 : 0,
                SecondDamage,
                Sim.GetComboCount(0),
                static_cast<int>(Sim.GetFighter(1).State),
                Sim.GetFighter(1).StateTimer);
        }
    }

    // TC-09: best-of-three advances rounds and ends the match at two wins.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 14);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        Sim.DebugSetHealth(1, 1);
        StepUntilHit(Sim, 0, 30, PressLight(), Empty());
        bool bRoundOneOver = Sim.GetPhase() == MatchPhase::RoundOver && Sim.GetRoundWins(0) == 1;
        AdvanceRoundFlow(Sim, 125);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        Sim.DebugSetHealth(1, 1);
        StepUntilHit(Sim, 0, 30, PressLight(), Empty());
        const bool bSecondWin = Sim.GetRoundWins(0) == 2 && Sim.GetPhase() == MatchPhase::RoundOver;
        AdvanceRoundFlow(Sim, 125);
        Check(
            bRoundOneOver && bSecondWin && Sim.GetPhase() == MatchPhase::MatchOver &&
                Sim.GetMatchWinner() == 0,
            "TC-09",
            "Two knockout rounds win the best-of-three match");
    }

    // TC-10: timeout resolves by health lead.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 15);
        AdvanceToFighting(Sim);
        Sim.DebugSetHealth(0, 1000);
        Sim.DebugSetHealth(1, 400);
        Sim.DebugSetTimeLeft(1);
        Sim.Step(Empty());
        Check(
            Sim.GetPhase() == MatchPhase::RoundOver && Sim.GetRoundWinner() == 0 &&
                Sim.GetRoundWins(0) == 1,
            "TC-10",
            "Timeout awards the round to the fighter with more health");
    }

    // TC-11: arena bounds clamp knockback.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 16);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 940);
        Sim.DebugSetPosition(1, 1060);
        StepUntilHit(Sim, 0, 40, PressHeavy(), Empty());
        for (int Frame = 0; Frame < 12; ++Frame)
        {
            Sim.Step(Empty());
        }
        Check(
            Sim.GetFighter(1).X <= ArenaMaxX && Sim.GetFighter(1).X >= 1060,
            "TC-11",
            "Heavy knockback is applied and clamped at the arena edge");
    }

    // TC-12: guard meter depletion triggers a guard break.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 17);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 610);
        Sim.DebugSetGuard(1, 5);
        Sim.DebugSetAiInputOverride(true, HoldGuard());
        bool bBreak = false;
        for (int Frame = 0; Frame < 40 && !bBreak; ++Frame)
        {
            Sim.Step(Frame == 0 ? PressHeavy() : Empty());
            bBreak = bBreak || HasEvent(Sim, EventType::GuardBreak, 0, 1);
        }
        Check(
            bBreak && Sim.GetFighter(1).State == ActorState::Hitstun,
            "TC-12",
            "Depleting guard meter emits GuardBreak and puts the defender in hitstun");
    }

    // TC-13: 60 seconds without input cannot hang; five draws end the match.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 18);
        AdvanceToFighting(Sim);
        int Steps = 0;
        while (Sim.GetPhase() != MatchPhase::MatchOver && Steps < 25000)
        {
            Sim.Step(Empty());
            ++Steps;
        }
        Check(
            Steps < 25000 && Sim.GetPhase() == MatchPhase::MatchOver,
            "TC-13A",
            "Repeated no-input rounds reach a finite MatchOver state");
        Check(
            Sim.GetPhase() == MatchPhase::MatchOver && Sim.GetMatchWinner() == -1,
            "TC-13B",
            "Five equal-health timeouts resolve as a drawn match");
        if (Sim.GetPhase() != MatchPhase::MatchOver || Sim.GetMatchWinner() != -1)
        {
            std::printf(
                "[INFO] TC-13 steps=%d phase=%d round=%d wins=%d/%d winner=%d\n",
                Steps,
                static_cast<int>(Sim.GetPhase()),
                Sim.GetRoundNumber(),
                Sim.GetRoundWins(0),
                Sim.GetRoundWins(1),
                Sim.GetMatchWinner());
        }
    }

    // TC-14: identical seeds and inputs are deterministic.
    {
        Simulation A;
        Simulation B;
        A.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Master, 0x12345678u);
        B.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Master, 0x12345678u);
        for (int I = 0; I < 1500; ++I)
        {
            A.Step(Empty());
            B.Step(Empty());
        }
        bool bSame = true;
        for (int Index = 0; Index < 2; ++Index)
        {
            bSame = bSame && A.GetFighter(Index).X == B.GetFighter(Index).X;
            bSame = bSame && A.GetFighter(Index).Y == B.GetFighter(Index).Y;
            bSame = bSame && A.GetFighter(Index).Health == B.GetFighter(Index).Health;
            bSame = bSame && A.GetFighter(Index).Meter == B.GetFighter(Index).Meter;
        }
        bSame = bSame && A.GetRngState() == B.GetRngState() &&
            A.GetRoundNumber() == B.GetRoundNumber() &&
            A.GetRoundWins(0) == B.GetRoundWins(0);
        Check(bSame, "TC-14", "Fixed-step simulation is deterministic for identical seed and inputs");
    }

    // TC-15: higher AI difficulty deals more damage to an idle player.
    {
        int DamageByDifficulty[3] = { 0, 0, 0 };
        for (int DifficultyIndex = 0; DifficultyIndex < 3; ++DifficultyIndex)
        {
            Simulation Sim;
            Sim.StartMatch(
                CharacterId::Kaia,
                CharacterId::Riven,
                static_cast<Difficulty>(DifficultyIndex),
                0xC0FFEEu);
            AdvanceToFighting(Sim, false);
            for (int Frame = 0; Frame < 1800; ++Frame)
            {
                Sim.Step(Empty());
            }
            DamageByDifficulty[DifficultyIndex] = Sim.GetDamageDealt(1);
        }
        Check(
            DamageByDifficulty[2] > DamageByDifficulty[0],
            "TC-15",
            "Master AI deals more damage than Rookie over the same scripted window");
        std::printf(
            "[INFO] TC-15 AI damage Rookie=%d Fighter=%d Master=%d\n",
            DamageByDifficulty[0],
            DamageByDifficulty[1],
            DamageByDifficulty[2]);
    }

    // TC-16: mashing Light in the corner must not loop forever (hitstun must decay / combo must cap).
    {
        int MaxComboByAttacker[2] = { 0, 0 };
        for (int Attacker = 0; Attacker < 2; ++Attacker)
        {
            Simulation Sim;
            if (Attacker == 0)
            {
                Sim.StartMatch(CharacterId::Riven, CharacterId::Kaia, Difficulty::Rookie, 21);
            }
            else
            {
                Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 22);
            }
            AdvanceToFighting(Sim);
            Sim.DebugSetPosition(0, 1050);
            Sim.DebugSetPosition(1, 1140);
            Sim.DebugSetAiFrozen(true);
            for (int Frame = 0; Frame < 400; ++Frame)
            {
                Input In;
                In.Light = true;
                Sim.Step(In);
                if (Sim.GetComboCount(Attacker) > MaxComboByAttacker[Attacker])
                {
                    MaxComboByAttacker[Attacker] = Sim.GetComboCount(Attacker);
                }
            }
        }
        std::printf("[INFO] TC-16 maxComboCornerLightMashP1=%d maxComboCornerLightMashAI=%d\n", MaxComboByAttacker[0], MaxComboByAttacker[1]);
        Check(MaxComboByAttacker[0] <= 8 && MaxComboByAttacker[1] <= 8, "TC-16", "Corner Light mashing (P1 and AI) cannot loop forever (max combo <= 8)");
    }

    // TC-17: hitstop freezes the world for the impact frames, then the simulation resumes.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 23);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 500);
        Sim.DebugSetPosition(1, 590);
        const int HitFrame = StepUntilHit(Sim, 0, 30, PressLight(), Empty());
        const int HitstopAfterHit = Sim.GetHitstopTicks();
        const int HealthAfterHit = Sim.GetFighter(1).Health;
        const int MoveFrameAfterHit = Sim.GetFighter(0).MoveFrame;
        int FrozenSteps = 0;
        while (Sim.GetHitstopTicks() > 0 && FrozenSteps < 30)
        {
            Sim.Step(Empty());
            ++FrozenSteps;
        }
        const bool bFrozen = FrozenSteps > 0 &&
            Sim.GetFighter(1).Health == HealthAfterHit &&
            Sim.GetFighter(1).State == ActorState::Hitstun &&
            Sim.GetFighter(0).MoveFrame == MoveFrameAfterHit;
        for (int Frame = 0; Frame < 120; ++Frame)
        {
            Sim.Step(Empty());
        }
        const bool bResumed = Sim.GetFighter(1).State == ActorState::Neutral &&
            Sim.GetFighter(0).State == ActorState::Neutral;
        Check(HitFrame > 0 && HitstopAfterHit >= 4 && bFrozen && bResumed, "TC-17",
            "Hit connects, hitstop freezes sim for N frames, then both fighters recover");
        std::printf("[INFO] TC-17 hitFrame=%d hitstop=%d frozenSteps=%d\n", HitFrame, HitstopAfterHit, FrozenSteps);
    }

    // TC-18: recovery (后摇) is a real lock: after a whiffed Light the attacker cannot cancel early.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 24);
        AdvanceToFighting(Sim);
        Sim.DebugSetPosition(0, 300);
        Sim.DebugSetPosition(1, 900);
        const MoveData& LightMove = Sim.GetCharacterFor(0).GetMove(MoveId::Light);
        Sim.Step(PressLight());
        const bool bLightStarted = Sim.GetFighter(0).State == ActorState::Attacking &&
            Sim.GetFighter(0).CurrentMove == MoveId::Light;
        int HeavyStartStep = -1;
        for (int Step = 0; Step < 60; ++Step)
        {
            Sim.Step(PressHeavy());
            const Fighter& F = Sim.GetFighter(0);
            if (F.State == ActorState::Attacking && F.CurrentMove == MoveId::Heavy)
            {
                HeavyStartStep = Step;
                break;
            }
        }
        Check(bLightStarted && HeavyStartStep >= LightMove.TotalFrames() - 2, "TC-18",
            "Whiffed Light locks attacker for its full startup/active/recovery before Heavy can start");
        std::printf("[INFO] TC-18 lightTotal=%d heavyStartStep=%d\n", LightMove.TotalFrames(), HeavyStartStep);
    }

    // TC-19: KOF-style target combo Light -> Light works once, then Light -> Heavy / Special.
    {
        Simulation Sim;
        Sim.StartMatch(CharacterId::Kaia, CharacterId::Riven, Difficulty::Rookie, 25);
        AdvanceToFighting(Sim);
        // Corner: knockback is clamped so the second jab still reaches.
        Sim.DebugSetPosition(0, 1050);
        Sim.DebugSetPosition(1, 1140);
        const int FirstHit = StepUntilHit(Sim, 0, 30, PressLight(), Empty());
        Sim.Step(PressLight());
        bool bSecondLightHit = false;
        for (int Frame = 0; Frame < 40 && !bSecondLightHit; ++Frame)
        {
            if (Frame > 0)
            {
                Sim.Step(Empty());
            }
            for (const Event& E : Sim.GetEvents())
            {
                if (E.Type == EventType::Hit && E.Attacker == 0 && E.Move == MoveId::Light)
                {
                    bSecondLightHit = true;
                }
            }
        }
        Check(FirstHit > 0 && bSecondLightHit && Sim.GetComboCount(0) == 2, "TC-19",
            "Light cancels into a second Light once (target combo, combo 2)");
    }
    // TC-20: Master AI whiff-punishes a whiffed Light (Riven P1 whiffs at 120; Kaia Master reach = Light 105 + 36).
    {
        int PunishFrame = -1;
        int SeedUsed = -1;
        for (int Attempt = 0; Attempt < 12 && PunishFrame < 0; ++Attempt)
        {
            Simulation Sim;
            Sim.StartMatch(CharacterId::Riven, CharacterId::Kaia, Difficulty::Master, static_cast<std::uint32_t>(27 + Attempt));
            AdvanceToFighting(Sim, false);
            Sim.DebugSetPosition(0, 480);
            Sim.DebugSetPosition(1, 600);
            Sim.Step(PressLight());
            for (int Frame = 0; Frame < 36 && PunishFrame < 0; ++Frame)
            {
                Sim.Step(Empty());
                for (const Event& E : Sim.GetEvents())
                {
                    if (E.Type == EventType::Hit && E.Attacker == 1)
                    {
                        PunishFrame = Frame;
                        SeedUsed = 27 + Attempt;
                    }
                }
            }
        }
        Check(PunishFrame >= 0 && PunishFrame <= 30, "TC-20", "Master AI whiff-punishes a whiffed Light within 30 frames");
        std::printf("[INFO] TC-20 punishFrame=%d seed=%d\n", PunishFrame, SeedUsed);
    }
    std::printf("SUMMARY passed=%d failed=%d\n", Passed, Failed);
    return Failed == 0 ? 0 : 1;
}
