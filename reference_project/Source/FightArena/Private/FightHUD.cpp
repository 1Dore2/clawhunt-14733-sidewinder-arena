#include "FightHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "FightGameMode.h"
#include "FightPlayerController.h"

namespace
{
FString CoreString(const char* Text)
{
    return FString(ANSI_TO_TCHAR(Text));
}

FLinearColor A(const FLinearColor& Color, float Alpha)
{
    return FLinearColor(Color.R, Color.G, Color.B, Alpha);
}
}

void AFightHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !GEngine || !GetWorld())
    {
        return;
    }

    AFightGameMode* GameMode = Cast<AFightGameMode>(
        GetWorld()->GetAuthGameMode()
    );
    if (!GameMode)
    {
        return;
    }

    UFont* FontSmall = GEngine->GetSmallFont();
    UFont* FontMedium = GEngine->GetMediumFont();
    UFont* FontLarge = GEngine->GetLargeFont();
    const float ViewWidth = static_cast<float>(Canvas->SizeX);
    const float ViewHeight = static_cast<float>(Canvas->SizeY);
    const float Scale = FMath::Min(ViewWidth / 1280.0f, ViewHeight / 720.0f);
    const float OffsetX = (ViewWidth - 1280.0f * Scale) * 0.5f;
    const float OffsetY = (ViewHeight - 720.0f * Scale) * 0.5f;

    const FLinearColor Ink(0.018f, 0.025f, 0.055f, 1.0f);
    const FLinearColor Panel(0.035f, 0.055f, 0.11f, 0.94f);
    const FLinearColor Cream(0.96f, 0.93f, 0.83f, 1.0f);
    const FLinearColor Muted(0.56f, 0.64f, 0.76f, 1.0f);
    const FLinearColor Cyan(0.06f, 0.78f, 0.95f, 1.0f);
    const FLinearColor Magenta(1.0f, 0.22f, 0.55f, 1.0f);
    const FLinearColor Amber(1.0f, 0.63f, 0.16f, 1.0f);
    const FLinearColor Good(0.22f, 0.95f, 0.5f, 1.0f);
    const FLinearColor Bad(1.0f, 0.22f, 0.26f, 1.0f);

    auto Rect = [&](float X, float Y, float W, float H, const FLinearColor& Color)
    {
        if (W > 0.0f && H > 0.0f)
        {
            DrawRect(
                Color,
                OffsetX + X * Scale,
                OffsetY + Y * Scale,
                W * Scale,
                H * Scale);
        }
    };

    auto Line = [&](float X1, float Y1, float X2, float Y2, const FLinearColor& Color, float Thickness)
    {
        DrawLine(
            OffsetX + X1 * Scale,
            OffsetY + Y1 * Scale,
            OffsetX + X2 * Scale,
            OffsetY + Y2 * Scale,
            Color,
            Thickness * Scale);
    };

    auto Text = [&](const FString& Value, float X, float Y, float FontScale, const FLinearColor& Color, UFont* Font = nullptr)
    {
        DrawText(
            Value,
            Color,
            OffsetX + X * Scale,
            OffsetY + Y * Scale,
            Font ? Font : FontMedium,
            FontScale * Scale,
            false);
    };

    auto TextCentered = [&](const FString& Value, float CenterX, float Y, float FontScale, const FLinearColor& Color, UFont* Font = nullptr)
    {
        float TextWidth = 0.0f;
        float TextHeight = 0.0f;
        UFont* UseFont = Font ? Font : FontMedium;
        GetTextSize(Value, TextWidth, TextHeight, UseFont, FontScale * Scale);
        DrawText(
            Value,
            Color,
            OffsetX + CenterX * Scale - TextWidth * 0.5f,
            OffsetY + Y * Scale,
            UseFont,
            FontScale * Scale,
            false);
    };

    auto Border = [&](float X, float Y, float W, float H, const FLinearColor& Color, float Thickness)
    {
        Rect(X, Y, W, Thickness, Color);
        Rect(X, Y + H - Thickness, W, Thickness, Color);
        Rect(X, Y, Thickness, H, Color);
        Rect(X + W - Thickness, Y, Thickness, H, Color);
    };

    auto CharacterColor = [&](int32 Index) -> FLinearColor
    {
        switch (static_cast<FightCore::CharacterId>(Index))
        {
        case FightCore::CharacterId::Kaia: return Cyan;
        case FightCore::CharacterId::Riven: return Magenta;
        case FightCore::CharacterId::Brutus: return Amber;
        default: return Cream;
        }
    };

    auto CharacterAccent = [&](int32 Index) -> FLinearColor
    {
        switch (static_cast<FightCore::CharacterId>(Index))
        {
        case FightCore::CharacterId::Kaia: return FLinearColor(0.85f, 0.97f, 1.0f, 1.0f);
        case FightCore::CharacterId::Riven: return FLinearColor(1.0f, 0.9f, 0.58f, 1.0f);
        case FightCore::CharacterId::Brutus: return FLinearColor(1.0f, 0.92f, 0.7f, 1.0f);
        default: return Cream;
        }
    };

    auto DrawStage = [&](bool bWithShake)
    {
        const float ShakeX = bWithShake ? GameMode->GetShakeX() : 0.0f;
        const float ShakeY = bWithShake ? GameMode->GetShakeY() : 0.0f;
        for (int32 Band = 0; Band < 12; ++Band)
        {
            const float T = static_cast<float>(Band) / 11.0f;
            const FLinearColor Top(0.025f, 0.035f, 0.115f, 1.0f);
            const FLinearColor Bottom(0.22f, 0.075f, 0.26f, 1.0f);
            const FLinearColor Color(
                FMath::Lerp(Top.R, Bottom.R, T),
                FMath::Lerp(Top.G, Bottom.G, T),
                FMath::Lerp(Top.B, Bottom.B, T),
                1.0f);
            Rect(0.0f, Band * 48.0f, 1280.0f, 50.0f, Color);
        }

        // Twinkling star field.
        static const int32 StarSeeds[] = { 91, 37, 143, 61, 208, 119, 57, 173, 233, 81, 19, 164, 122, 249, 67, 199 };
        const float StageTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
        for (int32 S = 0; S < 16; ++S)
        {
            const float SX = 36.0f + static_cast<float>(S) * 78.0f + ShakeX * 0.1f;
            const float SY = 26.0f + static_cast<float>(StarSeeds[S] % 150) + ShakeY * 0.1f;
            const float Twinkle = 0.22f + 0.22f * FMath::Sin(StageTime * (1.4f + static_cast<float>(S % 5) * 0.37f) + static_cast<float>(S) * 1.3f);
            Rect(SX, SY, 2.0f, 2.0f, FLinearColor(0.85f, 0.92f, 1.0f, Twinkle));
        }

        // Stylized moon made of stacked rectangles.
        Rect(1045.0f + ShakeX * 0.25f, 92.0f + ShakeY * 0.25f, 92.0f, 92.0f, FLinearColor(0.98f, 0.85f, 0.55f, 0.16f));
        Rect(1025.0f + ShakeX * 0.25f, 112.0f + ShakeY * 0.25f, 132.0f, 52.0f, FLinearColor(0.98f, 0.85f, 0.55f, 0.16f));
        Rect(1057.0f + ShakeX * 0.25f, 104.0f, 68.0f, 68.0f, FLinearColor(0.99f, 0.86f, 0.56f, 0.78f));
        Rect(1067.0f + ShakeX * 0.25f, 114.0f, 48.0f, 48.0f, FLinearColor(1.0f, 0.92f, 0.66f, 0.95f));

        static const int32 Skyline[] = {
            88, 132, 74, 160, 96, 188, 110, 146, 82, 170, 122, 92, 150, 104, 176, 90
        };
        for (int32 Building = 0; Building < 16; ++Building)
        {
            const float X = 40.0f + Building * 78.0f + ShakeX * 0.45f;
            const float H = static_cast<float>(Skyline[Building]);
            const float Y = 556.0f - H;
            const FLinearColor BodyColor = Building % 2 == 0
                ? FLinearColor(0.035f, 0.06f, 0.13f, 0.92f)
                : FLinearColor(0.06f, 0.045f, 0.14f, 0.92f);
            Rect(X, Y, 62.0f, H, BodyColor);
            Rect(X, Y, 62.0f, 4.0f, FLinearColor(0.16f, 0.32f, 0.48f, 0.5f));
            for (int32 Row = 0; Row < 7; ++Row)
            {
                for (int32 Col = 0; Col < 3; ++Col)
                {
                    if (((Building * 7 + Row * 3 + Col * 5) % 4) != 0)
                    {
                        const bool bWarm = ((Building + Row + Col) % 5) == 0;
                        Rect(
                            X + 8.0f + Col * 17.0f,
                            Y + 16.0f + Row * 19.0f,
                            8.0f,
                            10.0f,
                            bWarm ? FLinearColor(1.0f, 0.63f, 0.25f, 0.55f)
                                  : FLinearColor(0.16f, 0.55f, 0.8f, 0.38f));
                    }
                }
            }
        }

        // Arena floor and perspective grid.
        Rect(0.0f, 556.0f, 1280.0f, 164.0f, FLinearColor(0.025f, 0.035f, 0.065f, 1.0f));
        Rect(0.0f, 556.0f, 1280.0f, 5.0f, FLinearColor(0.34f, 0.72f, 0.96f, 0.72f));
        Rect(0.0f, 561.0f, 1280.0f, 2.0f, FLinearColor(1.0f, 0.33f, 0.63f, 0.65f));
        for (int32 LineIndex = 0; LineIndex < 12; ++LineIndex)
        {
            const float X = 80.0f + LineIndex * 102.0f + ShakeX * 0.5f;
            Line(X, 564.0f, 640.0f + (X - 640.0f) * 1.7f, 720.0f, FLinearColor(0.12f, 0.25f, 0.4f, 0.3f), 1.0f);
        }
        Rect(0.0f, 640.0f, 1280.0f, 1.0f, FLinearColor(0.18f, 0.42f, 0.64f, 0.28f));
        Rect(0.0f, 686.0f, 1280.0f, 1.0f, FLinearColor(0.18f, 0.42f, 0.64f, 0.28f));
    };

    auto DrawArm = [&](float StartX, float StartY, float EndX, float EndY, float Thickness, const FLinearColor& Color)
    {
        const int32 Steps = 4;
        for (int32 Step = 0; Step < Steps; ++Step)
        {
            const float T = static_cast<float>(Step) / static_cast<float>(Steps - 1);
            const float X = FMath::Lerp(StartX, EndX, T);
            const float Y = FMath::Lerp(StartY, EndY, T);
            Rect(X - Thickness * 0.5f, Y - Thickness * 0.5f, Thickness, Thickness, Color);
        }
    };

    auto DrawProjectile = [&](const FightCore::Projectile& Projectile)
    {
        if (!Projectile.Active)
        {
            return;
        }
        const float CenterX = 640.0f + (static_cast<float>(Projectile.X) - 600.0f) * 0.8f + GameMode->GetShakeX();
        const float CenterY = 560.0f - static_cast<float>(Projectile.Y) * 0.8f + GameMode->GetShakeY();
        const float Core = static_cast<float>(Projectile.Radius) * 0.8f;
        Rect(CenterX - Core * 1.6f, CenterY - Core * 0.7f, Core * 3.2f, Core * 1.4f, FLinearColor(1.0f, 0.35f, 0.12f, 0.18f));
        Rect(CenterX - Core, CenterY - Core, Core * 2.0f, Core * 2.0f, FLinearColor(1.0f, 0.48f, 0.12f, 0.55f));
        Rect(CenterX - Core * 0.62f, CenterY - Core * 0.62f, Core * 1.24f, Core * 1.24f, FLinearColor(1.0f, 0.92f, 0.52f, 0.95f));
        Rect(CenterX - Core * 0.25f, CenterY - Core * 0.25f, Core * 0.5f, Core * 0.5f, FLinearColor(1.0f, 1.0f, 0.92f, 1.0f));
    };

    auto DrawFighter = [&](int32 Index)
    {
        const FightCore::Fighter& Fighter = GameMode->GetSimulation().GetFighter(Index);
        const FightCore::CharacterDef& Def = GameMode->GetSimulation().GetCharacterFor(Index);
        const FLinearColor Main = CharacterColor(static_cast<int32>(Fighter.Character));
        const FLinearColor Accent = CharacterAccent(static_cast<int32>(Fighter.Character));
        const float BW = static_cast<float>(Def.BodyWidth) * 0.8f;
        const float BH = static_cast<float>(Def.BodyHeight) * 0.8f;
        const float CenterX = 640.0f + (static_cast<float>(Fighter.X) - 600.0f) * 0.8f + GameMode->GetShakeX();
        const float FeetY = 560.0f - static_cast<float>(Fighter.Y) * 0.8f + GameMode->GetShakeY();
        const float Dir = static_cast<float>(Fighter.Facing);
        const float FloorY = 560.0f;

        // Ground shadow.
        const float ShadowScale = FMath::Clamp(1.0f - static_cast<float>(Fighter.Y) / 700.0f, 0.35f, 1.0f);
        Rect(CenterX - BW * 0.55f * ShadowScale, FloorY - 5.0f, BW * 1.1f * ShadowScale, 8.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.36f));
        Rect(CenterX - BW * 0.38f * ShadowScale, FloorY - 8.0f, BW * 0.76f * ShadowScale, 14.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.25f));

        if (Fighter.State == FightCore::ActorState::KO || Fighter.State == FightCore::ActorState::Knockdown)
        {
            const float LieY = FloorY - BH * 0.25f;
            Rect(CenterX - BH * 0.45f, LieY, BH * 0.9f, BH * 0.22f, A(Main, 0.95f));
            Rect(CenterX + Dir * BH * 0.34f - 16.0f, LieY - 12.0f, 32.0f, 32.0f, A(Accent, 0.95f));
            Rect(CenterX - BH * 0.46f, LieY - 3.0f, BH * 0.92f, BH * 0.28f, A(Ink, 0.45f));
            return;
        }

        float Lean = 0.0f;
        float Crouch = 0.0f;
        bool bBlockPose = Fighter.Guarding || Fighter.State == FightCore::ActorState::Blockstun;
        if (bBlockPose)
        {
            Crouch = 20.0f;
        }
        if (Fighter.State == FightCore::ActorState::Hitstun)
        {
            Lean = -Dir * 15.0f;
            Crouch = 6.0f;
        }
        const float ActorTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
        const float BobOffset = (Fighter.State == FightCore::ActorState::Neutral && Fighter.Y == 0 && Fighter.VX == 0)
            ? FMath::Sin(ActorTime * 5.2f + static_cast<float>(Index) * 1.7f) * 1.8f : 0.0f;
        const float BaseY = FeetY + Crouch + BobOffset;
        const float TorsoBottom = BaseY - BH * 0.4f;
        const float TorsoTop = BaseY - BH * 0.78f;
        const float HeadSize = FMath::Clamp(BW * 0.44f, 26.0f, 38.0f);
        const float HeadX = CenterX - HeadSize * 0.5f + Lean + Dir * 4.0f;
        const float HeadY = BaseY - BH * 0.99f;
        const bool bAirborne = Fighter.IsAirborne();

        bool bActiveAttack = false;
        float AttackExtension = 0.0f;
        float AttackHeight = 0.0f;
        FightCore::MoveId AttackMove = FightCore::MoveId::None;
        if (Fighter.State == FightCore::ActorState::Attacking)
        {
            AttackMove = Fighter.CurrentMove;
            const FightCore::MoveData& Move = Def.GetMove(AttackMove);
            bActiveAttack =
                Fighter.MoveFrame >= Move.Startup &&
                Fighter.MoveFrame < Move.Startup + Move.Active;
            const float StartupT = Move.Startup > 0
                ? FMath::Clamp(static_cast<float>(Fighter.MoveFrame) / static_cast<float>(Move.Startup), 0.0f, 1.0f)
                : 1.0f;
            const float ActiveT = Move.Active > 0
                ? FMath::Clamp(static_cast<float>(Fighter.MoveFrame - Move.Startup) / static_cast<float>(Move.Active), 0.0f, 1.0f)
                : 0.0f;
            if (bActiveAttack)
            {
                switch (AttackMove)
                {
                case FightCore::MoveId::Light: AttackExtension = 30.0f + ActiveT * 30.0f; AttackHeight = -0.05f; break;
                case FightCore::MoveId::Heavy: AttackExtension = 40.0f + ActiveT * 60.0f; AttackHeight = -0.02f; break;
                case FightCore::MoveId::Aerial: AttackExtension = 40.0f + ActiveT * 50.0f; AttackHeight = 0.34f; break;
                case FightCore::MoveId::Throw: AttackExtension = 30.0f + ActiveT * 20.0f; AttackHeight = 0.04f; break;
                case FightCore::MoveId::Special: AttackExtension = 46.0f + ActiveT * 58.0f; AttackHeight = 0.10f; break;
                default: break;
                }
            }
            else
            {
                AttackExtension = 18.0f * StartupT;
            }
        }

        const float LegTop = TorsoBottom;
        const float LegBottom = BaseY;
        const float LegWidth = FMath::Clamp(BW * 0.18f, 10.0f, 18.0f);
        const float WalkCycle = (Fighter.State == FightCore::ActorState::Neutral && Fighter.Y == 0 && Fighter.VX != 0)
            ? FMath::Sin(ActorTime * 16.0f) : 0.0f;
        const float LegOffset = (bAirborne ? BW * 0.14f : BW * 0.2f) + WalkCycle * 5.0f;
        const float LegKick = bActiveAttack && (AttackMove == FightCore::MoveId::Heavy || AttackMove == FightCore::MoveId::Aerial)
            ? AttackExtension * 0.55f
            : 0.0f;
        if (bAirborne)
        {
            Rect(CenterX - LegOffset - LegWidth * 0.5f, LegTop + 8.0f, LegWidth, (LegBottom - LegTop) * 0.62f, A(Ink, 0.9f));
            Rect(CenterX + LegOffset - LegWidth * 0.5f, LegTop + 4.0f, LegWidth, (LegBottom - LegTop) * 0.55f, A(Main, 0.9f));
        }
        else
        {
            Rect(CenterX - LegOffset - LegWidth * 0.5f, LegTop, LegWidth, LegBottom - LegTop, A(Ink, 0.92f));
            Rect(CenterX + LegOffset - LegWidth * 0.5f, LegTop, LegWidth, LegBottom - LegTop, A(Main, 0.92f));
            if (LegKick > 0.0f)
            {
                const float KickY = LegTop + 8.0f + AttackHeight * 20.0f;
                DrawArm(CenterX + Dir * BW * 0.16f, KickY, CenterX + Dir * (BW * 0.25f + LegKick), KickY, LegWidth + 2.0f, Main);
            }
        }

        // Back arm.
        const float ShoulderY = BaseY - BH * 0.67f;
        if (Fighter.State == FightCore::ActorState::Hitstun)
        {
            DrawArm(CenterX - Dir * BW * 0.26f, ShoulderY, CenterX - Dir * BW * 0.62f, ShoulderY - 28.0f, 11.0f, A(Accent, 0.9f));
        }
        else
        {
            DrawArm(CenterX - Dir * BW * 0.25f, ShoulderY, CenterX - Dir * BW * 0.42f, ShoulderY + BH * 0.22f, 11.0f, A(Ink, 0.95f));
        }

        // Torso and belt.
        Rect(CenterX - BW * 0.34f + Lean, TorsoTop, BW * 0.68f, TorsoBottom - TorsoTop, A(Main, 0.97f));
        Rect(CenterX - BW * 0.38f + Lean, TorsoTop + 6.0f, BW * 0.76f, 8.0f, A(Accent, 0.96f));
        Rect(CenterX - BW * 0.28f + Lean, TorsoBottom - 8.0f, BW * 0.56f, 8.0f, A(Ink, 0.85f));
        Rect(CenterX - BW * 0.09f + Lean, TorsoTop + 14.0f, BW * 0.18f, 8.0f, A(Accent, 0.8f));

        // Head.
        Rect(HeadX, HeadY, HeadSize, HeadSize, A(Accent, 0.98f));
        Rect(HeadX + 4.0f, HeadY + 4.0f, HeadSize - 8.0f, HeadSize - 8.0f, A(Main, 0.52f));
        Rect(
            HeadX + (Dir > 0.0f ? HeadSize - 11.0f : 5.0f),
            HeadY + HeadSize * 0.34f,
            7.0f,
            5.0f,
            Ink);
        if (Fighter.State == FightCore::ActorState::Hitstun)
        {
            Rect(HeadX - 4.0f, HeadY - 4.0f, HeadSize + 8.0f, 4.0f, A(Bad, 0.8f));
        }

        // Front arm / guard shield / attack limb.
        if (bBlockPose)
        {
            const float ShieldX = CenterX + Dir * BW * 0.34f;
            Rect(ShieldX - 9.0f, BaseY - BH * 0.84f, 18.0f, BH * 0.56f, A(Accent, 0.85f));
            Rect(ShieldX - 4.0f, BaseY - BH * 0.78f, 8.0f, BH * 0.44f, A(Cyan, 0.65f));
            Rect(ShieldX - 24.0f, BaseY - BH * 0.62f, 48.0f, 18.0f, A(Cyan, 0.26f));
        }
        else if (AttackExtension > 0.0f)
        {
            const float StartX = CenterX + Dir * BW * 0.27f;
            const float EndX = StartX + Dir * AttackExtension;
            const float EndY = ShoulderY + AttackHeight * 36.0f;
            DrawArm(StartX, ShoulderY, EndX, EndY, AttackMove == FightCore::MoveId::Heavy ? 15.0f : 12.0f, Accent);
            if (bActiveAttack)
            {
                const float SlashLength = AttackMove == FightCore::MoveId::Heavy ? 54.0f : 34.0f;
                const FLinearColor EffectColor = AttackMove == FightCore::MoveId::Special
                    ? FLinearColor(1.0f, 0.7f, 0.18f, 0.9f)
                    : A(Accent, 0.82f);
                Rect(
                    CenterX + Dir * (BW * 0.35f + AttackExtension * 0.55f) - SlashLength * 0.5f,
                    EndY - 5.0f,
                    SlashLength,
                    7.0f,
                    EffectColor);
            }
        }
        else
        {
            DrawArm(
                CenterX + Dir * BW * 0.25f,
                ShoulderY,
                CenterX + Dir * BW * 0.42f,
                ShoulderY + BH * 0.22f,
                11.0f,
                A(Accent, 0.94f));
        }

        // Per-character weapon / silhouette accent.
        const float HandFrontX = CenterX + Dir * BW * 0.40f;
        const float HandY = ShoulderY + BH * 0.16f;
        if (Fighter.Character == FightCore::CharacterId::Kaia)
        {
            DrawArm(CenterX - Dir * BW * 0.10f, ShoulderY + BH * 0.30f, HandFrontX + Dir * 30.0f, HandY - BH * 0.24f, 4.0f, A(Cyan, 0.9f));
            Rect(HandFrontX + Dir * 30.0f - 5.0f, HandY - BH * 0.24f - 5.0f, 10.0f, 10.0f, FLinearColor(0.55f, 0.95f, 1.0f, 0.95f));
        }
        else if (Fighter.Character == FightCore::CharacterId::Riven)
        {
            DrawArm(HandFrontX, HandY, HandFrontX + Dir * 20.0f, HandY - 26.0f, 4.0f, A(Accent, 0.95f));
            DrawArm(CenterX - Dir * BW * 0.30f, ShoulderY + 8.0f, CenterX - Dir * BW * 0.55f, ShoulderY - 18.0f, 3.5f, A(Accent, 0.9f));
        }
        else
        {
            Rect(HandFrontX - 12.0f, HandY - 10.0f, 24.0f, 20.0f, A(Ink, 0.96f));
            Rect(HandFrontX - 9.0f, HandY - 7.0f, 18.0f, 6.0f, A(Accent, 0.85f));
            Rect(CenterX - Dir * BW * 0.30f - 10.0f, ShoulderY - 12.0f, 20.0f, 20.0f, A(Ink, 0.96f));
        }

        // Hit flash (first ticks of hitstun).
        if (Fighter.State == FightCore::ActorState::Hitstun && Fighter.StateTimer < 6)
        {
            Rect(CenterX - BW * 0.45f, TorsoTop - 8.0f, BW * 0.9f, BH * 0.98f, FLinearColor(1.0f, 1.0f, 1.0f, 0.35f));
        }

        if (bActiveAttack && AttackMove == FightCore::MoveId::Special)
        {
            Rect(CenterX - BW * 0.8f, TorsoTop - 12.0f, BW * 1.6f, BH * 0.86f, FLinearColor(1.0f, 0.55f, 0.12f, 0.16f));
            Rect(CenterX - BW * 0.56f, TorsoTop + 4.0f, BW * 1.12f, BH * 0.66f, FLinearColor(1.0f, 0.74f, 0.26f, 0.18f));
        }

        if (Fighter.InvulnerableTicks > 0 && (Fighter.InvulnerableTicks / 3) % 2 == 0)
        {
            Rect(CenterX - BW * 0.45f, TorsoTop - 8.0f, BW * 0.9f, BH * 1.08f, A(Cream, 0.18f));
        }
    };

    auto DrawHitEffect = [&]()
    {
        const FightCore::Simulation& Sim = GameMode->GetSimulation();
        if (Sim.GetHitFlashTicks() <= 0)
        {
            return;
        }
        const float Age = 7.0f - static_cast<float>(Sim.GetHitFlashTicks());
        const float X = 640.0f + (static_cast<float>(Sim.GetLastHitX()) - 600.0f) * 0.8f;
        const float Y = 560.0f - static_cast<float>(Sim.GetLastHitY()) * 0.8f;
        const float Length = 18.0f + Age * 5.0f;
        const float Thickness = 5.0f - Age * 0.45f;
        const FLinearColor FlashColor = A(Amber, FMath::Clamp(1.0f - Age * 0.1f, 0.25f, 1.0f));
        Rect(X - Length, Y - Thickness * 0.5f, Length * 2.0f, Thickness, FlashColor);
        Rect(X - Thickness * 0.5f, Y - Length, Thickness, Length * 2.0f, FlashColor);
        Rect(X - Length * 0.62f, Y - Length * 0.62f, Length * 0.3f, Length * 0.3f, A(Cream, 0.8f));
        Rect(X + Length * 0.32f, Y - Length * 0.62f, Length * 0.3f, Length * 0.3f, A(Cream, 0.8f));
        Rect(X - Length * 0.62f, Y + Length * 0.32f, Length * 0.3f, Length * 0.3f, A(Cream, 0.8f));
        Rect(X + Length * 0.32f, Y + Length * 0.32f, Length * 0.3f, Length * 0.3f, A(Cream, 0.8f));
    };

    auto DrawPortrait = [&](int32 CharacterIndex, float CenterX, float CenterY, float Size)
    {
        const FightCore::CharacterDef& Def = FightCore::Simulation::GetCharacter(
            static_cast<FightCore::CharacterId>(CharacterIndex));
        const FLinearColor Main = CharacterColor(CharacterIndex);
        const FLinearColor Accent = CharacterAccent(CharacterIndex);
        const float Head = Size * 0.28f;
        Rect(CenterX - Size * 0.27f, CenterY - Size * 0.02f, Size * 0.54f, Size * 0.54f, A(Main, 0.95f));
        Rect(CenterX - Size * 0.32f, CenterY + 8.0f, Size * 0.64f, 8.0f, A(Accent, 0.95f));
        Rect(CenterX - Head * 0.5f, CenterY - Size * 0.3f, Head, Head, A(Accent, 0.98f));
        Rect(CenterX - Head * 0.36f, CenterY - Size * 0.25f, Head * 0.72f, Head * 0.72f, A(Main, 0.55f));
        Rect(CenterX + Head * 0.12f, CenterY - Size * 0.18f, 5.0f, 5.0f, Ink);
        Rect(CenterX - Size * 0.44f, CenterY - Size * 0.02f, Size * 0.12f, Size * 0.42f, A(Ink, 0.94f));
        Rect(CenterX + Size * 0.32f, CenterY - Size * 0.02f, Size * 0.12f, Size * 0.42f, A(Main, 0.94f));
        Rect(CenterX - Size * 0.22f, CenterY + Size * 0.46f, Size * 0.16f, Size * 0.3f, A(Ink, 0.92f));
        Rect(CenterX + Size * 0.06f, CenterY + Size * 0.46f, Size * 0.16f, Size * 0.3f, A(Main, 0.92f));
        Rect(CenterX - 42.0f, CenterY + Size * 0.77f, 84.0f, 5.0f, A(Main, 0.8f));
    };

    auto DrawCard = [&](int32 CharacterIndex, float X, float Y, float W, float H, bool bP1, bool bP2)
    {
        const FightCore::CharacterDef& Def = FightCore::Simulation::GetCharacter(
            static_cast<FightCore::CharacterId>(CharacterIndex));
        const FLinearColor Main = CharacterColor(CharacterIndex);
        const FLinearColor Accent = CharacterAccent(CharacterIndex);
        Rect(X, Y, W, H, A(Panel, 0.96f));
        Border(X, Y, W, H, FLinearColor(0.2f, 0.29f, 0.42f, 0.9f), 2.0f);
        Rect(X, Y, W, 10.0f, Main);
        DrawPortrait(CharacterIndex, X + W * 0.5f, Y + 152.0f, 120.0f);
        TextCentered(CoreString(Def.Name), X + W * 0.5f, Y + 252.0f, 1.4f, Accent, FontLarge);
        TextCentered(CoreString(Def.Archetype), X + W * 0.5f, Y + 292.0f, 0.9f, Muted, FontSmall);
        TextCentered(
            FString::Printf(TEXT("HP %d  WALK %d  JUMP %d"), Def.MaxHealth, Def.WalkSpeed, Def.JumpSpeed),
            X + W * 0.5f,
            Y + 320.0f,
            0.82f,
            Cream,
            FontSmall);
        TextCentered(
            FString::Printf(TEXT("SPECIAL  %s  [L]"), ANSI_TO_TCHAR(Def.SpecialName)),
            X + W * 0.5f,
            Y + 342.0f,
            0.78f,
            Main,
            FontSmall);
        if (bP1)
        {
            Rect(X + 10.0f, Y + 12.0f, 58.0f, 24.0f, A(Cyan, 0.94f));
            TextCentered(TEXT("P1"), X + 39.0f, Y + 14.0f, 0.85f, Ink, FontSmall);
        }
        if (bP2)
        {
            Rect(X + W - 68.0f, Y + 12.0f, 58.0f, 24.0f, A(Magenta, 0.94f));
            TextCentered(TEXT("AI"), X + W - 39.0f, Y + 14.0f, 0.85f, Ink, FontSmall);
        }
        if (bP1 || bP2)
        {
            Border(X - 4.0f, Y - 4.0f, W + 8.0f, H + 8.0f, bP1 ? Cyan : Magenta, 3.0f);
        }
    };

    const FightApp::Screen Screen = GameMode->GetScreen();

    if (Screen == FightApp::Screen::Title)
    {
        DrawStage(false);
        Rect(0.0f, 0.0f, 1280.0f, 720.0f, FLinearColor(0.005f, 0.01f, 0.03f, 0.56f));
        const float Time = GetWorld()->GetTimeSeconds();
        const float Pulse = 0.5f + 0.5f * FMath::Sin(Time * 2.4f);
        Rect(180.0f, 112.0f, 920.0f, 6.0f, A(Cyan, 0.4f + Pulse * 0.45f));
        TextCentered(TEXT("SIDEWINDER ARENA"), 640.0f, 145.0f, 2.5f, Cream, FontLarge);
        TextCentered(TEXT("A DETERMINISTIC SIDE-VIEW FIGHTING GAME"), 640.0f, 220.0f, 1.0f, Cyan, FontMedium);
        TextCentered(TEXT("UNREAL ENGINE 5.3  /  REFERENCE BUILD  /  3 FIGHTERS  /  60 HZ SIMULATION"), 640.0f, 252.0f, 0.82f, Muted, FontSmall);

        Rect(300.0f, 330.0f, 680.0f, 182.0f, A(Ink, 0.72f));
        Border(300.0f, 330.0f, 680.0f, 182.0f, FLinearColor(0.22f, 0.35f, 0.52f, 0.85f), 2.0f);
        Text(TEXT("MOVE"), 336.0f, 348.0f, 0.9f, Amber, FontSmall);
        Text(TEXT("A / D or Arrows   Walk          W / Up   Jump"), 336.0f, 378.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("J  Light        K  Heavy        J in air  Aerial"), 336.0f, 404.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("S / Down  Guard      U  Throw      L  Special (50 meter)"), 336.0f, 430.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("Light hit -> Heavy cancels for combos. Guard drains on block and breaks at zero."), 336.0f, 470.0f, 0.76f, Muted, FontSmall);

        TextCentered(TEXT("PRESS ENTER / SPACE TO BEGIN"), 640.0f, 566.0f, 1.35f + Pulse * 0.12f, Cream, FontMedium);
        TextCentered(TEXT("Esc: back     F1: not used     Build 1.0.0"), 640.0f, 650.0f, 0.78f, Muted, FontSmall);
        return;
    }

    if (Screen == FightApp::Screen::CharacterSelect)
    {
        DrawStage(false);
        Rect(0.0f, 0.0f, 1280.0f, 720.0f, FLinearColor(0.005f, 0.01f, 0.03f, 0.58f));
        TextCentered(TEXT("CHOOSE YOUR FIGHTER"), 640.0f, 42.0f, 1.9f, Cream, FontLarge);
        TextCentered(TEXT("P1: A / D     AI RIVAL: Q / E     DIFFICULTY: 1 ROOKIE   2 FIGHTER   3 MASTER"), 640.0f, 98.0f, 0.9f, Muted, FontSmall);
        DrawCard(0, 110.0f, 146.0f, 300.0f, 390.0f, GameMode->GetSelectedP1() == 0, GameMode->GetSelectedP2() == 0);
        DrawCard(1, 490.0f, 146.0f, 300.0f, 390.0f, GameMode->GetSelectedP1() == 1, GameMode->GetSelectedP2() == 1);
        DrawCard(2, 870.0f, 146.0f, 300.0f, 390.0f, GameMode->GetSelectedP1() == 2, GameMode->GetSelectedP2() == 2);

        Rect(400.0f, 566.0f, 480.0f, 62.0f, A(Panel, 0.94f));
        Border(400.0f, 566.0f, 480.0f, 62.0f, FLinearColor(0.22f, 0.35f, 0.52f, 0.9f), 2.0f);
        TextCentered(
            FString::Printf(
                TEXT("AI DIFFICULTY: %s"),
                ANSI_TO_TCHAR(FightCore::Simulation::DifficultyName(GameMode->GetSelectedDifficulty()))),
            640.0f,
            576.0f,
            1.1f,
            Amber,
            FontMedium);
        TextCentered(TEXT("ENTER: START MATCH     ESC: TITLE"), 640.0f, 650.0f, 1.05f, Cream, FontMedium);
        TextCentered(TEXT("Each fighter has Light, Heavy, Aerial, Guard, Throw and a unique Special."), 640.0f, 688.0f, 0.78f, Muted, FontSmall);
        return;
    }

    const FightCore::Simulation& Sim = GameMode->GetSimulation();
    DrawStage(true);
    DrawProjectile(Sim.GetProjectile(0));
    DrawProjectile(Sim.GetProjectile(1));
    DrawFighter(0);
    DrawFighter(1);
    DrawHitEffect();

    // Top HUD: health, guard, names, timer, round pips.
    const FightCore::Fighter& P1 = Sim.GetFighter(0);
    const FightCore::Fighter& P2 = Sim.GetFighter(1);
    const FightCore::CharacterDef& C1 = Sim.GetCharacterFor(0);
    const FightCore::CharacterDef& C2 = Sim.GetCharacterFor(1);
    const FLinearColor P1Color = CharacterColor(static_cast<int32>(P1.Character));
    const FLinearColor P2Color = CharacterColor(static_cast<int32>(P2.Character));

    Rect(58.0f, 48.0f, 520.0f, 28.0f, A(Ink, 0.84f));
    Border(58.0f, 48.0f, 520.0f, 28.0f, FLinearColor(0.35f, 0.46f, 0.62f, 0.9f), 2.0f);
    const float P1HealthRatio = FMath::Clamp(static_cast<float>(P1.Health) / FMath::Max(1, P1.MaxHealth), 0.0f, 1.0f);
    Rect(62.0f, 52.0f, 512.0f * P1HealthRatio, 20.0f, P1Color);
    Rect(62.0f, 52.0f, 512.0f * P1HealthRatio, 5.0f, A(Cream, 0.36f));
    for (int32 Tick = 1; Tick < 5; ++Tick)
    {
        Rect(58.0f + 520.0f * Tick / 5.0f, 48.0f, 1.0f, 28.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.45f));
    }
    Rect(58.0f, 81.0f, 300.0f, 6.0f, A(Ink, 0.76f));
    Rect(58.0f, 81.0f, 300.0f * FMath::Clamp(P1.GuardMeter / 100.0f, 0.0f, 1.0f), 6.0f, Cyan);
    Text(CoreString(C1.Name), 58.0f, 20.0f, 1.2f, P1Color, FontMedium);
    Text(FString::Printf(TEXT("HP %d/%d   GUARD %d"), P1.Health, P1.MaxHealth, P1.GuardMeter), 160.0f, 86.0f, 0.7f, Muted, FontSmall);

    Rect(702.0f, 48.0f, 520.0f, 28.0f, A(Ink, 0.84f));
    Border(702.0f, 48.0f, 520.0f, 28.0f, FLinearColor(0.35f, 0.46f, 0.62f, 0.9f), 2.0f);
    const float P2HealthRatio = FMath::Clamp(static_cast<float>(P2.Health) / FMath::Max(1, P2.MaxHealth), 0.0f, 1.0f);
    Rect(706.0f + 512.0f * (1.0f - P2HealthRatio), 52.0f, 512.0f * P2HealthRatio, 20.0f, P2Color);
    Rect(706.0f + 512.0f * (1.0f - P2HealthRatio), 52.0f, 512.0f * P2HealthRatio, 5.0f, A(Cream, 0.36f));
    for (int32 Tick = 1; Tick < 5; ++Tick)
    {
        Rect(702.0f + 520.0f * Tick / 5.0f, 48.0f, 1.0f, 28.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.45f));
    }
    Rect(922.0f, 81.0f, 300.0f, 6.0f, A(Ink, 0.76f));
    Rect(922.0f + 300.0f * (1.0f - FMath::Clamp(P2.GuardMeter / 100.0f, 0.0f, 1.0f)), 81.0f, 300.0f * FMath::Clamp(P2.GuardMeter / 100.0f, 0.0f, 1.0f), 6.0f, Magenta);
    TextCentered(CoreString(C2.Name), 1198.0f, 20.0f, 1.2f, P2Color, FontMedium);
    TextCentered(FString::Printf(TEXT("HP %d/%d   GUARD %d"), P2.Health, P2.MaxHealth, P2.GuardMeter), 1120.0f, 86.0f, 0.7f, Muted, FontSmall);

    Rect(600.0f, 34.0f, 80.0f, 66.0f, A(Panel, 0.94f));
    Border(600.0f, 34.0f, 80.0f, 66.0f, FLinearColor(0.35f, 0.46f, 0.62f, 0.9f), 2.0f);
    const int32 SecondsLeft = FMath::Max(0, (Sim.GetTimeLeftTicks() + 59) / 60);
    TextCentered(FString::Printf(TEXT("%02d"), SecondsLeft), 640.0f, 37.0f, 2.0f, SecondsLeft <= 10 ? Bad : Cream, FontLarge);
    TextCentered(FString::Printf(TEXT("ROUND %d"), Sim.GetRoundNumber()), 640.0f, 104.0f, 0.8f, Muted, FontSmall);

    for (int32 Win = 0; Win < 2; ++Win)
    {
        if (Win < Sim.GetRoundWins(0))
        {
            Rect(548.0f + Win * 18.0f, 74.0f, 12.0f, 12.0f, P1Color);
        }
        if (Win < Sim.GetRoundWins(1))
        {
            Rect(702.0f + Win * 18.0f, 74.0f, 12.0f, 12.0f, P2Color);
        }
    }

    // Meter bars.
    auto DrawMeter = [&](float X, float Y, float W, float Meter, bool bRightToLeft, const FLinearColor& Color)
    {
        Rect(X, Y, W, 12.0f, A(Ink, 0.8f));
        Border(X, Y, W, 12.0f, FLinearColor(0.2f, 0.3f, 0.46f, 0.9f), 1.0f);
        const float Ratio = FMath::Clamp(Meter / 100.0f, 0.0f, 1.0f);
        const float Fill = (W - 4.0f) * Ratio;
        Rect(bRightToLeft ? X + 2.0f + (W - 4.0f) - Fill : X + 2.0f, Y + 2.0f, Fill, 8.0f, Meter >= 50.0f ? Color : Muted);
        Rect(X, Y, W, 3.0f, A(Cream, Meter >= 50.0f ? 0.35f : 0.12f));
    };
    DrawMeter(70.0f, 676.0f, 360.0f, static_cast<float>(P1.Meter), false, Cyan);
    DrawMeter(850.0f, 676.0f, 360.0f, static_cast<float>(P2.Meter), true, Magenta);
    Text(FString::Printf(TEXT("SPECIAL %d/100  [L]"), P1.Meter), 70.0f, 650.0f, 0.78f, P1.Meter >= 50 ? Cyan : Muted, FontSmall);
    TextCentered(FString::Printf(TEXT("SPECIAL %d/100  [L]"), P2.Meter), 1030.0f, 690.0f, 0.72f, P2.Meter >= 50 ? Magenta : Muted, FontSmall);
    Text(TEXT("A/D MOVE   W JUMP   S GUARD   J LIGHT   K HEAVY   U THROW   L SPECIAL"), 640.0f, 705.0f, 0.62f, Muted, FontSmall);

    // Combo counters.
    if (Sim.GetComboTimer(0) > 0 && Sim.GetComboCount(0) >= 2)
    {
        Text(
            FString::Printf(TEXT("%d HIT COMBO"), Sim.GetComboCount(0)),
            70.0f,
            126.0f,
            1.45f,
            P1Color,
            FontMedium);
    }
    if (Sim.GetComboTimer(1) > 0 && Sim.GetComboCount(1) >= 2)
    {
        TextCentered(
            FString::Printf(TEXT("%d HIT COMBO"), Sim.GetComboCount(1)),
            1210.0f,
            126.0f,
            1.45f,
            P2Color,
            FontMedium);
    }

    if (Sim.GetPhase() == FightCore::MatchPhase::RoundIntro)
    {
        Rect(0.0f, 280.0f, 1280.0f, 128.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.45f));
        TextCentered(
            FString::Printf(TEXT("ROUND %d"), Sim.GetRoundNumber()),
            640.0f,
            302.0f,
            2.3f,
            Cream,
            FontLarge);
        TextCentered(TEXT("READY"), 640.0f, 360.0f, 1.15f, Amber, FontMedium);
    }
    else if (Sim.GetPhase() == FightCore::MatchPhase::RoundOver &&
             Sim.GetRoundOverTicksLeft() > 0)
    {
        Rect(0.0f, 278.0f, 1280.0f, 140.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.52f));
        const bool bKO = P1.Health <= 0 || P2.Health <= 0;
        TextCentered(bKO ? TEXT("K.O.") : TEXT("TIME"), 640.0f, 290.0f, 2.4f, Bad, FontLarge);
        const int32 Winner = Sim.GetRoundWinner();
        const FString WinnerText = Winner == 0
            ? FString::Printf(TEXT("%s TAKES THE ROUND"), *CoreString(C1.Name))
            : (Winner == 1
                ? FString::Printf(TEXT("%s TAKES THE ROUND"), *CoreString(C2.Name))
                : TEXT("DRAW ROUND"));
        TextCentered(WinnerText, 640.0f, 356.0f, 1.05f, Cream, FontMedium);
    }

    if (Sim.GetPhase() == FightCore::MatchPhase::MatchOver)
    {
        Rect(0.0f, 0.0f, 1280.0f, 720.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.62f));
        Rect(210.0f, 228.0f, 860.0f, 260.0f, A(Panel, 0.97f));
        Border(210.0f, 228.0f, 860.0f, 260.0f, Amber, 3.0f);
        const int32 MatchWinner = Sim.GetMatchWinner();
        const FString ResultTitle = MatchWinner == 0
            ? TEXT("PLAYER 1 WINS")
            : (MatchWinner == 1 ? TEXT("RIVAL WINS") : TEXT("DRAW MATCH"));
        TextCentered(ResultTitle, 640.0f, 258.0f, 2.25f, MatchWinner == 0 ? Good : (MatchWinner == 1 ? Bad : Cream), FontLarge);
        TextCentered(
            FString::Printf(
                TEXT("ROUNDS  %d - %d     TIME  %02d"),
                Sim.GetRoundWins(0),
                Sim.GetRoundWins(1),
                SecondsLeft),
            640.0f,
            332.0f,
            1.1f,
            Cream,
            FontMedium);
        TextCentered(TEXT("ENTER: CHARACTER SELECT     ESC: TITLE"), 640.0f, 402.0f, 1.15f, Amber, FontMedium);
    }
}
