#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace FightCore
{
inline constexpr int TicksPerSecond = 60;
inline constexpr int ArenaWidth = 1200;
inline constexpr int ArenaMinX = 60;
inline constexpr int ArenaMaxX = 1140;
inline constexpr int MinFighterSeparation = 72;
inline constexpr int Gravity = 3;
inline constexpr int RoundTicks = 60 * TicksPerSecond;
inline constexpr int IntroTicks = 90;
inline constexpr int RoundOverTicks = 120;
// KOF-style combo rules: hitstun decays per combo hit, combos cap into a knockdown, juggles are limited.
inline constexpr int HitstunDecayPerHit = 3;
inline constexpr int MinHitstunTicks = 6;
inline constexpr int MaxComboHits = 8;
inline constexpr int MaxAirJuggleHits = 3;

enum class CharacterId : std::uint8_t
{
    Kaia = 0,
    Riven = 1,
    Brutus = 2,
    Count = 3
};

enum class Difficulty : std::uint8_t
{
    Rookie = 0,
    Fighter = 1,
    Master = 2
};

enum class MatchPhase : std::uint8_t
{
    RoundIntro,
    Fighting,
    RoundOver,
    MatchOver
};

enum class ActorState : std::uint8_t
{
    Neutral,
    Attacking,
    Hitstun,
    Blockstun,
    Knockdown,
    KO
};

enum class MoveId : std::uint8_t
{
    None = 0,
    Light = 1,
    Heavy = 2,
    Aerial = 3,
    Guard = 4,
    Throw = 5,
    Special = 6
};

inline constexpr int MoveCount = 6;

enum class SpecialKind : std::uint8_t
{
    Projectile,
    DashStrike,
    Quake
};

enum class EventType : std::uint8_t
{
    Hit,
    Block,
    GuardBreak,
    ProjectileSpawn,
    KO,
    RoundStart,
    RoundWin,
    MatchEnd
};

struct Input
{
    bool Left = false;
    bool Right = false;
    bool Guard = false;
    bool Jump = false;
    bool Light = false;
    bool Heavy = false;
    bool Special = false;
    bool Throw = false;
};

struct MoveData
{
    MoveId Id = MoveId::None;
    const char* Name = "";
    const char* InputLabel = "";
    int Startup = 0;
    int Active = 0;
    int Recovery = 0;
    int Damage = 0;
    int ChipDamage = 0;
    int Hitstun = 0;
    int Blockstun = 0;
    int KnockdownFrames = 0;
    int KnockbackX = 0;
    int LaunchVy = 0;
    int MeterGain = 0;
    int MeterCost = 0;
    int RangeMin = 0;
    int RangeMax = 0;
    int HitCenterY = 90;
    int HitHalfHeight = 80;
    int CancelWindow = 0;
    int ArmorFrames = 0;
    int GuardDamage = 0;
    int ProjectileSpeed = 0;
    int DashSpeed = 0;
    int Hitstop = 6;
    bool AirOnly = false;
    bool GroundOnly = true;
    bool Unblockable = false;
    bool Knockdown = false;
    bool SpawnProjectile = false;

    int TotalFrames() const
    {
        return Startup + Active + Recovery;
    }
};

struct CharacterDef
{
    CharacterId Id = CharacterId::Kaia;
    const char* Name = "";
    const char* Archetype = "";
    const char* SpecialName = "";
    int MaxHealth = 1000;
    int WalkSpeed = 6;
    int BackSpeed = 5;
    int JumpSpeed = 48;
    int BodyWidth = 90;
    int BodyHeight = 190;
    SpecialKind Special = SpecialKind::Projectile;
    std::array<MoveData, MoveCount> Moves{};

    const MoveData& GetMove(MoveId Value) const
    {
        return Moves[static_cast<int>(Value) - 1];
    }
};

struct Fighter
{
    CharacterId Character = CharacterId::Kaia;
    int X = 0;
    int Y = 0;
    int VX = 0;
    int VY = 0;
    int Facing = 1;
    int Health = 1000;
    int MaxHealth = 1000;
    int Meter = 0;
    int GuardMeter = 100;
    ActorState State = ActorState::Neutral;
    int StateTimer = 0;
    MoveId CurrentMove = MoveId::None;
    int MoveFrame = 0;
    bool MoveConnected = false;
    bool MoveSpawned = false;
    bool ArmorUsed = false;
    int CancelWindow = 0;
    bool Guarding = false;
    int InvulnerableTicks = 0;

    MoveId BufferedMove = MoveId::None;
    int BufferTicks = 0;
    int LastHitBy = -1;

    bool IsAirborne() const
    {
        return Y > 0 || VY > 0;
    }
};

struct Projectile
{
    bool Active = false;
    int Owner = 0;
    int X = 0;
    int Y = 0;
    int VX = 0;
    int Radius = 30;
    int Lifetime = 0;
    int Damage = 0;
    int ChipDamage = 0;
    int Hitstun = 0;
    int Blockstun = 0;
    int KnockbackX = 0;
    int GuardDamage = 0;
    int MeterGain = 0;
    int CancelWindow = 0;
    int Hitstop = 0;
};

struct Event
{
    EventType Type = EventType::Hit;
    int Attacker = -1;
    int Victim = -1;
    int Value = 0;
    int X = 600;
    int Y = 120;
    MoveId Move = MoveId::None;
};

class Simulation
{
public:
    Simulation();

    static const CharacterDef& GetCharacter(CharacterId Id);
    static const char* CharacterName(CharacterId Id);
    static const char* CharacterArchetype(CharacterId Id);
    static const char* CharacterSpecialName(CharacterId Id);
    static const char* DifficultyName(Difficulty Value);
    static const char* MoveName(MoveId Id);

    void StartMatch(
        CharacterId P1Character,
        CharacterId P2Character,
        Difficulty InDifficulty,
        std::uint32_t Seed = 1);

    void Step(const Input& HumanInput);

    const Fighter& GetFighter(int Index) const { return Fighters[Index]; }
    const CharacterDef& GetCharacterFor(int Index) const { return Characters[Index]; }
    const Projectile& GetProjectile(int Index) const { return Projectiles[Index]; }
    const std::vector<Event>& GetEvents() const { return Events; }

    MatchPhase GetPhase() const { return Phase; }
    Difficulty GetDifficulty() const { return AiDifficulty; }
    int GetRoundNumber() const { return RoundNumber; }
    int GetRoundWins(int Index) const { return RoundWins[Index]; }
    int GetTimeLeftTicks() const { return TimeLeftTicks; }
    int GetIntroTicksLeft() const { return IntroTicksLeft; }
    int GetRoundOverTicksLeft() const { return RoundOverTicksLeft; }
    int GetRoundWinner() const { return LastRoundWinner; }
    int GetMatchWinner() const { return MatchWinner; }
    int GetComboCount(int AttackerIndex) const { return ComboCount[AttackerIndex]; }
    int GetComboTimer(int AttackerIndex) const { return ComboTimer[AttackerIndex]; }
    int GetDamageDealt(int AttackerIndex) const { return DamageDealt[AttackerIndex]; }
    int GetLastHitX() const { return LastHitX; }
    int GetLastHitY() const { return LastHitY; }
    int GetHitFlashTicks() const { return HitFlashTicks; }
    int GetHitstopTicks() const { return HitstopTicks; }
    bool WasLastHitBlocked() const { return bLastHitBlocked; }
    std::uint64_t GetTotalTicks() const { return TotalTicks; }
    std::uint32_t GetRngState() const { return RngState; }

    void DebugSetPosition(int Index, int X, int Y = 0);
    void DebugSetHealth(int Index, int Health);
    void DebugSetMeter(int Index, int Meter);
    void DebugSetGuard(int Index, int Guard);
    void DebugSetTimeLeft(int Ticks);
    void DebugSetRoundWins(int Index, int Wins);
    void DebugForceNeutral(int Index);
    void DebugClearProjectiles();
    void DebugSetAiFrozen(bool bFrozen);
    void DebugSetAiInputOverride(bool bEnable, const Input& In = Input{});

private:
    struct PendingHit
    {
        bool Valid = false;
        bool Blocked = false;
        bool FromProjectile = false;
        int AttackerIndex = 0;
        int VictimIndex = 0;
        int ProjectileIndex = -1;
        MoveData Move{};
    };

    void ResetRound();
    void EndRound(int WinnerIndex);
    void UpdateMatchFlow();

    Input BuildAiInput();
    Input ChooseAiIntent(int DistanceToOpponent);

    void ProcessFighterInput(int Index, const Input& In);
    MoveId ResolveInputMove(int Index, const Input& In) const;
    bool TryStartMove(int Index, MoveId Requested);
    bool CanCancelInto(int Index, MoveId From, MoveId To) const;
    void StartMove(int Index, MoveId Requested);
    void ApplyAttackMotion(int Index);

    PendingHit BuildMeleeHit(int AttackerIndex) const;
    PendingHit BuildProjectileHit(int ProjectileIndex, int VictimIndex) const;
    void ApplyPendingHit(const PendingHit& Pending);
    void ApplyAttackContact(int AttackerIndex, const MoveData& Move);

    void UpdateFighterPhysics(int Index);
    void UpdateFighterTimers(int Index);
    void ResolveOverlap();
    void SpawnProjectile(int OwnerIndex, const MoveData& Move);
    void UpdateProjectiles();
    void CheckRoundEnd();

    std::uint32_t NextRandom();
    int RandomPercent();

    CharacterDef Characters[2];
    CharacterId CharacterIds[2];
    Difficulty AiDifficulty = Difficulty::Fighter;
    MatchPhase Phase = MatchPhase::RoundIntro;
    Fighter Fighters[2];
    Projectile Projectiles[2];

    int RoundNumber = 1;
    int RoundWins[2] = { 0, 0 };
    int TimeLeftTicks = RoundTicks;
    int IntroTicksLeft = IntroTicks;
    int RoundOverTicksLeft = 0;
    int LastRoundWinner = -1;
    int MatchWinner = -1;
    int ComboCount[2] = { 0, 0 };
    int ComboTimer[2] = { 0, 0 };
    int DamageDealt[2] = { 0, 0 };
    int LastHitX = 600;
    int LastHitY = 120;
    int HitFlashTicks = 0;
    int HitstopTicks = 0;
    bool bLastHitBlocked = false;
    std::uint64_t TotalTicks = 0;
    std::uint32_t RngState = 1;
    std::vector<Event> Events;

    int AiDecisionCooldown = 0;
    int AiIntentTicks = 0;
    int AiIntent = 0;
    int AiApproachDirection = 0;
    bool bAiFrozen = false;
    bool bAiInputOverride = false;
    Input AiInputOverride{};
};
}
