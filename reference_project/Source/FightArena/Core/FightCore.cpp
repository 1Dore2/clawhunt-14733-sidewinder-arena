#include "Core/FightCore.h"

#include <algorithm>
#include <cstdlib>

namespace FightCore
{
namespace
{
int ClampInt(int Value, int Low, int High)
{
    return Value < Low ? Low : (Value > High ? High : Value);
}

int AbsInt(int Value)
{
    return Value < 0 ? -Value : Value;
}

MoveData& InitMove(CharacterDef& Character, int Index, MoveId Id, const char* Name, const char* Label)
{
    MoveData& Move = Character.Moves[Index];
    Move = MoveData{};
    Move.Id = Id;
    Move.Name = Name;
    Move.InputLabel = Label;
    return Move;
}

void SetMove(
    MoveData& Move,
    int Startup,
    int Active,
    int Recovery,
    int Damage,
    int Hitstun,
    int Blockstun,
    int KnockbackX,
    int MeterGain,
    int RangeMax,
    int HitCenterY = 95,
    int HitHalfHeight = 80,
    int CancelWindow = 10,
    int KnockdownFrames = 0,
    int LaunchVy = 0,
    int ArmorFrames = 0,
    int GuardDamage = 0,
    int MeterCost = 0,
    bool AirOnly = false,
    bool Unblockable = false,
    bool Knockdown = false,
    bool SpawnProjectile = false,
    int ProjectileSpeed = 0,
    int DashSpeed = 0,
    int Hitstop = 6)
{
    Move.Startup = Startup;
    Move.Active = Active;
    Move.Recovery = Recovery;
    Move.Damage = Damage;
    Move.ChipDamage = Damage > 0 ? std::max(1, (Damage + 9) / 10) : 0;
    Move.Hitstun = Hitstun;
    Move.Blockstun = Blockstun;
    Move.KnockbackX = KnockbackX;
    Move.MeterGain = MeterGain;
    Move.MeterCost = MeterCost;
    Move.RangeMax = RangeMax;
    Move.HitCenterY = HitCenterY;
    Move.HitHalfHeight = HitHalfHeight;
    Move.CancelWindow = CancelWindow;
    Move.KnockdownFrames = KnockdownFrames;
    Move.LaunchVy = LaunchVy;
    Move.ArmorFrames = ArmorFrames;
    Move.GuardDamage = GuardDamage > 0 ? GuardDamage : std::max(4, Damage / 4);
    Move.AirOnly = AirOnly;
    Move.GroundOnly = !AirOnly;
    Move.Unblockable = Unblockable;
    Move.Knockdown = Knockdown;
    Move.SpawnProjectile = SpawnProjectile;
    Move.ProjectileSpeed = ProjectileSpeed;
    Move.DashSpeed = DashSpeed;
    Move.Hitstop = Hitstop;
}

void ConfigureGuard(MoveData& Move)
{
    Move = MoveData{};
    Move.Id = MoveId::Guard;
    Move.Name = "Guard";
    Move.InputLabel = "S / Down";
    Move.GroundOnly = true;
    Move.CancelWindow = 0;
    Move.HitCenterY = 90;
    Move.HitHalfHeight = 80;
}

CharacterDef MakeKaia()
{
    CharacterDef C{};
    C.Id = CharacterId::Kaia;
    C.Name = "KAIA";
    C.Archetype = "Balanced / Projectile";
    C.SpecialName = "Ember Arc";
    C.MaxHealth = 1000;
    C.WalkSpeed = 6;
    C.BackSpeed = 5;
    C.JumpSpeed = 48;
    C.BodyWidth = 90;
    C.BodyHeight = 190;
    C.Special = SpecialKind::Projectile;

    auto& Light = InitMove(C, 0, MoveId::Light, "Spark Jab", "J");
    SetMove(Light, 4, 3, 12, 32, 15, 9, 90, 7, 105, 100, 75, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 6);

    auto& Heavy = InitMove(C, 1, MoveId::Heavy, "Solar Kick", "K");
    SetMove(Heavy, 12, 4, 22, 85, 22, 12, 260, 12, 145, 100, 85, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 10);

    auto& Aerial = InitMove(C, 2, MoveId::Aerial, "Falling Star", "J in air");
    SetMove(Aerial, 6, 6, 14, 58, 18, 10, 160, 10, 120, -100, 180, 8, 0, 0, 0, 0, 0, true, false, false, false, 0, 0, 7);

    ConfigureGuard(C.Moves[3]);

    auto& Throw = InitMove(C, 4, MoveId::Throw, "Talon Toss", "U");
    SetMove(Throw, 5, 2, 26, 75, 0, 0, 180, 8, 85, 85, 55, 0, 45, 0, 0, 0, 0, false, true, true, false, 0, 0, 10);

    auto& Special = InitMove(C, 5, MoveId::Special, C.SpecialName, "L");
    SetMove(Special, 12, 4, 28, 120, 26, 15, 320, 0, 0, 110, 55, 0, 0, 0, 0, 0, 50, false, false, false, true, 18, 0, 8);
    return C;
}

CharacterDef MakeRiven()
{
    CharacterDef C{};
    C.Id = CharacterId::Riven;
    C.Name = "RIVEN";
    C.Archetype = "Rushdown / Dash";
    C.SpecialName = "Gale Breaker";
    C.MaxHealth = 900;
    C.WalkSpeed = 8;
    C.BackSpeed = 6;
    C.JumpSpeed = 52;
    C.BodyWidth = 82;
    C.BodyHeight = 180;
    C.Special = SpecialKind::DashStrike;

    auto& Light = InitMove(C, 0, MoveId::Light, "Quick Cut", "J");
    SetMove(Light, 3, 2, 10, 25, 14, 8, 70, 6, 95, 95, 70, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 5);

    auto& Heavy = InitMove(C, 1, MoveId::Heavy, "Rising Fang", "K");
    SetMove(Heavy, 9, 4, 17, 70, 20, 11, 210, 10, 125, 95, 80, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 8);

    auto& Aerial = InitMove(C, 2, MoveId::Aerial, "Crescent Dive", "J in air");
    SetMove(Aerial, 5, 5, 12, 50, 17, 9, 160, 9, 115, -100, 180, 8, 0, 0, 0, 0, 0, true, false, false, false, 0, 0, 6);

    ConfigureGuard(C.Moves[3]);

    auto& Throw = InitMove(C, 4, MoveId::Throw, "Slip Catch", "U");
    SetMove(Throw, 4, 2, 22, 60, 0, 0, 160, 7, 80, 80, 50, 0, 40, 0, 0, 0, 0, false, true, true, false, 0, 0, 9);

    auto& Special = InitMove(C, 5, MoveId::Special, C.SpecialName, "L");
    SetMove(Special, 9, 4, 24, 95, 24, 13, 280, 0, 150, 95, 75, 0, 0, 0, 0, 0, 50, false, false, false, false, 0, 14, 8);
    return C;
}

CharacterDef MakeBrutus()
{
    CharacterDef C{};
    C.Id = CharacterId::Brutus;
    C.Name = "BRUTUS";
    C.Archetype = "Heavy / Armor";
    C.SpecialName = "Titan Quake";
    C.MaxHealth = 1150;
    C.WalkSpeed = 4;
    C.BackSpeed = 3;
    C.JumpSpeed = 42;
    C.BodyWidth = 105;
    C.BodyHeight = 205;
    C.Special = SpecialKind::Quake;

    auto& Light = InitMove(C, 0, MoveId::Light, "Iron Jab", "J");
    SetMove(Light, 6, 3, 14, 38, 16, 10, 100, 8, 115, 105, 85, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 7);

    auto& Heavy = InitMove(C, 1, MoveId::Heavy, "Hammer Fist", "K");
    SetMove(Heavy, 15, 5, 24, 110, 25, 15, 340, 15, 165, 105, 95, 12, 0, 0, 0, 0, 0, false, false, false, false, 0, 0, 11);

    auto& Aerial = InitMove(C, 2, MoveId::Aerial, "Meteor Drop", "J in air");
    SetMove(Aerial, 8, 6, 14, 72, 20, 11, 200, 12, 135, -100, 180, 8, 0, 0, 0, 0, 0, true, false, false, false, 0, 0, 8);

    ConfigureGuard(C.Moves[3]);

    auto& Throw = InitMove(C, 4, MoveId::Throw, "Ground Breaker", "U");
    SetMove(Throw, 7, 2, 26, 90, 0, 0, 220, 10, 95, 90, 60, 0, 50, 0, 0, 0, 0, false, true, true, false, 0, 0, 10);

    auto& Special = InitMove(C, 5, MoveId::Special, C.SpecialName, "L");
    SetMove(Special, 15, 4, 30, 140, 28, 16, 380, 0, 200, 55, 110, 0, 0, 0, 18, 0, 50, false, false, false, false, 0, 0, 12);
    return C;
}

const CharacterDef& CharacterTable(int Index)
{
    static const CharacterDef Characters[3] = { MakeKaia(), MakeRiven(), MakeBrutus() };
    return Characters[Index];
}
}

Simulation::Simulation()
{
    CharacterIds[0] = CharacterId::Kaia;
    CharacterIds[1] = CharacterId::Riven;
    Characters[0] = GetCharacter(CharacterIds[0]);
    Characters[1] = GetCharacter(CharacterIds[1]);
    ResetRound();
    Events.reserve(64);
}

const CharacterDef& Simulation::GetCharacter(CharacterId Id)
{
    return CharacterTable(static_cast<int>(Id));
}

const char* Simulation::CharacterName(CharacterId Id)
{
    return GetCharacter(Id).Name;
}

const char* Simulation::CharacterArchetype(CharacterId Id)
{
    return GetCharacter(Id).Archetype;
}

const char* Simulation::CharacterSpecialName(CharacterId Id)
{
    return GetCharacter(Id).SpecialName;
}

const char* Simulation::DifficultyName(Difficulty Value)
{
    switch (Value)
    {
    case Difficulty::Rookie: return "ROOKIE";
    case Difficulty::Fighter: return "FIGHTER";
    case Difficulty::Master: return "MASTER";
    default: return "?";
    }
}

const char* Simulation::MoveName(MoveId Id)
{
    switch (Id)
    {
    case MoveId::Light: return "Light";
    case MoveId::Heavy: return "Heavy";
    case MoveId::Aerial: return "Aerial";
    case MoveId::Guard: return "Guard";
    case MoveId::Throw: return "Throw";
    case MoveId::Special: return "Special";
    default: return "None";
    }
}

void Simulation::StartMatch(
    CharacterId P1Character,
    CharacterId P2Character,
    Difficulty InDifficulty,
    std::uint32_t Seed)
{
    CharacterIds[0] = P1Character;
    CharacterIds[1] = P2Character;
    Characters[0] = GetCharacter(P1Character);
    Characters[1] = GetCharacter(P2Character);
    AiDifficulty = InDifficulty;
    RngState = Seed == 0 ? 1u : Seed;
    RoundNumber = 1;
    RoundWins[0] = RoundWins[1] = 0;
    DamageDealt[0] = DamageDealt[1] = 0;
    LastRoundWinner = -1;
    MatchWinner = -1;
    Events.clear();
    TotalTicks = 0;
    HitstopTicks = 0;
    bLastHitBlocked = false;
    AiDecisionCooldown = 0;
    AiIntentTicks = 0;
    AiIntent = 0;
    AiApproachDirection = 0;
    bAiFrozen = false;
    bAiInputOverride = false;
    AiInputOverride = Input{};
    Fighters[0] = Fighter{};
    Fighters[1] = Fighter{};
    Fighters[0].Character = CharacterIds[0];
    Fighters[1].Character = CharacterIds[1];
    Fighters[0].Meter = 0;
    Fighters[1].Meter = 0;
    ResetRound();
    Phase = MatchPhase::RoundIntro;
    IntroTicksLeft = IntroTicks;
}

void Simulation::ResetRound()
{
    for (int Index = 0; Index < 2; ++Index)
    {
        const int SavedMeter = Fighters[Index].Meter;
        Fighters[Index] = Fighter{};
        Fighter& F = Fighters[Index];
        F.Character = CharacterIds[Index];
        F.MaxHealth = Characters[Index].MaxHealth;
        F.Health = F.MaxHealth;
        F.Meter = SavedMeter;
        F.GuardMeter = 100;
        F.X = Index == 0 ? 360 : 840;
        F.Y = 0;
        F.Facing = Index == 0 ? 1 : -1;
        F.State = ActorState::Neutral;
    }
    for (int Index = 0; Index < 2; ++Index)
    {
        Projectiles[Index] = Projectile{};
        ComboCount[Index] = 0;
        ComboTimer[Index] = 0;
    }
    TimeLeftTicks = RoundTicks;
    RoundOverTicksLeft = 0;
    LastHitY = 120;
    HitFlashTicks = 0;
    HitstopTicks = 0;
    bLastHitBlocked = false;
    AiIntentTicks = 0;
    AiDecisionCooldown = 0;
}

std::uint32_t Simulation::NextRandom()
{
    std::uint32_t X = RngState;
    X ^= X << 13;
    X ^= X >> 17;
    X ^= X << 5;
    RngState = X == 0 ? 1u : X;
    return RngState;
}

int Simulation::RandomPercent()
{
    return static_cast<int>(NextRandom() % 100u);
}

void Simulation::Step(const Input& HumanInput)
{
    Events.clear();

    if (Phase == MatchPhase::RoundIntro)
    {
        if (IntroTicksLeft > 0)
        {
            --IntroTicksLeft;
        }
        if (IntroTicksLeft == 0)
        {
            Phase = MatchPhase::Fighting;
            Events.push_back(Event{ EventType::RoundStart, -1, -1, RoundNumber, 600, 120, MoveId::None });
        }
        ++TotalTicks;
        return;
    }

    if (Phase == MatchPhase::RoundOver)
    {
        if (RoundOverTicksLeft > 0)
        {
            --RoundOverTicksLeft;
        }
        if (RoundOverTicksLeft == 0)
        {
            if (RoundWins[0] >= 2 || RoundWins[1] >= 2 || RoundNumber >= 5)
            {
                Phase = MatchPhase::MatchOver;
                MatchWinner = RoundWins[0] > RoundWins[1] ? 0
                    : (RoundWins[1] > RoundWins[0] ? 1 : -1);
                Events.push_back(Event{ EventType::MatchEnd, MatchWinner, -1, 0, 600, 120, MoveId::None });
            }
            else
            {
                ++RoundNumber;
                ResetRound();
                Phase = MatchPhase::RoundIntro;
                IntroTicksLeft = IntroTicks;
            }
        }
        ++TotalTicks;
        return;
    }

    if (Phase == MatchPhase::MatchOver)
    {
        ++TotalTicks;
        return;
    }

    if (HitstopTicks > 0)
    {
        // KOF-style hitstop: freeze the simulation for a few frames on impact,
        // but keep buffering the player's attack input so cancels still come out.
        --HitstopTicks;
        const int HumanIndex = 0;
        Fighter& Human = Fighters[HumanIndex];
        if (Human.State != ActorState::Hitstun && Human.State != ActorState::Blockstun &&
            Human.State != ActorState::Knockdown && Human.State != ActorState::KO)
        {
            const MoveId Requested = ResolveInputMove(HumanIndex, HumanInput);
            if (Requested != MoveId::None)
            {
                Human.BufferedMove = Requested;
                Human.BufferTicks = std::max(Human.BufferTicks, 14);
            }
        }
        ++TotalTicks;
        return;
    }

    UpdateFighterTimers(0);
    UpdateFighterTimers(1);

    if (HitFlashTicks > 0)
    {
        --HitFlashTicks;
    }

    if (Fighters[0].State == ActorState::Neutral && Fighters[0].Y == 0)
    {
        Fighters[0].Facing = Fighters[1].X >= Fighters[0].X ? 1 : -1;
    }
    if (Fighters[1].State == ActorState::Neutral && Fighters[1].Y == 0)
    {
        Fighters[1].Facing = Fighters[0].X >= Fighters[1].X ? 1 : -1;
    }

    const Input AiInput = BuildAiInput();
    const Input Inputs[2] = { HumanInput, AiInput };
    ProcessFighterInput(0, Inputs[0]);
    ProcessFighterInput(1, Inputs[1]);

    for (int Index = 0; Index < 2; ++Index)
    {
        ApplyAttackMotion(Index);
    }
    UpdateFighterPhysics(0);
    UpdateFighterPhysics(1);
    ResolveOverlap();

    PendingHit Pending[2];
    Pending[0] = BuildMeleeHit(0);
    Pending[1] = BuildMeleeHit(1);
    if (Pending[0].Valid)
    {
        ApplyPendingHit(Pending[0]);
    }
    if (Pending[1].Valid)
    {
        ApplyPendingHit(Pending[1]);
    }

    UpdateProjectiles();

    for (int Index = 0; Index < 2; ++Index)
    {
        Fighter& F = Fighters[Index];
        if (F.State == ActorState::Attacking)
        {
            const MoveData& Move = Characters[Index].GetMove(F.CurrentMove);
            ++F.MoveFrame;
            if (F.MoveFrame >= Move.TotalFrames())
            {
                F.State = ActorState::Neutral;
                F.CurrentMove = MoveId::None;
                F.MoveFrame = 0;
                F.CancelWindow = 0;
                F.MoveConnected = false;
                F.MoveSpawned = false;
                F.ArmorUsed = false;
            }
        }
        if (ComboTimer[Index] > 0)
        {
            --ComboTimer[Index];
            if (ComboTimer[Index] == 0)
            {
                ComboCount[Index] = 0;
            }
        }
        if (F.GuardMeter < 100 && F.State != ActorState::Blockstun && TotalTicks % 8u == 0u)
        {
            F.GuardMeter = ClampInt(F.GuardMeter + 1, 0, 100);
        }
    }

    if (TimeLeftTicks > 0)
    {
        --TimeLeftTicks;
    }
    CheckRoundEnd();
    ++TotalTicks;
}

void Simulation::UpdateFighterTimers(int Index)
{
    Fighter& F = Fighters[Index];
    if (F.StateTimer > 0)
    {
        --F.StateTimer;
        if (F.StateTimer == 0)
        {
            if (F.State == ActorState::Knockdown)
            {
                F.State = ActorState::Neutral;
                F.InvulnerableTicks = 15;
            }
            else if (F.State == ActorState::Hitstun || F.State == ActorState::Blockstun)
            {
                F.State = ActorState::Neutral;
            }
        }
    }
    if (F.InvulnerableTicks > 0)
    {
        --F.InvulnerableTicks;
    }
    if (F.CancelWindow > 0)
    {
        --F.CancelWindow;
    }
    if (F.BufferTicks > 0)
    {
        --F.BufferTicks;
        if (F.BufferTicks == 0)
        {
            F.BufferedMove = MoveId::None;
        }
    }
}

bool Simulation::CanCancelInto(int Index, MoveId From, MoveId To) const
{
    if (From == MoveId::Light)
    {
        if (To == MoveId::Light)
        {
            // KOF-style target combo: at most two jabs before cancelling to heavy/special.
            return ComboCount[Index] < 2;
        }
        return To == MoveId::Heavy || To == MoveId::Special || To == MoveId::Throw;
    }
    if (From == MoveId::Heavy || From == MoveId::Aerial)
    {
        return To == MoveId::Special;
    }
    return false;
}

bool Simulation::TryStartMove(int Index, MoveId Requested)
{
    Fighter& F = Fighters[Index];
    if (Requested == MoveId::None || Requested == MoveId::Guard)
    {
        return false;
    }
    if (F.State == ActorState::Hitstun || F.State == ActorState::Blockstun ||
        F.State == ActorState::Knockdown || F.State == ActorState::KO)
    {
        return false;
    }
    if (Requested == MoveId::Aerial)
    {
        if (!F.IsAirborne())
        {
            return false;
        }
    }
    else if (F.IsAirborne())
    {
        return false;
    }
    const MoveData& Move = Characters[Index].GetMove(Requested);
    if (F.Meter < Move.MeterCost)
    {
        return false;
    }
    if (F.State == ActorState::Attacking)
    {
        if (F.CancelWindow <= 0 || !F.MoveConnected ||
            !CanCancelInto(Index, F.CurrentMove, Requested))
        {
            return false;
        }
    }
    StartMove(Index, Requested);
    return true;
}

void Simulation::StartMove(int Index, MoveId Requested)
{
    Fighter& F = Fighters[Index];
    const MoveData& Move = Characters[Index].GetMove(Requested);
    F.State = ActorState::Attacking;
    F.CurrentMove = Requested;
    F.MoveFrame = 0;
    F.MoveConnected = false;
    F.MoveSpawned = false;
    F.ArmorUsed = false;
    F.CancelWindow = 0;
    F.Guarding = false;
    F.BufferedMove = MoveId::None;
    F.BufferTicks = 0;
    F.Meter -= Move.MeterCost;
    F.Meter = ClampInt(F.Meter, 0, 100);
}

MoveId Simulation::ResolveInputMove(int Index, const Input& In) const
{
    const Fighter& F = Fighters[Index];
    MoveId Requested = MoveId::None;
    if (In.Throw) Requested = MoveId::Throw;
    else if (In.Special) Requested = MoveId::Special;
    else if (In.Heavy) Requested = MoveId::Heavy;
    else if (In.Light) Requested = MoveId::Light;

    if (Requested == MoveId::None)
    {
        return MoveId::None;
    }
    if (F.IsAirborne() && (Requested == MoveId::Light || Requested == MoveId::Heavy))
    {
        return MoveId::Aerial;
    }
    if (F.IsAirborne() && (Requested == MoveId::Throw || Requested == MoveId::Special))
    {
        return MoveId::None;
    }
    return Requested;
}

void Simulation::ProcessFighterInput(int Index, const Input& In)
{
    Fighter& F = Fighters[Index];
    F.Guarding = false;
    if (F.State == ActorState::Hitstun || F.State == ActorState::Blockstun ||
        F.State == ActorState::Knockdown || F.State == ActorState::KO)
    {
        return;
    }

    bool StartedAction = false;
    const MoveId Requested = ResolveInputMove(Index, In);

    if (Requested != MoveId::None)
    {
        if (TryStartMove(Index, Requested))
        {
            StartedAction = true;
        }
        else
        {
            const MoveData& Move = Characters[Index].GetMove(Requested);
            if (F.Meter >= Move.MeterCost || Requested != MoveId::Special)
            {
                F.BufferedMove = Requested;
                F.BufferTicks = 8;
            }
        }
    }

    if (!StartedAction && F.BufferedMove != MoveId::None && F.BufferTicks > 0)
    {
        if (TryStartMove(Index, F.BufferedMove))
        {
            StartedAction = true;
        }
    }

    if (StartedAction || F.State != ActorState::Neutral)
    {
        return;
    }

    if (In.Jump && F.Y == 0)
    {
        F.VY = Characters[Index].JumpSpeed;
        F.Y = 1;
        F.Guarding = false;
        return;
    }

    if (F.Y == 0 && In.Guard)
    {
        F.Guarding = true;
        return;
    }

    if (F.Y == 0)
    {
        int Direction = 0;
        if (In.Left)
        {
            Direction -= 1;
        }
        if (In.Right)
        {
            Direction += 1;
        }
        if (Direction != 0)
        {
            const int Speed = Direction == F.Facing ? Characters[Index].WalkSpeed : Characters[Index].BackSpeed;
            F.X = ClampInt(F.X + Direction * Speed, ArenaMinX, ArenaMaxX);
        }
    }
}

void Simulation::ApplyAttackMotion(int Index)
{
    Fighter& F = Fighters[Index];
    if (F.State != ActorState::Attacking)
    {
        return;
    }
    const MoveData& Move = Characters[Index].GetMove(F.CurrentMove);
    if (F.MoveFrame >= Move.Startup && F.MoveFrame < Move.Startup + Move.Active)
    {
        if (Move.DashSpeed != 0)
        {
            F.X = ClampInt(F.X + F.Facing * Move.DashSpeed, ArenaMinX, ArenaMaxX);
        }
        if (Move.SpawnProjectile && !F.MoveSpawned)
        {
            SpawnProjectile(Index, Move);
            F.MoveSpawned = true;
        }
    }
}

void Simulation::SpawnProjectile(int OwnerIndex, const MoveData& Move)
{
    Projectile& P = Projectiles[OwnerIndex];
    P = Projectile{};
    P.Active = true;
    P.Owner = OwnerIndex;
    P.X = Fighters[OwnerIndex].X + Fighters[OwnerIndex].Facing * 100;
    P.Y = Fighters[OwnerIndex].Y + 110;
    P.VX = Fighters[OwnerIndex].Facing * Move.ProjectileSpeed;
    P.Radius = 30;
    P.Lifetime = 150;
    P.Damage = Move.Damage;
    P.ChipDamage = Move.ChipDamage;
    P.Hitstun = Move.Hitstun;
    P.Blockstun = Move.Blockstun;
    P.KnockbackX = Move.KnockbackX;
    P.GuardDamage = Move.GuardDamage;
    P.MeterGain = Move.MeterGain;
    P.CancelWindow = 0;
    P.Hitstop = Move.Hitstop;
    Events.push_back(Event{ EventType::ProjectileSpawn, OwnerIndex, -1, 0, P.X, P.Y, MoveId::Special });
}

void Simulation::UpdateFighterPhysics(int Index)
{
    Fighter& F = Fighters[Index];
    if (F.State == ActorState::KO)
    {
        return;
    }

    if (F.State == ActorState::Hitstun || F.State == ActorState::Blockstun ||
        F.State == ActorState::Knockdown)
    {
        F.X += F.VX / 8;
        if (F.Y == 0)
        {
            F.VX = (F.VX * 3) / 4;
        }
    }
    else if (F.State == ActorState::Neutral && F.Y == 0)
    {
        F.VX = 0;
    }

    if (F.Y > 0 || F.VY > 0)
    {
        F.Y += F.VY;
        F.VY -= Gravity;
        if (F.Y <= 0)
        {
            F.Y = 0;
            F.VY = 0;
        }
    }
    F.X = ClampInt(F.X, ArenaMinX, ArenaMaxX);
}

void Simulation::ResolveOverlap()
{
    if (AbsInt(Fighters[0].Y - Fighters[1].Y) > 130)
    {
        return;
    }
    int Delta = Fighters[1].X - Fighters[0].X;
    if (AbsInt(Delta) >= MinFighterSeparation)
    {
        return;
    }
    const int Overlap = MinFighterSeparation - AbsInt(Delta);
    const int Push = (Overlap + 1) / 2;
    if (Delta >= 0)
    {
        Fighters[0].X -= Push;
        Fighters[1].X += Push;
    }
    else
    {
        Fighters[0].X += Push;
        Fighters[1].X -= Push;
    }
    Fighters[0].X = ClampInt(Fighters[0].X, ArenaMinX, ArenaMaxX);
    Fighters[1].X = ClampInt(Fighters[1].X, ArenaMinX, ArenaMaxX);
}

Simulation::PendingHit Simulation::BuildMeleeHit(int AttackerIndex) const
{
    PendingHit Hit{};
    const Fighter& Attacker = Fighters[AttackerIndex];
    if (Attacker.State != ActorState::Attacking || Attacker.MoveConnected)
    {
        return Hit;
    }
    const CharacterDef& AttackerDef = Characters[AttackerIndex];
    const MoveData& Move = AttackerDef.GetMove(Attacker.CurrentMove);
    if (Move.Id == MoveId::None || Move.SpawnProjectile)
    {
        return Hit;
    }
    if (Attacker.MoveFrame < Move.Startup || Attacker.MoveFrame >= Move.Startup + Move.Active)
    {
        return Hit;
    }
    const int VictimIndex = 1 - AttackerIndex;
    const Fighter& Victim = Fighters[VictimIndex];
    if (Victim.State == ActorState::KO || Victim.InvulnerableTicks > 0)
    {
        return Hit;
    }
    if (Move.Id == MoveId::Throw && Victim.IsAirborne())
    {
        return Hit;
    }

    const int ForwardDistance = (Victim.X - Attacker.X) * Attacker.Facing;
    if (ForwardDistance < Move.RangeMin || ForwardDistance > Move.RangeMax)
    {
        return Hit;
    }
    const CharacterDef& VictimDef = Characters[VictimIndex];
    const int AttackerCenterY = Attacker.Y + Move.HitCenterY;
    const int VictimCenterY = Victim.Y + VictimDef.BodyHeight / 2;
    if (AbsInt(AttackerCenterY - VictimCenterY) > Move.HitHalfHeight + VictimDef.BodyHeight / 2)
    {
        return Hit;
    }

    Hit.Valid = true;
    Hit.Blocked = Victim.Guarding && !Move.Unblockable;
    Hit.AttackerIndex = AttackerIndex;
    Hit.VictimIndex = VictimIndex;
    Hit.Move = Move;
    return Hit;
}

Simulation::PendingHit Simulation::BuildProjectileHit(int ProjectileIndex, int VictimIndex) const
{
    PendingHit Hit{};
    const Projectile& Projectile = this->Projectiles[ProjectileIndex];
    if (!Projectile.Active)
    {
        return Hit;
    }
    const Fighter& Victim = Fighters[VictimIndex];
    if (Victim.State == ActorState::KO || Victim.InvulnerableTicks > 0)
    {
        return Hit;
    }
    const CharacterDef& VictimDef = Characters[VictimIndex];
    const int VictimCenterY = Victim.Y + VictimDef.BodyHeight / 2;
    if (AbsInt(Victim.X - Projectile.X) > Projectile.Radius + VictimDef.BodyWidth / 2 ||
        AbsInt(VictimCenterY - Projectile.Y) > Projectile.Radius + VictimDef.BodyHeight / 2)
    {
        return Hit;
    }
    MoveData Move{};
    Move.Id = MoveId::Special;
    Move.Name = "Projectile";
    Move.Startup = 0;
    Move.Active = 1;
    Move.Damage = Projectile.Damage;
    Move.ChipDamage = Projectile.ChipDamage;
    Move.Hitstun = Projectile.Hitstun;
    Move.Blockstun = Projectile.Blockstun;
    Move.KnockbackX = Projectile.KnockbackX;
    Move.MeterGain = Projectile.MeterGain;
    Move.GuardDamage = Projectile.GuardDamage;
    Move.CancelWindow = 0;
    Move.Hitstop = Projectile.Hitstop;

    Hit.Valid = true;
    Hit.Blocked = Victim.Guarding;
    Hit.FromProjectile = true;
    Hit.AttackerIndex = Projectile.Owner;
    Hit.VictimIndex = VictimIndex;
    Hit.ProjectileIndex = ProjectileIndex;
    Hit.Move = Move;
    return Hit;
}

void Simulation::ApplyPendingHit(const PendingHit& Pending)
{
    if (!Pending.Valid)
    {
        return;
    }
    const int AttackerIndex = Pending.AttackerIndex;
    const int VictimIndex = Pending.VictimIndex;
    Fighter& Attacker = Fighters[AttackerIndex];
    Fighter& Victim = Fighters[VictimIndex];
    const MoveData& Move = Pending.Move;

    if (!Pending.FromProjectile)
    {
        Attacker.MoveConnected = true;
        Attacker.CancelWindow = Move.CancelWindow;
    }

    const int HitX = (Attacker.X + Victim.X) / 2;
    const int HitY = Victim.Y + Characters[VictimIndex].BodyHeight * 2 / 3;

    if (Pending.Blocked)
    {
        const int Chip = Move.ChipDamage > 0 ? Move.ChipDamage : std::max(1, Move.Damage / 10);
        const int GuardDamage = Move.GuardDamage > 0 ? Move.GuardDamage : std::max(4, Move.Damage / 4);
        Victim.Health = std::max(0, Victim.Health - Chip);
        DamageDealt[AttackerIndex] += Chip;
        Attacker.Meter = ClampInt(Attacker.Meter + Move.MeterGain / 2, 0, 100);
        Victim.Meter = ClampInt(Victim.Meter + 1, 0, 100);
        Victim.GuardMeter = ClampInt(Victim.GuardMeter - GuardDamage, 0, 100);
        Victim.VX = Attacker.Facing * std::max(30, Move.KnockbackX / 3);
        Event BlockEvent{ EventType::Block, AttackerIndex, VictimIndex, Chip, HitX, HitY, Move.Id };
        Events.push_back(BlockEvent);

        if (Victim.Health <= 0)
        {
            Victim.State = ActorState::KO;
            Victim.VX = 0;
            Victim.VY = 0;
            Events.push_back(Event{ EventType::KO, AttackerIndex, VictimIndex, 0, HitX, HitY, Move.Id });
        }
        else if (Victim.GuardMeter <= 0)
        {
            Victim.GuardMeter = 50;
            Victim.State = ActorState::Hitstun;
            Victim.StateTimer = 30;
            Victim.Guarding = false;
            Victim.LastHitBy = AttackerIndex;
            ComboCount[AttackerIndex] = 1;
            ComboTimer[AttackerIndex] = 45;
            Events.push_back(Event{ EventType::GuardBreak, AttackerIndex, VictimIndex, 0, HitX, HitY, Move.Id });
        }
        else
        {
            Victim.State = ActorState::Blockstun;
            Victim.StateTimer = Move.Blockstun;
            Victim.Guarding = true;
        }
    }
    else
    {
        const bool ContinuingCombo =
            Victim.State == ActorState::Hitstun && Victim.LastHitBy == AttackerIndex;
        const int PreviousCombo = ContinuingCombo ? ComboCount[AttackerIndex] : 0;
        const int NextCombo = PreviousCombo + 1;
        const int Scale = std::max(40, 100 - 10 * PreviousCombo);
        int Damage = std::max(1, (Move.Damage * Scale) / 100);

        const bool ArmorHit = !Pending.FromProjectile && Move.Id != MoveId::Throw &&
            Victim.State == ActorState::Attacking && !Victim.ArmorUsed &&
            Victim.MoveFrame < Characters[VictimIndex].GetMove(Victim.CurrentMove).ArmorFrames;
        if (ArmorHit)
        {
            Damage = std::max(1, (Damage * 70) / 100);
            Victim.Health = std::max(0, Victim.Health - Damage);
            DamageDealt[AttackerIndex] += Damage;
            Attacker.Meter = ClampInt(Attacker.Meter + Move.MeterGain, 0, 100);
            Victim.Meter = ClampInt(Victim.Meter + std::max(1, Move.MeterGain / 3), 0, 100);
            Victim.ArmorUsed = true;
            Events.push_back(Event{ EventType::Hit, AttackerIndex, VictimIndex, Damage, HitX, HitY, Move.Id });
            if (Victim.Health <= 0)
            {
                Victim.State = ActorState::KO;
                Victim.VX = 0;
                Victim.VY = 0;
                Events.push_back(Event{ EventType::KO, AttackerIndex, VictimIndex, 0, HitX, HitY, Move.Id });
            }
        }
        else
        {
            Victim.Health = std::max(0, Victim.Health - Damage);
            DamageDealt[AttackerIndex] += Damage;
            Attacker.Meter = ClampInt(Attacker.Meter + Move.MeterGain, 0, 100);
            Victim.Meter = ClampInt(Victim.Meter + std::max(1, Move.MeterGain / 3), 0, 100);
            Victim.LastHitBy = AttackerIndex;
            Victim.Guarding = false;
            Victim.InvulnerableTicks = 0;
            const bool bVictimWasAirborne = Victim.Y > 0;
            Victim.VX = Attacker.Facing * Move.KnockbackX;
            if (Move.LaunchVy > 0)
            {
                Victim.VY = Move.LaunchVy;
                if (Victim.Y == 0)
                {
                    Victim.Y = 1;
                }
            }
            const int DecayedHitstun = std::max(MinHitstunTicks, Move.Hitstun - HitstunDecayPerHit * PreviousCombo);
            const bool bComboCapReached = PreviousCombo >= MaxComboHits;
            const bool bJuggleCapReached = bVictimWasAirborne && PreviousCombo >= MaxAirJuggleHits;
            if (Move.Knockdown || bComboCapReached || bJuggleCapReached)
            {
                Victim.State = ActorState::Knockdown;
                Victim.StateTimer = Move.KnockdownFrames > 0 ? Move.KnockdownFrames : 40;
            }
            else
            {
                Victim.State = ActorState::Hitstun;
                Victim.StateTimer = DecayedHitstun;
            }
            ComboCount[AttackerIndex] = NextCombo;
            ComboTimer[AttackerIndex] = 60;
            Events.push_back(Event{ EventType::Hit, AttackerIndex, VictimIndex, Damage, HitX, HitY, Move.Id });
            if (Victim.Health <= 0)
            {
                Victim.State = ActorState::KO;
                Victim.StateTimer = 0;
                Victim.VX = 0;
                Victim.VY = 0;
                Events.push_back(Event{ EventType::KO, AttackerIndex, VictimIndex, 0, HitX, HitY, Move.Id });
            }
        }
    }

    LastHitX = HitX;
    LastHitY = HitY;
    HitFlashTicks = 7;
    bLastHitBlocked = Pending.Blocked;
    const int DesiredHitstop = Pending.Blocked
        ? std::max(3, Move.Hitstop - 2)
        : (Pending.FromProjectile ? std::max(4, Move.Hitstop) : Move.Hitstop);
    HitstopTicks = std::max(HitstopTicks, DesiredHitstop);
    if (Pending.FromProjectile && Pending.ProjectileIndex >= 0)
    {
        Projectiles[Pending.ProjectileIndex].Active = false;
    }
}

void Simulation::UpdateProjectiles()
{
    for (int Index = 0; Index < 2; ++Index)
    {
        Projectile& P = Projectiles[Index];
        if (!P.Active)
        {
            continue;
        }
        P.X += P.VX;
        --P.Lifetime;
        if (P.Lifetime <= 0 || P.X < ArenaMinX - 60 || P.X > ArenaMaxX + 60)
        {
            P.Active = false;
            continue;
        }
        const int VictimIndex = 1 - P.Owner;
        if (Fighters[VictimIndex].State != ActorState::KO)
        {
            PendingHit Hit = BuildProjectileHit(Index, VictimIndex);
            if (Hit.Valid)
            {
                ApplyPendingHit(Hit);
            }
        }
    }
}

void Simulation::CheckRoundEnd()
{
    if (Phase != MatchPhase::Fighting)
    {
        return;
    }
    const bool KO0 = Fighters[0].Health <= 0;
    const bool KO1 = Fighters[1].Health <= 0;
    if (KO0 || KO1)
    {
        int Winner = -1;
        if (KO0 && !KO1) Winner = 1;
        else if (KO1 && !KO0) Winner = 0;
        EndRound(Winner);
        return;
    }
    if (TimeLeftTicks <= 0)
    {
        int Winner = -1;
        const long long HealthRatio0 =
            static_cast<long long>(Fighters[0].Health) * Fighters[1].MaxHealth;
        const long long HealthRatio1 =
            static_cast<long long>(Fighters[1].Health) * Fighters[0].MaxHealth;
        if (HealthRatio0 > HealthRatio1) Winner = 0;
        else if (HealthRatio1 > HealthRatio0) Winner = 1;
        EndRound(Winner);
    }
}

void Simulation::EndRound(int WinnerIndex)
{
    LastRoundWinner = WinnerIndex;
    if (WinnerIndex >= 0 && WinnerIndex < 2)
    {
        ++RoundWins[WinnerIndex];
    }
    Phase = MatchPhase::RoundOver;
    RoundOverTicksLeft = RoundOverTicks;
    Events.push_back(Event{ EventType::RoundWin, WinnerIndex, -1, RoundNumber, 600, 120, MoveId::None });
}

Input Simulation::BuildAiInput()
{
    Input In{};
    if (bAiInputOverride)
    {
        return AiInputOverride;
    }
    if (bAiFrozen)
    {
        return In;
    }
    Fighter& Me = Fighters[1];
    const Fighter& Opp = Fighters[0];
    const int DifficultyIndex = static_cast<int>(AiDifficulty);
    static const int DecisionCooldown[3] = { 24, 20, 7 };
    static const int BlockChance[3] = { 12, 48, 86 };
    static const int SpecialChance[3] = { 4, 16, 32 };
    static const int ThrowChance[3] = { 10, 24, 40 };
    static const int HeavyChance[3] = { 26, 38, 46 };

    const int Distance = AbsInt(Opp.X - Me.X);

    // Master AI: whiff-punish the opponent's recovery frames (overrides guard/approach intent and cooldown).
    if (AiDifficulty == Difficulty::Master && Me.State == ActorState::Neutral && Me.Y == 0 &&
        Opp.State == ActorState::Attacking)
    {
        const MoveData& OppMove = Characters[0].GetMove(Opp.CurrentMove);
        const int OppActiveEnd = OppMove.Startup + OppMove.Active;
        if (Opp.MoveFrame >= OppActiveEnd && Distance <= Characters[1].GetMove(MoveId::Light).RangeMax + 36)
        {
            AiIntentTicks = 0;
            AiIntent = 0;
            const int PunishRoll = RandomPercent();
            if (Me.Meter >= 50 && PunishRoll < 40)
            {
                In.Special = true;
            }
            else if (PunishRoll < 72)
            {
                In.Heavy = true;
            }
            else
            {
                In.Light = true;
            }
            AiDecisionCooldown = 4;
            return In;
        }
    }

    if (AiIntentTicks > 0)
    {
        if (AiIntent == 1)
        {
            In.Left = AiApproachDirection < 0;
            In.Right = AiApproachDirection > 0;
        }
        else if (AiIntent == 2)
        {
            In.Guard = true;
        }
        --AiIntentTicks;
        return In;
    }

    if (AiDecisionCooldown > 0)
    {
        --AiDecisionCooldown;
    }

    if (Me.State == ActorState::Attacking)
    {
        if (AiDifficulty == Difficulty::Master && Me.CancelWindow > 0 && Me.MoveConnected)
        {
            if (Me.CurrentMove == MoveId::Light)
            {
                In.Heavy = true;
                AiDecisionCooldown = 2;
            }
            else if (Me.CurrentMove == MoveId::Heavy && Me.Meter >= 50)
            {
                In.Special = true;
                AiDecisionCooldown = 2;
            }
        }
        return In;
    }

    if (Me.State != ActorState::Neutral || AiDecisionCooldown > 0)
    {
        return In;
    }

    bool OppThreat = Opp.State == ActorState::Attacking && Distance <= 230 &&
        Opp.MoveFrame < Characters[0].GetMove(Opp.CurrentMove).Startup + Characters[0].GetMove(Opp.CurrentMove).Active;
    if (Projectiles[0].Active && Projectiles[0].Owner == 0)
    {
        const int ProjectileDistance = AbsInt(Projectiles[0].X - Me.X);
        if (ProjectileDistance <= 280)
        {
            OppThreat = true;
        }
    }
    if (OppThreat && RandomPercent() < BlockChance[DifficultyIndex])
    {
        AiIntent = 2;
        AiIntentTicks = DifficultyIndex == 0 ? 6 : (DifficultyIndex == 1 ? 10 : 16);
        In.Guard = true;
        --AiIntentTicks;
        return In;
    }

    if (AiDifficulty == Difficulty::Rookie && RandomPercent() < 32)
    {
        AiDecisionCooldown = 22;
        return In;
    }

    const int PreferredRange = Characters[1].GetMove(MoveId::Light).RangeMax - 8;
    if (Distance > PreferredRange)
    {
        if (Me.Meter >= 50 && Characters[1].Special == SpecialKind::Projectile &&
            RandomPercent() < SpecialChance[DifficultyIndex])
        {
            In.Special = true;
            AiDecisionCooldown = DecisionCooldown[DifficultyIndex];
            return In;
        }
        AiIntent = 1;
        AiApproachDirection = Opp.X >= Me.X ? 1 : -1;
        AiIntentTicks = Distance > 300 ? 18 : (Distance > 160 ? 10 : 4);
        In.Right = AiApproachDirection > 0;
        In.Left = AiApproachDirection < 0;
        --AiIntentTicks;
        return In;
    }

    const int Roll = RandomPercent();
    if (Me.Meter >= 50 && Roll < SpecialChance[DifficultyIndex])
    {
        In.Special = true;
    }
    else if (Opp.Guarding && Roll < ThrowChance[DifficultyIndex])
    {
        In.Throw = true;
    }
    else if (Roll < HeavyChance[DifficultyIndex])
    {
        In.Heavy = true;
    }
    else
    {
        In.Light = true;
    }
    AiDecisionCooldown = DecisionCooldown[DifficultyIndex];
    return In;
}

void Simulation::DebugSetPosition(int Index, int X, int Y)
{
    Fighter& F = Fighters[Index];
    F.X = ClampInt(X, ArenaMinX, ArenaMaxX);
    F.Y = std::max(0, Y);
    F.VX = 0;
    F.VY = 0;
}

void Simulation::DebugSetHealth(int Index, int Health)
{
    Fighters[Index].Health = ClampInt(Health, 0, Fighters[Index].MaxHealth);
}

void Simulation::DebugSetMeter(int Index, int Meter)
{
    Fighters[Index].Meter = ClampInt(Meter, 0, 100);
}

void Simulation::DebugSetGuard(int Index, int Guard)
{
    Fighters[Index].GuardMeter = ClampInt(Guard, 0, 100);
}

void Simulation::DebugSetTimeLeft(int Ticks)
{
    TimeLeftTicks = std::max(0, Ticks);
}

void Simulation::DebugSetRoundWins(int Index, int Wins)
{
    RoundWins[Index] = ClampInt(Wins, 0, 3);
}

void Simulation::DebugForceNeutral(int Index)
{
    Fighter& F = Fighters[Index];
    F.State = ActorState::Neutral;
    F.StateTimer = 0;
    F.CurrentMove = MoveId::None;
    F.MoveFrame = 0;
    F.CancelWindow = 0;
    F.MoveConnected = false;
    F.MoveSpawned = false;
    F.ArmorUsed = false;
    F.Guarding = false;
    F.BufferedMove = MoveId::None;
    F.BufferTicks = 0;
    F.VY = 0;
    F.Y = 0;
    HitstopTicks = 0;
}

void Simulation::DebugClearProjectiles()
{
    Projectiles[0] = Projectile{};
    Projectiles[1] = Projectile{};
}

void Simulation::DebugSetAiFrozen(bool bFrozen)
{
    bAiFrozen = bFrozen;
}

void Simulation::DebugSetAiInputOverride(bool bEnable, const Input& In)
{
    bAiInputOverride = bEnable;
    AiInputOverride = In;
}
}
