#include "FightHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "TextureResource.h"
#include "FightGameMode.h"
#include "FightPlayerController.h"
#include "FightSprites.h"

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

float Hash01(int32 N)
{
    uint32 X = static_cast<uint32>(N) * 2654435761u + 0x9E3779B9u;
    X ^= X >> 15;
    X *= 2246822519u;
    X ^= X >> 13;
    X *= 3266489917u;
    X ^= X >> 16;
    return static_cast<float>(X & 0xFFFFFFu) / static_cast<float>(0xFFFFFFu);
}

struct FPose
{
    float Torso = 9.0f;
    float Crouch = 6.0f;
    float FrontArmA = 58.0f;
    float FrontArmB = 70.0f;
    float BackArmA = 26.0f;
    float BackArmB = 88.0f;
    float FrontLegA = 20.0f;
    float FrontLegB = -15.0f;
    float BackLegA = -22.0f;
    float BackLegB = 17.0f;
    float Reach = 0.0f;
};

FPose BlendPose(const FPose& X, const FPose& Y, float T)
{
    FPose R;
    R.Torso = FMath::Lerp(X.Torso, Y.Torso, T);
    R.Crouch = FMath::Lerp(X.Crouch, Y.Crouch, T);
    R.FrontArmA = FMath::Lerp(X.FrontArmA, Y.FrontArmA, T);
    R.FrontArmB = FMath::Lerp(X.FrontArmB, Y.FrontArmB, T);
    R.BackArmA = FMath::Lerp(X.BackArmA, Y.BackArmA, T);
    R.BackArmB = FMath::Lerp(X.BackArmB, Y.BackArmB, T);
    R.FrontLegA = FMath::Lerp(X.FrontLegA, Y.FrontLegA, T);
    R.FrontLegB = FMath::Lerp(X.FrontLegB, Y.FrontLegB, T);
    R.BackLegA = FMath::Lerp(X.BackLegA, Y.BackLegA, T);
    R.BackLegB = FMath::Lerp(X.BackLegB, Y.BackLegB, T);
    R.Reach = FMath::Lerp(X.Reach, Y.Reach, T);
    return R;
}

struct FBrush
{
    AHUD* Hud = nullptr;
    float Scale = 1.0f;
    float OX = 0.0f;
    float OY = 0.0f;
    float AlphaMul = 1.0f;
    bool bCamActive = false;
    float CamZ = 1.0f;
    float CamCX = 640.0f;

    float WX(float X) const { return bCamActive ? (640.0f + (X - CamCX) * CamZ) : X; }
    float WY(float Y) const { return bCamActive ? (560.0f + (Y - 560.0f) * CamZ) : Y; }

    void Rect(float X, float Y, float W, float H, const FLinearColor& Color) const
    {
        if (W > 0.0f && H > 0.0f && Hud)
        {
            FLinearColor C = Color;
            C.A *= AlphaMul;
            const float Z = bCamActive ? CamZ : 1.0f;
            const float X2 = WX(X);
            const float Y2 = WY(Y);
            Hud->DrawRect(C, OX + X2 * Scale, OY + Y2 * Scale, W * Scale * Z, H * Scale * Z);
        }
    }

    void Line(float X1, float Y1, float X2, float Y2, const FLinearColor& Color, float Thickness) const
    {
        if (Hud)
        {
            FLinearColor C = Color;
            C.A *= AlphaMul;
            const float Z = bCamActive ? CamZ : 1.0f;
            Hud->DrawLine(OX + WX(X1) * Scale, OY + WY(Y1) * Scale, OX + WX(X2) * Scale, OY + WY(Y2) * Scale, C, FMath::Max(1.0f, Thickness * Scale * Z));
        }
    }
};

void PaintCircle(const FBrush& B, float CX, float CY, float R, const FLinearColor& Color)
{
    if (R <= 0.6f)
    {
        return;
    }
    const int32 Rows = FMath::Clamp(FMath::CeilToInt(R * 1.4f), 5, 44);
    const float StepH = (R * 2.0f) / static_cast<float>(Rows);
    for (int32 Row = 0; Row < Rows; ++Row)
    {
        const float T = ((static_cast<float>(Row) + 0.5f) / static_cast<float>(Rows)) * 2.0f - 1.0f;
        const float Half = FMath::Sqrt(FMath::Max(0.0f, 1.0f - T * T)) * R;
        B.Rect(CX - Half, CY - R + Row * StepH, Half * 2.0f, StepH + 0.4f, Color);
    }
}

void PaintRing(const FBrush& B, float CX, float CY, float R, const FLinearColor& Color, float Thickness, int32 Segments = 26)
{
    float PX = CX + R;
    float PY = CY;
    for (int32 I = 1; I <= Segments; ++I)
    {
        const float Ang = 6.2831853f * static_cast<float>(I) / static_cast<float>(Segments);
        const float NX = CX + FMath::Cos(Ang) * R;
        const float NY = CY + FMath::Sin(Ang) * R;
        B.Line(PX, PY, NX, NY, Color, Thickness);
        PX = NX;
        PY = NY;
    }
}

void PaintLimb(const FBrush& B, float X1, float Y1, float X2, float Y2, float Thickness, const FLinearColor& Color, const FLinearColor& Outline)
{
    B.Line(X1, Y1, X2, Y2, Outline, Thickness + 4.5f);
    B.Line(X1, Y1, X2, Y2, Color, Thickness);
    const float DX = X2 - X1;
    const float DY = Y2 - Y1;
    const float Len = FMath::Max(1.0f, FMath::Sqrt(DX * DX + DY * DY));
    const float NX = -DY / Len;
    const float NY = DX / Len;
    const float Off = Thickness * 0.20f;
    B.Line(X1 - NX * Off * 0.8f, Y1 - NY * Off * 0.8f, X2 - NX * Off * 0.8f, Y2 - NY * Off * 0.8f, FLinearColor(0.0f, 0.0f, 0.0f, 0.24f), FMath::Max(1.4f, Thickness * 0.34f));
    B.Line(X1 + NX * Off, Y1 + NY * Off, X2 + NX * Off, Y2 + NY * Off, FLinearColor(1.0f, 1.0f, 1.0f, 0.16f), FMath::Max(1.4f, Thickness * 0.30f));
}

struct FCharPalette
{
    FLinearColor Outline;
    FLinearColor Suit;
    FLinearColor SuitDark;
    FLinearColor Skin;
    FLinearColor Hair;
    FLinearColor Weapon;
    FLinearColor WeaponGlow;
};

UTexture2D* GetFightSprite(int32 Id)
{
    static UTexture2D* Cache[8] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
    if (Id < 0 || Id >= 8)
    {
        return nullptr;
    }
    if (!Cache[Id])
    {
        const FightSprites::FSpriteData& S = FightSprites::kTable[Id];
        UTexture2D* Tex = UTexture2D::CreateTransient(S.W, S.H, PF_B8G8R8A8);
        if (Tex)
        {
            FTexture2DMipMap& Mip = Tex->PlatformData->Mips[0];
            void* Dst = Mip.BulkData.Lock(LOCK_READ_WRITE);
            FMemory::Memcpy(Dst, S.Pixels, static_cast<SIZE_T>(S.W) * static_cast<SIZE_T>(S.H) * 4);
            Mip.BulkData.Unlock();
            Tex->UpdateResource();
            Tex->AddToRoot();
            Cache[Id] = Tex;
        }
    }
    return Cache[Id];
}

FCharPalette PaletteFor(FightCore::CharacterId Id)
{
    FCharPalette P;
    P.Outline = FLinearColor(0.015f, 0.018f, 0.045f, 1.0f);
    switch (Id)
    {
    case FightCore::CharacterId::Kaia:
        P.Suit = FLinearColor(0.050f, 0.115f, 0.230f, 1.0f);
        P.SuitDark = FLinearColor(0.028f, 0.065f, 0.140f, 1.0f);
        P.Skin = FLinearColor(0.980f, 0.820f, 0.700f, 1.0f);
        P.Hair = FLinearColor(0.800f, 0.940f, 1.000f, 1.0f);
        P.Weapon = FLinearColor(1.000f, 0.660f, 0.220f, 1.0f);
        P.WeaponGlow = FLinearColor(1.000f, 0.420f, 0.100f, 1.0f);
        break;
    case FightCore::CharacterId::Riven:
        P.Suit = FLinearColor(0.170f, 0.050f, 0.150f, 1.0f);
        P.SuitDark = FLinearColor(0.100f, 0.030f, 0.090f, 1.0f);
        P.Skin = FLinearColor(0.940f, 0.780f, 0.640f, 1.0f);
        P.Hair = FLinearColor(0.200f, 0.060f, 0.180f, 1.0f);
        P.Weapon = FLinearColor(1.000f, 0.300f, 0.620f, 1.0f);
        P.WeaponGlow = FLinearColor(1.000f, 0.100f, 0.450f, 1.0f);
        break;
    case FightCore::CharacterId::Brutus:
        P.Suit = FLinearColor(0.170f, 0.110f, 0.050f, 1.0f);
        P.SuitDark = FLinearColor(0.105f, 0.068f, 0.030f, 1.0f);
        P.Skin = FLinearColor(0.660f, 0.460f, 0.320f, 1.0f);
        P.Hair = FLinearColor(0.100f, 0.060f, 0.040f, 1.0f);
        P.Weapon = FLinearColor(1.000f, 0.620f, 0.180f, 1.0f);
        P.WeaponGlow = FLinearColor(1.000f, 0.400f, 0.080f, 1.0f);
        break;
    default:
        P.Suit = FLinearColor(0.10f, 0.12f, 0.20f, 1.0f);
        P.SuitDark = FLinearColor(0.06f, 0.07f, 0.12f, 1.0f);
        P.Skin = FLinearColor(0.90f, 0.80f, 0.70f, 1.0f);
        P.Hair = FLinearColor(0.30f, 0.30f, 0.40f, 1.0f);
        P.Weapon = FLinearColor(1.0f, 0.70f, 0.30f, 1.0f);
        P.WeaponGlow = FLinearColor(1.0f, 0.50f, 0.20f, 1.0f);
        break;
    }
    return P;
}

FPose ComputePose(const FightCore::Fighter& F, const FightCore::CharacterDef& Def, bool bWalking, float TimeSec, int32 Index)
{
    using namespace FightCore;
    const float Breath = FMath::Sin(TimeSec * 2.4f + static_cast<float>(Index) * 1.9f);

    FPose N;
    N.Crouch = 6.0f - Breath * 1.4f;
    N.Torso = 9.0f + Breath * 1.5f;
    N.FrontArmA = 58.0f + Breath * 2.5f;
    N.FrontArmB = 70.0f;
    N.BackArmA = 26.0f;
    N.BackArmB = 88.0f + Breath * 2.0f;
    N.FrontLegA = 20.0f;
    N.FrontLegB = -15.0f;
    N.BackLegA = -22.0f;
    N.BackLegB = 17.0f;

    if (F.Guarding || F.State == ActorState::Blockstun)
    {
        FPose B;
        B.Torso = 2.0f;
        B.Crouch = 12.0f;
        B.FrontArmA = 76.0f;
        B.FrontArmB = 104.0f;
        B.BackArmA = 62.0f;
        B.BackArmB = 96.0f;
        B.FrontLegA = 26.0f;
        B.FrontLegB = -24.0f;
        B.BackLegA = -26.0f;
        B.BackLegB = 26.0f;
        if (F.State == ActorState::Blockstun)
        {
            B.Torso = -6.0f;
            B.Crouch = 14.0f;
        }
        return B;
    }

    if (F.State == ActorState::Hitstun)
    {
        const float Flail = FMath::Sin(TimeSec * 26.0f + static_cast<float>(Index));
        FPose H;
        H.Torso = -20.0f - 6.0f * Flail;
        H.Crouch = 4.0f;
        H.FrontArmA = 100.0f + 14.0f * Flail;
        H.FrontArmB = 30.0f;
        H.BackArmA = -40.0f;
        H.BackArmB = 10.0f + 20.0f * Flail;
        H.FrontLegA = 34.0f;
        H.FrontLegB = -24.0f;
        H.BackLegA = -34.0f;
        H.BackLegB = 34.0f;
        return H;
    }

    if (F.State == ActorState::Neutral)
    {
        if (F.IsAirborne())
        {
            FPose A2;
            A2.Torso = 6.0f;
            A2.FrontLegA = 64.0f;
            A2.FrontLegB = -92.0f;
            A2.BackLegA = -16.0f;
            A2.BackLegB = 58.0f;
            A2.FrontArmA = 96.0f;
            A2.FrontArmB = 24.0f;
            A2.BackArmA = -32.0f;
            A2.BackArmB = 26.0f;
            return A2;
        }
        if (bWalking)
        {
            const float Cycle = FMath::Sin(TimeSec * 13.0f);
            FPose Wk = N;
            Wk.FrontLegA = 20.0f + Cycle * 30.0f;
            Wk.FrontLegB = -14.0f - FMath::Max(0.0f, Cycle) * 30.0f;
            Wk.BackLegA = -22.0f - Cycle * 30.0f;
            Wk.BackLegB = 16.0f + FMath::Max(0.0f, -Cycle) * 30.0f;
            Wk.FrontArmA = 54.0f - Cycle * 14.0f;
            Wk.FrontArmB = 72.0f + Cycle * 10.0f;
            Wk.BackArmA = 26.0f + Cycle * 18.0f;
            Wk.BackArmB = 86.0f - Cycle * 12.0f;
            Wk.Crouch = 5.0f + FMath::Abs(Cycle) * 3.0f;
            return Wk;
        }
        return N;
    }

    if (F.State == ActorState::Attacking)
    {
        const MoveData& Move = Def.GetMove(F.CurrentMove);
        const int32 Frame = F.MoveFrame;
        const int32 ActiveEnd = Move.Startup + Move.Active;

        FPose Wind = N;
        FPose Strike = N;
        switch (F.CurrentMove)
        {
        case MoveId::Light:
            Wind.Torso = 4.0f;
            Wind.Crouch = 8.0f;
            Wind.FrontArmA = 40.0f;
            Wind.FrontArmB = 128.0f;
            Wind.BackArmA = 20.0f;
            Wind.BackArmB = 80.0f;
            Strike.Torso = 14.0f;
            Strike.Crouch = 9.0f;
            Strike.FrontArmA = 84.0f;
            Strike.FrontArmB = 4.0f;
            Strike.BackArmA = 18.0f;
            Strike.BackArmB = 96.0f;
            Strike.FrontLegA = 26.0f;
            Strike.FrontLegB = -12.0f;
            Strike.BackLegA = -30.0f;
            Strike.BackLegB = 20.0f;
            Strike.Reach = 1.0f;
            break;
        case MoveId::Heavy:
            Wind.Torso = -8.0f;
            Wind.Crouch = 10.0f;
            Wind.FrontLegA = 30.0f;
            Wind.FrontLegB = -30.0f;
            Wind.BackLegA = -44.0f;
            Wind.BackLegB = 88.0f;
            Wind.FrontArmA = 30.0f;
            Wind.FrontArmB = 70.0f;
            Wind.BackArmA = -10.0f;
            Wind.BackArmB = 60.0f;
            Strike.Torso = -18.0f;
            Strike.Crouch = 6.0f;
            Strike.FrontLegA = 26.0f;
            Strike.FrontLegB = -10.0f;
            Strike.BackLegA = 82.0f;
            Strike.BackLegB = -6.0f;
            Strike.FrontArmA = 20.0f;
            Strike.FrontArmB = 102.0f;
            Strike.BackArmA = -48.0f;
            Strike.BackArmB = 20.0f;
            Strike.Reach = 1.0f;
            break;
        case MoveId::Aerial:
            Wind.Torso = 6.0f;
            Wind.FrontLegA = 76.0f;
            Wind.FrontLegB = -96.0f;
            Wind.BackLegA = -18.0f;
            Wind.BackLegB = 60.0f;
            Wind.FrontArmA = 96.0f;
            Wind.FrontArmB = 20.0f;
            Strike.Torso = 24.0f;
            Strike.FrontLegA = 54.0f;
            Strike.FrontLegB = 6.0f;
            Strike.BackLegA = -24.0f;
            Strike.BackLegB = 56.0f;
            Strike.FrontArmA = 74.0f;
            Strike.FrontArmB = 54.0f;
            Strike.BackArmA = -20.0f;
            Strike.BackArmB = 40.0f;
            Strike.Reach = 1.0f;
            break;
        case MoveId::Throw:
            Wind.Torso = 8.0f;
            Wind.FrontArmA = 68.0f;
            Wind.FrontArmB = 96.0f;
            Wind.BackArmA = 60.0f;
            Wind.BackArmB = 100.0f;
            Strike.Torso = 20.0f;
            Strike.Crouch = 8.0f;
            Strike.FrontArmA = 92.0f;
            Strike.FrontArmB = 12.0f;
            Strike.BackArmA = 86.0f;
            Strike.BackArmB = 16.0f;
            Strike.FrontLegA = 30.0f;
            Strike.FrontLegB = -18.0f;
            Strike.BackLegA = -30.0f;
            Strike.BackLegB = 26.0f;
            Strike.Reach = 0.6f;
            break;
        case MoveId::Special:
            Wind.Torso = -4.0f;
            Wind.Crouch = 12.0f;
            Wind.FrontArmA = 26.0f;
            Wind.FrontArmB = 122.0f;
            Wind.BackArmA = 18.0f;
            Wind.BackArmB = 128.0f;
            Wind.FrontLegA = 28.0f;
            Wind.FrontLegB = -26.0f;
            Wind.BackLegA = -30.0f;
            Wind.BackLegB = 30.0f;
            Strike.Torso = 16.0f;
            Strike.Crouch = 10.0f;
            Strike.FrontArmA = 86.0f;
            Strike.FrontArmB = 2.0f;
            Strike.BackArmA = 78.0f;
            Strike.BackArmB = 6.0f;
            Strike.FrontLegA = 32.0f;
            Strike.FrontLegB = -14.0f;
            Strike.BackLegA = -34.0f;
            Strike.BackLegB = 24.0f;
            Strike.Reach = 1.0f;
            break;
        default:
            break;
        }

        if (Frame < Move.Startup)
        {
            const float T = Move.Startup > 0
                ? FMath::Clamp(static_cast<float>(Frame) / static_cast<float>(Move.Startup), 0.0f, 1.0f)
                : 1.0f;
            const float E = FMath::InterpEaseOut(0.0f, 1.0f, T, 2.0f);
            return BlendPose(N, Wind, E);
        }
        if (Frame < ActiveEnd)
        {
            const float T = Move.Active > 0
                ? FMath::Clamp(static_cast<float>(Frame - Move.Startup) / static_cast<float>(Move.Active), 0.0f, 1.0f)
                : 1.0f;
            const float E = FMath::InterpEaseOut(0.0f, 1.0f, T, 3.0f);
            return BlendPose(Wind, Strike, E);
        }
        const float T = Move.Recovery > 0
            ? FMath::Clamp(static_cast<float>(Frame - ActiveEnd) / static_cast<float>(Move.Recovery), 0.0f, 1.0f)
            : 1.0f;
        const float Settle = T < 0.18f ? (T / 0.18f) * 0.06f : 0.06f + (T - 0.18f) / 0.82f * 0.94f;
        const float E = FMath::InterpEaseInOut(0.0f, 1.0f, FMath::Clamp(Settle, 0.0f, 1.0f), 2.0f);
        FPose R = BlendPose(Strike, N, E);
        R.Reach = 1.0f - E;
        R.Crouch += (1.0f - E) * 4.0f;
        return R;
    }

    return N;
}

void PaintFighterArt(const FBrush& B, const FightCore::Fighter& F, const FightCore::CharacterDef& Def,
    float CenterX, float FeetY, float Dir, const FLinearColor& Main, const FLinearColor& Accent,
    bool bWalking, float TimeSec, int32 Index, float FloorY)
{
    using namespace FightCore;
    const float H = static_cast<float>(Def.BodyHeight) * 0.8f * 1.22f;
    const float W = static_cast<float>(Def.BodyWidth) * 0.8f * 1.14f;
    const FCharPalette Pal = PaletteFor(F.Character);

    const float Height01 = FMath::Clamp(static_cast<float>(F.Y) / 600.0f, 0.0f, 1.0f);
    const float ShadowW = W * (1.08f - 0.55f * Height01);
    const float ShadowA = 0.42f - 0.24f * Height01;
    B.Rect(CenterX - ShadowW * 0.5f, FloorY - 4.0f, ShadowW, 9.0f, FLinearColor(0.0f, 0.0f, 0.0f, ShadowA));
    B.Rect(CenterX - ShadowW * 0.34f, FloorY - 7.0f, ShadowW * 0.68f, 13.0f, FLinearColor(0.0f, 0.0f, 0.0f, ShadowA * 0.7f));

    if (F.Meter >= 50 && F.State != ActorState::KO)
    {
        const float Pulse = 0.5f + 0.5f * FMath::Sin(TimeSec * 5.0f + static_cast<float>(Index) * 1.3f);
        B.Rect(CenterX - W * 0.62f, FloorY - 3.0f, W * 1.24f, 5.0f, A(Main, 0.20f + 0.20f * Pulse));
        B.Rect(CenterX - W * 0.40f, FloorY - 5.0f, W * 0.80f, 7.0f, A(Accent, 0.16f + 0.14f * Pulse));
    }

    if (F.State == ActorState::KO || F.State == ActorState::Knockdown)
    {
        const float LieY = FeetY - 0.16f * H;
        PaintLimb(B, CenterX - Dir * 0.30f * H, LieY, CenterX - Dir * 0.50f * H, LieY - 0.06f * H, 0.075f * H, Pal.SuitDark, Pal.Outline);
        PaintLimb(B, CenterX - Dir * 0.30f * H, LieY + 6.0f, CenterX - Dir * 0.46f * H, LieY + 0.03f * H, 0.070f * H, Pal.Suit, Pal.Outline);
        PaintLimb(B, CenterX - Dir * 0.26f * H, LieY, CenterX + Dir * 0.14f * H, LieY - 0.02f * H, 0.20f * H, Pal.Suit, Pal.Outline);
        PaintLimb(B, CenterX + Dir * 0.10f * H, LieY - 0.04f * H, CenterX + Dir * 0.29f * H, LieY - 0.12f * H, 0.060f * H, Pal.Suit, Pal.Outline);
        const float HeadCX = CenterX + Dir * 0.235f * H;
        const float HeadCY = LieY - 0.035f * H;
        const float HeadR = 0.088f * H;
        PaintCircle(B, HeadCX, HeadCY, HeadR + 3.0f, Pal.Outline);
        PaintCircle(B, HeadCX, HeadCY, HeadR, Pal.Skin);
        PaintCircle(B, HeadCX - Dir * HeadR * 0.35f, HeadCY - HeadR * 0.35f, HeadR * 0.85f, Pal.Hair);
        if (F.State == ActorState::KO)
        {
            for (int32 S = 0; S < 3; ++S)
            {
                const float Ang = TimeSec * 4.0f + static_cast<float>(S) * 2.094f;
                const float SX = HeadCX + FMath::Cos(Ang) * HeadR * 2.0f;
                const float SY = HeadCY - HeadR * 2.4f + FMath::Sin(Ang) * HeadR * 0.6f;
                PaintCircle(B, SX, SY, 5.0f, FLinearColor(1.0f, 0.86f, 0.35f, 0.9f));
            }
        }
        return;
    }

    const FPose Pose = ComputePose(F, Def, bWalking, TimeSec, Index);
    const float Crouch = Pose.Crouch;
    const float HipY = FeetY - 0.50f * H + Crouch;
    const float HipX = CenterX;
    const float LeanPx = (Pose.Torso / 45.0f) * 0.115f * H;
    const float ShoulderX = CenterX + Dir * LeanPx;
    const float ShoulderY = FeetY - 0.805f * H + Crouch;
    const float HeadR = 0.088f * H;
    const float HeadCX = CenterX + Dir * (LeanPx * 1.45f);
    const float HeadCY = FeetY - 0.925f * H + Crouch + FMath::Abs(Pose.Torso) * 0.0012f * H;

    auto PX = [&](float Deg) { return Dir * FMath::Sin(FMath::DegreesToRadians(Deg)); };
    auto PY = [&](float Deg) { return FMath::Cos(FMath::DegreesToRadians(Deg)); };
    auto Joint = [&](float X, float Y, float Len, float Deg, FVector2D& Out)
    {
        Out.X = X + Len * PX(Deg);
        Out.Y = Y + Len * PY(Deg);
    };

    const float UpperArm = 0.150f * H;
    const float ForeArm = 0.150f * H;
    const float Thigh = 0.245f * H;
    const float Shin = 0.250f * H;

    const FVector2D FrontShoulder(ShoulderX + Dir * 0.070f * W, ShoulderY + 3.0f);
    const FVector2D BackShoulder(ShoulderX - Dir * 0.085f * W, ShoulderY + 5.0f);
    FVector2D FrontElbow;
    FVector2D FrontHand;
    FVector2D BackElbow;
    FVector2D BackHand;
    Joint(FrontShoulder.X, FrontShoulder.Y, UpperArm, Pose.FrontArmA, FrontElbow);
    Joint(FrontElbow.X, FrontElbow.Y, ForeArm, Pose.FrontArmB, FrontHand);
    Joint(BackShoulder.X, BackShoulder.Y, UpperArm, Pose.BackArmA, BackElbow);
    Joint(BackElbow.X, BackElbow.Y, ForeArm, Pose.BackArmB, BackHand);

    const FVector2D FrontHip(HipX + Dir * 0.055f * W, HipY);
    const FVector2D BackHip(HipX - Dir * 0.065f * W, HipY);
    FVector2D FrontKnee;
    FVector2D FrontFoot;
    FVector2D BackKnee;
    FVector2D BackFoot;
    Joint(FrontHip.X, FrontHip.Y, Thigh, Pose.FrontLegA, FrontKnee);
    Joint(FrontKnee.X, FrontKnee.Y, Shin, Pose.FrontLegB, FrontFoot);
    Joint(BackHip.X, BackHip.Y, Thigh, Pose.BackLegA, BackKnee);
    Joint(BackKnee.X, BackKnee.Y, Shin, Pose.BackLegB, BackFoot);

    if (!F.IsAirborne())
    {
        FrontFoot.Y = FMath::Min(FrontFoot.Y, FeetY + 2.0f);
        BackFoot.Y = FMath::Min(BackFoot.Y, FeetY + 2.0f);
    }

    // Back leg and back arm behind the torso.
    PaintLimb(B, BackHip.X, BackHip.Y, BackKnee.X, BackKnee.Y, 0.098f * H, Pal.SuitDark, Pal.Outline);
    PaintLimb(B, BackKnee.X, BackKnee.Y, BackFoot.X, BackFoot.Y, 0.080f * H, Pal.SuitDark, Pal.Outline);
    PaintCircle(B, BackFoot.X, BackFoot.Y, 0.050f * H, Pal.SuitDark);
    PaintLimb(B, BackShoulder.X, BackShoulder.Y, BackElbow.X, BackElbow.Y, 0.072f * H, Pal.SuitDark, Pal.Outline);
    PaintLimb(B, BackElbow.X, BackElbow.Y, BackHand.X, BackHand.Y, 0.060f * H, Pal.SuitDark, Pal.Outline);
    PaintCircle(B, BackHand.X, BackHand.Y, 0.036f * H, A(Accent, 0.72f));

    // Flowing cloth behind the hip (scarf tail / jacket tail), sways with time.
    {
        const float Sway = FMath::Sin(TimeSec * 3.6f + static_cast<float>(Index) * 1.3f) * 0.035f * H;
        const float TailX = HipX - Dir * 0.10f * W;
        const float TailY = HipY - 0.04f * H;
        const FLinearColor TailColor = F.Character == CharacterId::Kaia
            ? A(Main, 0.78f) : (F.Character == CharacterId::Riven ? A(Pal.SuitDark, 0.95f) : A(Pal.SuitDark, 0.85f));
        PaintLimb(B, TailX, TailY, TailX - Dir * 0.16f * H, TailY + 0.10f * H + Sway, 0.070f * H, TailColor, Pal.Outline);
        PaintLimb(B, TailX - Dir * 0.16f * H, TailY + 0.10f * H + Sway, TailX - Dir * 0.21f * H, TailY + 0.24f * H + Sway * 1.7f, 0.050f * H, TailColor, Pal.Outline);
    }

    // Torso capsule, core stripe, vest/chest plate, belt.
    PaintLimb(B, HipX, HipY - 2.0f, ShoulderX, ShoulderY + 8.0f, 0.235f * H, Pal.Suit, Pal.Outline);
    PaintLimb(B, HipX + Dir * 0.02f * W, HipY - 0.03f * H, (HipX + ShoulderX) * 0.5f, (HipY + ShoulderY) * 0.5f + 2.0f, 0.135f * H, A(Main, 0.42f), A(Main, 0.0f));
    B.Line(HipX + Dir * 0.01f * W, HipY - 6.0f, ShoulderX, ShoulderY + 14.0f, A(Main, 0.55f), 0.050f * H);
    PaintCircle(B, HipX, HipY, 0.056f * H, Pal.Outline);
    PaintCircle(B, HipX, HipY, 0.036f * H, Main);
    // chest emblem
    PaintCircle(B, ShoulderX + Dir * 0.02f * W, ShoulderY + 0.10f * H, 0.036f * H, Pal.Outline);
    PaintCircle(B, ShoulderX + Dir * 0.02f * W, ShoulderY + 0.10f * H, 0.024f * H, A(Accent, 0.95f));
    {
        const float PadScale = F.Character == CharacterId::Brutus ? 1.30f : 1.0f;
        PaintCircle(B, FrontShoulder.X, FrontShoulder.Y, 0.062f * H * PadScale, Pal.Outline);
        PaintCircle(B, FrontShoulder.X, FrontShoulder.Y, 0.048f * H * PadScale, Main);
        PaintCircle(B, BackShoulder.X, BackShoulder.Y, 0.058f * H * PadScale, Pal.Outline);
        PaintCircle(B, BackShoulder.X, BackShoulder.Y, 0.044f * H * PadScale, Pal.SuitDark);
    }

    // Front leg.
    PaintLimb(B, FrontHip.X, FrontHip.Y, FrontKnee.X, FrontKnee.Y, 0.102f * H, Pal.Suit, Pal.Outline);
    PaintLimb(B, FrontKnee.X, FrontKnee.Y, FrontFoot.X, FrontFoot.Y, 0.084f * H, Pal.Suit, Pal.Outline);
    PaintCircle(B, FrontKnee.X, FrontKnee.Y, 0.046f * H, A(Main, 0.85f));
    PaintCircle(B, FrontFoot.X, FrontFoot.Y, 0.052f * H, Pal.Outline);
    PaintCircle(B, FrontFoot.X, FrontFoot.Y, 0.038f * H, A(Accent, 0.92f));

    // Head, hair, face.
    PaintCircle(B, HeadCX, HeadCY, HeadR + 0.022f * H, Pal.Outline);
    PaintCircle(B, HeadCX, HeadCY, HeadR, Pal.Skin);
    PaintCircle(B, HeadCX - Dir * HeadR * 0.30f, HeadCY - HeadR * 0.40f, HeadR * 0.95f, Pal.Hair);
    PaintCircle(B, HeadCX + Dir * HeadR * 0.22f, HeadCY + HeadR * 0.15f, HeadR * 0.82f, Pal.Skin);
    const float EyeX = HeadCX + Dir * HeadR * 0.36f;
    B.Rect(EyeX - 2.5f, HeadCY - HeadR * 0.12f, 5.0f, 3.2f, Pal.Outline);
    B.Line(EyeX - 4.0f, HeadCY - HeadR * 0.34f, EyeX + 4.0f, HeadCY - HeadR * 0.40f, Pal.Outline, 2.4f);
    if (F.State == ActorState::Attacking)
    {
        B.Line(HeadCX + Dir * HeadR * 0.18f, HeadCY + HeadR * 0.52f, HeadCX + Dir * HeadR * 0.52f, HeadCY + HeadR * 0.44f, FLinearColor(0.35f, 0.08f, 0.10f, 0.95f), 2.6f);
    }
    if (F.Character == CharacterId::Kaia)
    {
        const float Sway = FMath::Sin(TimeSec * 4.0f + static_cast<float>(Index) * 1.4f) * 0.05f * H;
        const float TailX0 = HeadCX - Dir * HeadR * 0.85f;
        const float TailY0 = HeadCY - HeadR * 0.20f;
        PaintLimb(B, TailX0, TailY0, TailX0 - Dir * 0.12f * H, TailY0 + 0.07f * H + Sway, 0.045f * H, Pal.Hair, Pal.Outline);
        PaintLimb(B, TailX0 - Dir * 0.12f * H, TailY0 + 0.07f * H + Sway, TailX0 - Dir * 0.19f * H, TailY0 + 0.18f * H + Sway * 1.6f, 0.034f * H, Pal.Hair, Pal.Outline);
        B.Line(HeadCX - Dir * HeadR * 0.80f, HeadCY - HeadR * 0.30f, HeadCX + Dir * HeadR * 0.75f, HeadCY - HeadR * 0.30f, A(Main, 0.95f), 3.2f);
    }
    else if (F.Character == CharacterId::Riven)
    {
        for (int32 Spike = 0; Spike < 3; ++Spike)
        {
            const float BaseX = HeadCX - Dir * HeadR * (0.55f - static_cast<float>(Spike) * 0.35f);
            const float TipX = BaseX - Dir * HeadR * (0.95f - static_cast<float>(Spike) * 0.20f);
            const float TipY = HeadCY - HeadR * (1.35f - static_cast<float>(Spike) * 0.25f);
            PaintLimb(B, BaseX, HeadCY - HeadR * 0.75f, TipX, TipY, 0.038f * H, Pal.Hair, Pal.Outline);
        }
    }
    else
    {
        PaintCircle(B, HeadCX + Dir * HeadR * 0.10f, HeadCY + HeadR * 0.62f, HeadR * 0.60f, Pal.Hair);
        B.Line(HeadCX - Dir * HeadR * 0.55f, HeadCY - HeadR * 0.42f, HeadCX + Dir * HeadR * 0.62f, HeadCY - HeadR * 0.42f, A(Accent, 0.9f), 3.6f);
    }

    // Front arm.
    PaintLimb(B, FrontShoulder.X, FrontShoulder.Y, FrontElbow.X, FrontElbow.Y, 0.078f * H, Pal.Suit, Pal.Outline);
    PaintLimb(B, FrontElbow.X, FrontElbow.Y, FrontHand.X, FrontHand.Y, 0.064f * H, Pal.Suit, Pal.Outline);
    PaintCircle(B, FrontElbow.X, FrontElbow.Y, 0.042f * H, A(Main, 0.80f));
    PaintCircle(B, FrontHand.X, FrontHand.Y, 0.045f * H, Pal.Outline);
    PaintCircle(B, FrontHand.X, FrontHand.Y, 0.034f * H, A(Accent, 0.96f));

    // Weapon aligned with the forearm.
    const float WX = PX(Pose.FrontArmB);
    const float WY = PY(Pose.FrontArmB);
    if (F.Character == CharacterId::Kaia)
    {
        const float Len = 0.33f * H;
        const float TipX = FrontHand.X + WX * Len;
        const float TipY = FrontHand.Y + WY * Len;
        B.Line(FrontHand.X, FrontHand.Y, TipX, TipY, A(Pal.WeaponGlow, 0.30f), 0.075f * H);
        B.Line(FrontHand.X, FrontHand.Y, TipX, TipY, A(Pal.Weapon, 0.95f), 0.032f * H);
        B.Line(FrontHand.X + WX * Len * 0.25f, FrontHand.Y + WY * Len * 0.25f, TipX, TipY, FLinearColor(1.0f, 0.95f, 0.75f, 0.90f), 0.012f * H);
    }
    else if (F.Character == CharacterId::Riven)
    {
        const float Len = 0.24f * H;
        const float TipX = FrontHand.X + WX * Len;
        const float TipY = FrontHand.Y + WY * Len;
        B.Line(FrontHand.X, FrontHand.Y, TipX, TipY, A(Pal.WeaponGlow, 0.34f), 0.060f * H);
        B.Line(FrontHand.X, FrontHand.Y, TipX, TipY, A(Pal.Weapon, 0.96f), 0.024f * H);
        const float BX = PX(Pose.BackArmB);
        const float BY = PY(Pose.BackArmB);
        B.Line(BackHand.X, BackHand.Y, BackHand.X + BX * Len * 0.8f, BackHand.Y + BY * Len * 0.8f, A(Pal.Weapon, 0.85f), 0.022f * H);
    }
    else
    {
        PaintCircle(B, FrontHand.X, FrontHand.Y, 0.070f * H, Pal.Outline);
        PaintCircle(B, FrontHand.X, FrontHand.Y, 0.055f * H, A(Pal.Weapon, 0.90f));
        B.Line(FrontHand.X, FrontHand.Y, FrontHand.X + WX * 0.10f * H, FrontHand.Y + WY * 0.10f * H, A(Accent, 0.9f), 0.030f * H);
    }

    // Swing trail during active + recovery frames.
    if (F.State == ActorState::Attacking && Pose.Reach > 0.12f)
    {
        const MoveData& Move = Def.GetMove(F.CurrentMove);
        const int32 ActiveEnd2 = Move.Startup + Move.Active;
        if (F.MoveFrame >= Move.Startup)
        {
            const FLinearColor Trail0 = FLinearColor(1.0f, 0.95f, 0.82f, 0.16f + 0.50f * Pose.Reach);
            const FLinearColor Trail1 = A(Main, 0.12f + 0.40f * Pose.Reach);
            const bool bRecovering = F.MoveFrame >= ActiveEnd2;
            const float AlphaScale = bRecovering ? 0.45f : 1.0f;
            if (F.CurrentMove == MoveId::Heavy)
            {
                for (int32 Seg = 1; Seg <= 5; ++Seg)
                {
                    FVector2D P0;
                    FVector2D P1;
                    Joint(BackHip.X, BackHip.Y, Thigh + Shin * 0.8f, Pose.BackLegA - Seg * 6.0f, P0);
                    Joint(BackHip.X, BackHip.Y, Thigh + Shin * 0.8f, Pose.BackLegA - Seg * 6.0f - 5.0f, P1);
                    B.Line(P0.X, P0.Y, P1.X, P1.Y, A(Seg % 2 == 0 ? Trail0 : Trail1, (Seg % 2 == 0 ? Trail0.A : Trail1.A) * AlphaScale), 0.05f * H);
                }
            }
            else
            {
                for (int32 Seg = 1; Seg <= 5; ++Seg)
                {
                    FVector2D P0;
                    FVector2D P1;
                    Joint(FrontShoulder.X, FrontShoulder.Y, UpperArm + ForeArm, Pose.FrontArmA - Seg * 5.0f, P0);
                    Joint(FrontShoulder.X, FrontShoulder.Y, UpperArm + ForeArm, Pose.FrontArmA - Seg * 5.0f - 4.0f, P1);
                    B.Line(P0.X, P0.Y, P1.X, P1.Y, A(Seg % 2 == 0 ? Trail0 : Trail1, (Seg % 2 == 0 ? Trail0.A : Trail1.A) * AlphaScale), 0.045f * H);
                }
            }
        }
    }

    // Block shield.
    if (F.Guarding || F.State == ActorState::Blockstun)
    {
        const float ShieldX = CenterX + Dir * (0.34f * W + 0.06f * H);
        const float ShieldTop = FeetY - 0.86f * H + Crouch;
        const float ShieldH = 0.62f * H;
        const float PulseB = 0.5f + 0.5f * FMath::Sin(TimeSec * 14.0f);
        PaintCircle(B, ShieldX, ShieldTop + ShieldH * 0.5f, 0.15f * H, A(Accent, 0.10f + 0.06f * PulseB));
        for (int32 Arc = 0; Arc < 4; ++Arc)
        {
            const float Off = (static_cast<float>(Arc) - 1.5f) * 5.0f;
            B.Line(ShieldX + Dir * Off * 0.3f, ShieldTop, ShieldX + Dir * (Off + 6.0f), ShieldTop + ShieldH, A(Accent, 0.55f + 0.25f * PulseB), 3.4f);
        }
        B.Line(ShieldX - Dir * 4.0f, ShieldTop + 4.0f, ShieldX + Dir * 4.0f, ShieldTop + ShieldH - 4.0f, A(FLinearColor(0.06f, 0.78f, 0.95f, 1.0f), 0.65f), 2.6f);
    }

    // Special charge / release glow around the striking hand.
    if (F.State == ActorState::Attacking && F.CurrentMove == MoveId::Special)
    {
        const MoveData& Move = Def.GetMove(MoveId::Special);
        const bool bActiveS = F.MoveFrame >= Move.Startup && F.MoveFrame < Move.Startup + Move.Active;
        const float Charge = F.MoveFrame < Move.Startup
            ? static_cast<float>(F.MoveFrame) / static_cast<float>(FMath::Max(1, Move.Startup))
            : (bActiveS ? 1.0f : 0.5f);
        const float GlowR = (0.22f + 0.18f * Charge) * H;
        PaintCircle(B, FrontHand.X, FrontHand.Y, GlowR, A(Pal.WeaponGlow, 0.14f + 0.10f * Charge));
        PaintCircle(B, FrontHand.X, FrontHand.Y, GlowR * 0.6f, A(Pal.Weapon, 0.28f + 0.20f * Charge));
        PaintCircle(B, FrontHand.X, FrontHand.Y, GlowR * 0.28f, FLinearColor(1.0f, 0.98f, 0.86f, 0.65f * Charge));
    }

    // Dash speed lines (Riven's dash-strike special).
    if (F.State == ActorState::Attacking && F.CurrentMove == MoveId::Special && Def.Special == SpecialKind::DashStrike)
    {
        const MoveData& Move = Def.GetMove(MoveId::Special);
        if (F.MoveFrame >= Move.Startup && F.MoveFrame < Move.Startup + Move.Active)
        {
            for (int32 L = 0; L < 6; ++L)
            {
                const float LY = FeetY - (0.15f + 0.12f * static_cast<float>(L)) * H + FMath::Sin(TimeSec * 30.0f + static_cast<float>(L)) * 3.0f;
                const float LLen = (0.5f + Hash01(L * 5 + 3) * 0.5f) * H;
                B.Line(CenterX - Dir * (0.25f * H + LLen * 0.5f), LY, CenterX - Dir * (0.25f * H - LLen * 0.5f), LY, A(Main, 0.42f), 2.6f);
            }
        }
    }

    // Hit flash.
    if (F.State == ActorState::Hitstun && F.StateTimer < 7)
    {
        const float Fade = FMath::Clamp(static_cast<float>(F.StateTimer) / 7.0f, 0.25f, 1.0f);
        PaintCircle(B, CenterX, FeetY - 0.5f * H, 0.42f * H, FLinearColor(1.0f, 0.96f, 0.90f, 0.22f * Fade));
    }

    // Wake-up invulnerability shimmer.
    if (F.InvulnerableTicks > 0 && ((F.InvulnerableTicks / 3) % 2) == 0)
    {
        PaintRing(B, CenterX, FeetY - 0.5f * H, 0.50f * H, FLinearColor(0.95f, 0.95f, 0.85f, 0.30f), 3.0f, 26);
    }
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

    // 2.5D camera: while bWorldPass is true, all stage / fighter / FX drawing goes through this transform.
    float CamCenterX = CamCenterCur;
    float CamZoom = CamZoomCur;
    bool bWorldPass = false;
    auto WX = [&](float X) { return bWorldPass ? (640.0f + (X - CamCenterX) * CamZoom) : X; };
    auto WY = [&](float Y) { return bWorldPass ? (560.0f + (Y - 560.0f) * CamZoom) : Y; };
    auto WZ = [&]() { return bWorldPass ? CamZoom : 1.0f; };

    auto Rect = [&](float X, float Y, float W, float H, const FLinearColor& Color)
    {
        if (W > 0.0f && H > 0.0f)
        {
            DrawRect(
                Color,
                OffsetX + WX(X) * Scale,
                OffsetY + WY(Y) * Scale,
                W * Scale * WZ(),
                H * Scale * WZ());
        }
    };

    auto Line = [&](float X1, float Y1, float X2, float Y2, const FLinearColor& Color, float Thickness)
    {
        DrawLine(
            OffsetX + WX(X1) * Scale,
            OffsetY + WY(Y1) * Scale,
            OffsetX + WX(X2) * Scale,
            OffsetY + WY(Y2) * Scale,
            Color,
            Thickness * Scale * WZ());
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

    FBrush Brush{ this, Scale, OffsetX, OffsetY };

    // CC0 sprite FX (Kenney Particle Pack). Coordinates are design-space; the 2.5D camera transform is applied here.
    auto Sprite = [&](int32 Id, float CX, float CY, float Size, const FLinearColor& Tint)
    {
        UTexture2D* Tex = GetFightSprite(Id);
        if (!Tex)
        {
            return;
        }
        const float Z = WZ();
        const float DX = WX(CX);
        const float DY = WY(CY);
        const float Sz = Size * Z * Scale;
        DrawTexture(
            Tex,
            OffsetX + DX * Scale - Sz * 0.5f,
            OffsetY + DY * Scale - Sz * 0.5f,
            Sz,
            Sz,
            0.0f,
            0.0f,
            1.0f,
            1.0f,
            Tint,
            BLEND_Translucent,
            1.0f,
            false);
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
        const float StageTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

        // Sky gradient.
        for (int32 Band = 0; Band < 16; ++Band)
        {
            const float K = static_cast<float>(Band) / 15.0f;
            const FLinearColor Top(0.012f, 0.018f, 0.062f, 1.0f);
            const FLinearColor Mid(0.085f, 0.038f, 0.165f, 1.0f);
            const FLinearColor Low(0.360f, 0.100f, 0.250f, 1.0f);
            FLinearColor Color;
            if (K < 0.62f)
            {
                const float T = K / 0.62f;
                Color = FLinearColor(FMath::Lerp(Top.R, Mid.R, T), FMath::Lerp(Top.G, Mid.G, T), FMath::Lerp(Top.B, Mid.B, T), 1.0f);
            }
            else
            {
                const float T = (K - 0.62f) / 0.38f;
                Color = FLinearColor(FMath::Lerp(Mid.R, Low.R, T), FMath::Lerp(Mid.G, Low.G, T), FMath::Lerp(Mid.B, Low.B, T), 1.0f);
            }
            Rect(-30.0f, Band * 37.0f - 6.0f, 1340.0f, 39.0f, Color);
        }

        // Stars.
        for (int32 S = 0; S < 54; ++S)
        {
            const float SX = Hash01(S * 3 + 11) * 1280.0f + ShakeX * 0.08f;
            const float SY = Hash01(S * 3 + 12) * 400.0f + ShakeY * 0.08f;
            const float Twinkle = 0.25f + 0.55f * FMath::Abs(FMath::Sin(StageTime * (0.8f + Hash01(S * 3 + 13) * 1.6f) + static_cast<float>(S)));
            const float Size = Hash01(S * 3 + 14) > 0.82f ? 3.0f : 2.0f;
            Rect(SX, SY, Size, Size, FLinearColor(0.85f, 0.92f, 1.0f, Twinkle * 0.75f));
        }

        // Moon with halo and craters.
        const float MoonX = 1042.0f + ShakeX * 0.18f;
        const float MoonY = 138.0f + ShakeY * 0.18f;
        PaintCircle(Brush, MoonX, MoonY, 168.0f, FLinearColor(0.95f, 0.72f, 0.42f, 0.030f));
        PaintCircle(Brush, MoonX, MoonY, 122.0f, FLinearColor(0.97f, 0.78f, 0.48f, 0.050f));
        PaintCircle(Brush, MoonX, MoonY, 88.0f, FLinearColor(0.99f, 0.84f, 0.56f, 0.085f));
        PaintCircle(Brush, MoonX, MoonY, 64.0f, FLinearColor(1.000f, 0.93f, 0.70f, 0.97f));
        PaintCircle(Brush, MoonX - 20.0f, MoonY - 16.0f, 13.0f, FLinearColor(0.92f, 0.82f, 0.62f, 0.65f));
        PaintCircle(Brush, MoonX + 18.0f, MoonY + 18.0f, 10.0f, FLinearColor(0.92f, 0.82f, 0.62f, 0.55f));
        PaintCircle(Brush, MoonX + 8.0f, MoonY - 28.0f, 7.0f, FLinearColor(0.92f, 0.82f, 0.62f, 0.50f));

        // Drifting clouds.
        for (int32 C = 0; C < 5; ++C)
        {
            const float CW = 220.0f + Hash01(C * 7 + 2) * 260.0f;
            const float CX = FMath::Fmod(StageTime * (6.0f + Hash01(C * 7 + 3) * 8.0f) + Hash01(C * 7 + 4) * 1600.0f, 1700.0f) - 220.0f;
            const float CY = 60.0f + C * 62.0f + Hash01(C * 7 + 5) * 24.0f;
            Rect(CX, CY, CW, 16.0f, FLinearColor(0.62f, 0.55f, 0.80f, 0.055f));
            Rect(CX + 40.0f, CY - 10.0f, CW * 0.62f, 12.0f, FLinearColor(0.62f, 0.55f, 0.80f, 0.050f));
        }

        // Far skyline silhouette.
        for (int32 Far = 0; Far < 18; ++Far)
        {
            const float FX = 20.0f + Far * 72.0f + ShakeX * 0.25f;
            const float FH = 120.0f + Hash01(Far * 11 + 2) * 150.0f;
            Rect(FX, 556.0f - FH, 60.0f, FH, FLinearColor(0.045f, 0.035f, 0.115f, 0.86f));
        }

        // Near skyline with windows.
        static const int32 Skyline[] = { 92, 138, 78, 166, 100, 196, 114, 150, 86, 176, 126, 96, 156, 108, 182, 94 };
        for (int32 Building = 0; Building < 16; ++Building)
        {
            const float X = 34.0f + Building * 78.0f + ShakeX * 0.45f;
            const float HH = static_cast<float>(Skyline[Building]);
            const float Y = 556.0f - HH;
            const FLinearColor BodyColor = Building % 2 == 0
                ? FLinearColor(0.032f, 0.052f, 0.120f, 0.95f)
                : FLinearColor(0.058f, 0.040f, 0.130f, 0.95f);
            Rect(X, Y, 62.0f, HH, BodyColor);
            Rect(X, Y, 62.0f, 4.0f, FLinearColor(0.22f, 0.42f, 0.62f, 0.55f));
            for (int32 Row = 0; Row < 8; ++Row)
            {
                for (int32 Col = 0; Col < 3; ++Col)
                {
                    if (((Building * 7 + Row * 3 + Col * 5) % 4) != 0)
                    {
                        const bool bWarm = ((Building + Row + Col) % 5) == 0;
                        const float Flick = ((Building + Row * 3 + Col * 7) % 9 == 0)
                            ? 0.35f + 0.35f * FMath::Sin(StageTime * 3.0f + Building + Row) : 1.0f;
                        Rect(
                            X + 8.0f + Col * 17.0f,
                            Y + 16.0f + Row * 19.0f,
                            8.0f,
                            10.0f,
                            bWarm ? FLinearColor(1.0f, 0.63f, 0.25f, 0.55f * Flick)
                                  : FLinearColor(0.16f, 0.55f, 0.8f, 0.38f * Flick));
                    }
                }
            }
        }

        // Neon signs.
        for (int32 Neon = 0; Neon < 5; ++Neon)
        {
            const float NX = 120.0f + Neon * 226.0f + ShakeX * 0.45f;
            const float NY = 246.0f + (Neon % 3) * 42.0f;
            const FLinearColor NeonColor = Neon % 3 == 0
                ? FLinearColor(0.10f, 0.82f, 1.0f, 0.85f)
                : (Neon % 3 == 1 ? FLinearColor(1.0f, 0.25f, 0.62f, 0.85f) : FLinearColor(1.0f, 0.68f, 0.20f, 0.85f));
            const float Flick = 0.72f + 0.28f * FMath::Sin(StageTime * (3.0f + Neon) + Neon * 2.1f);
            Rect(NX - 5.0f, NY - 5.0f, 44.0f, 42.0f, A(NeonColor, 0.10f * Flick));
            Rect(NX, NY, 34.0f, 4.0f, A(NeonColor, Flick));
            Rect(NX, NY + 10.0f, 24.0f, 4.0f, A(NeonColor, Flick * 0.9f));
            Rect(NX, NY + 20.0f, 30.0f, 4.0f, A(NeonColor, Flick * 0.8f));
            Rect(NX, NY + 30.0f, 18.0f, 4.0f, A(NeonColor, Flick * 0.7f));
        }

        // Floor: horizon glow, grid, railing, embers, vignette.
        Rect(0.0f, 556.0f, 1280.0f, 164.0f, FLinearColor(0.022f, 0.030f, 0.060f, 1.0f));
        for (int32 Glow = 0; Glow < 7; ++Glow)
        {
            Rect(0.0f, 548.0f + Glow * 3.0f, 1280.0f, 3.0f, FLinearColor(0.32f, 0.66f, 0.96f, 0.20f - Glow * 0.025f));
        }
        Rect(0.0f, 556.0f, 1280.0f, 4.0f, FLinearColor(0.36f, 0.76f, 1.0f, 0.72f));
        Rect(0.0f, 561.0f, 1280.0f, 2.0f, FLinearColor(1.0f, 0.33f, 0.63f, 0.60f));
        for (int32 LineIndex = 0; LineIndex < 12; ++LineIndex)
        {
            const float X = 80.0f + LineIndex * 102.0f + ShakeX * 0.5f;
            Line(X, 564.0f, 640.0f + (X - 640.0f) * 1.7f, 720.0f, FLinearColor(0.12f, 0.25f, 0.4f, 0.30f), 1.0f);
        }
        for (int32 Row2 = 0; Row2 < 4; ++Row2)
        {
            const float GY = 580.0f + Row2 * Row2 * 11.0f + Row2 * 18.0f;
            Rect(0.0f, GY, 1280.0f, 1.4f, FLinearColor(0.18f, 0.42f, 0.64f, 0.24f));
        }
        Rect(0.0f, 612.0f, 1280.0f, 3.0f, FLinearColor(0.012f, 0.016f, 0.036f, 0.85f));
        for (int32 Post = 0; Post < 17; ++Post)
        {
            Rect(30.0f + Post * 78.0f + ShakeX * 0.5f, 606.0f, 5.0f, 30.0f, FLinearColor(0.012f, 0.016f, 0.036f, 0.80f));
        }
        // Hanging cables with paper lanterns.
        for (int32 Cb = 0; Cb < 2; ++Cb)
        {
            const float StartX = Cb == 0 ? -40.0f : 760.0f;
            const float EndX = Cb == 0 ? 560.0f : 1340.0f;
            float PrevX = StartX;
            float PrevY = 96.0f;
            for (int32 Seg = 1; Seg <= 12; ++Seg)
            {
                const float T = static_cast<float>(Seg) / 12.0f;
                const float X = FMath::Lerp(StartX, EndX, T);
                const float Y = 96.0f + FMath::Sin(T * 3.14159265f) * 46.0f + FMath::Sin(StageTime * 0.9f + T * 5.0f + static_cast<float>(Cb)) * 3.0f;
                Line(PrevX, PrevY, X, Y, FLinearColor(0.012f, 0.016f, 0.03f, 0.9f), 2.4f);
                PrevX = X;
                PrevY = Y;
            }
        }
        for (int32 Lantern = 0; Lantern < 4; ++Lantern)
        {
            const float LX = 132.0f + static_cast<float>(Lantern) * 248.0f;
            const float LY = 150.0f + FMath::Sin(static_cast<float>(Lantern) * 1.3f) * 5.0f + FMath::Sin(StageTime * 1.1f + Lantern) * 2.5f;
            const float LampPulse = 0.75f + 0.25f * FMath::Sin(StageTime * 2.2f + static_cast<float>(Lantern) * 1.7f);
            PaintCircle(Brush, LX, LY, 22.0f, FLinearColor(1.0f, 0.55f, 0.18f, 0.10f * LampPulse));
            PaintCircle(Brush, LX, LY, 9.0f, FLinearColor(0.85f, 0.30f, 0.12f, 0.95f));
            PaintCircle(Brush, LX, LY, 4.5f, FLinearColor(1.0f, 0.82f, 0.42f, 0.95f * LampPulse));
            Rect(LX - 6.0f, LY - 12.0f, 12.0f, 3.0f, FLinearColor(0.02f, 0.02f, 0.03f, 0.9f));
            Rect(LX - 6.0f, LY + 9.0f, 12.0f, 3.0f, FLinearColor(0.02f, 0.02f, 0.03f, 0.9f));
        }
        for (int32 E = 0; E < 30; ++E)
        {
            const float Speed = 16.0f + Hash01(E * 5 + 11) * 44.0f;
            const float EX = 40.0f + Hash01(E * 5 + 12) * 1200.0f + FMath::Sin(StageTime * 0.8f + E) * 20.0f;
            const float EY = 720.0f - FMath::Fmod(StageTime * Speed + Hash01(E * 5 + 13) * 760.0f, 760.0f);
            const float EA = 0.14f + 0.34f * Hash01(E * 5 + 14);
            const float EFlick = 0.5f + 0.5f * FMath::Sin(StageTime * 3.0f + E * 1.7f);
            Rect(EX, EY, 3.0f, 3.0f, FLinearColor(1.0f, 0.66f, 0.26f, EA * EFlick));
        }
        for (int32 V = 0; V < 5; ++V)
        {
            const float VW = 130.0f - V * 24.0f;
            Rect(0.0f, 0.0f, VW, 720.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.05f));
            Rect(1280.0f - VW, 0.0f, VW, 720.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.05f));
        }
    };

    auto DrawProjectile = [&](const FightCore::Projectile& Projectile)
    {
        if (!Projectile.Active)
        {
            return;
        }
        const float ProjTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
        const float CenterX = 640.0f + (static_cast<float>(Projectile.X) - 600.0f) * 0.8f + GameMode->GetShakeX();
        const float CenterY = 560.0f - static_cast<float>(Projectile.Y) * 0.8f + GameMode->GetShakeY();
        const float R = static_cast<float>(Projectile.Radius) * 0.8f;
        const float Pulse = 0.5f + 0.5f * FMath::Sin(ProjTime * 26.0f);
        const float DirF = Projectile.VX >= 0 ? 1.0f : -1.0f;

        for (int32 T = 1; T <= 7; ++T)
        {
            const float TX = CenterX - DirF * (R * 1.1f + static_cast<float>(T) * 13.0f);
            const float Jitter = (Hash01(T * 7 + 3) - 0.5f) * 20.0f * FMath::Sin(ProjTime * 20.0f + T);
            const float TR = R * (0.55f - static_cast<float>(T) * 0.055f);
            PaintCircle(Brush, TX, CenterY + Jitter, TR, FLinearColor(1.0f, 0.42f + 0.1f * Pulse, 0.12f, 0.30f - static_cast<float>(T) * 0.030f));
        }
        // light cast on the floor under the fireball
        Rect(CenterX - 86.0f, 548.0f, 172.0f, 10.0f, FLinearColor(1.0f, 0.50f, 0.16f, 0.10f));
        Rect(CenterX - 52.0f, 544.0f, 104.0f, 14.0f, FLinearColor(1.0f, 0.55f, 0.20f, 0.10f));
        PaintRing(Brush, CenterX, CenterY, R * 1.55f + Pulse * 4.0f, FLinearColor(1.0f, 0.62f, 0.24f, 0.35f), 2.4f, 24);
        PaintCircle(Brush, CenterX, CenterY, R * 1.9f, FLinearColor(1.0f, 0.32f, 0.10f, 0.13f));
        PaintCircle(Brush, CenterX, CenterY, R * 1.35f, FLinearColor(1.0f, 0.48f, 0.12f, 0.55f));
        PaintCircle(Brush, CenterX, CenterY, R * 0.9f, FLinearColor(1.0f, 0.82f, 0.36f, 0.95f));
        Sprite(4, CenterX, CenterY, R * 4.4f, FLinearColor(1.0f, 0.78f, 0.42f, 0.85f));
        Sprite(2, CenterX, CenterY, R * 2.6f, FLinearColor(1.0f, 0.95f, 0.78f, 0.95f));
        PaintCircle(Brush, CenterX, CenterY, R * 0.45f, FLinearColor(1.0f, 1.0f, 0.92f, 1.0f));
        for (int32 S = 0; S < 6; ++S)
        {
            const float Ang = (6.2831853f / 6.0f) * static_cast<float>(S) + ProjTime * 6.0f * DirF;
            const float L = R * (1.3f + 0.5f * Pulse);
            Line(
                CenterX + FMath::Cos(Ang) * R * 0.6f,
                CenterY + FMath::Sin(Ang) * R * 0.6f,
                CenterX + FMath::Cos(Ang) * L,
                CenterY + FMath::Sin(Ang) * L,
                FLinearColor(1.0f, 0.72f, 0.28f, 0.8f),
                3.5f);
        }
    };

    auto DrawFighter = [&](int32 Index)
    {
        const FightCore::Fighter& Fighter = GameMode->GetSimulation().GetFighter(Index);
        const FightCore::CharacterDef& Def = GameMode->GetSimulation().GetCharacterFor(Index);
        const FLinearColor Main = CharacterColor(static_cast<int32>(Fighter.Character));
        const FLinearColor Accent = CharacterAccent(static_cast<int32>(Fighter.Character));
        const float CenterX = 640.0f + (static_cast<float>(Fighter.X) - 600.0f) * 0.8f + GameMode->GetShakeX();
        const float FeetY = 560.0f - static_cast<float>(Fighter.Y) * 0.8f + GameMode->GetShakeY();
        const float TimeSec = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
        bool bWalking = false;
        if (bLastXValid[Index])
        {
            bWalking = Fighter.State == FightCore::ActorState::Neutral && Fighter.Y == 0 &&
                FMath::Abs(Fighter.X - LastFighterX[Index]) >= 2;
        }
        LastFighterX[Index] = Fighter.X;
        bLastXValid[Index] = true;
        if (Fighter.State == FightCore::ActorState::Attacking && Fighter.CurrentMove == FightCore::MoveId::Special)
        {
            const FightCore::MoveData& SpecialMove = Def.GetMove(FightCore::MoveId::Special);
            if (SpecialMove.DashSpeed != 0 &&
                Fighter.MoveFrame >= SpecialMove.Startup &&
                Fighter.MoveFrame < SpecialMove.Startup + SpecialMove.Active)
            {
                FBrush Ghost = Brush;
                Ghost.AlphaMul = 0.16f;
                const float DirF = static_cast<float>(Fighter.Facing);
                PaintFighterArt(
                    Ghost,
                    Fighter,
                    Def,
                    CenterX - DirF * 34.0f,
                    FeetY,
                    DirF,
                    Main,
                    Accent,
                    false,
                    TimeSec - 0.03f,
                    Index,
                    560.0f);
            }
        }
        PaintFighterArt(
            Brush,
            Fighter,
            Def,
            CenterX,
            FeetY,
            static_cast<float>(Fighter.Facing),
            Main,
            Accent,
            bWalking,
            TimeSec,
            Index,
            560.0f);
    };

    auto DrawHitEffect = [&]()
    {
        const FightCore::Simulation& Sim = GameMode->GetSimulation();
        const int32 Flash = Sim.GetHitFlashTicks();
        if (Flash <= 0)
        {
            return;
        }
        const float Age = 7.0f - static_cast<float>(Flash);
        const float X = 640.0f + (static_cast<float>(Sim.GetLastHitX()) - 600.0f) * 0.8f + GameMode->GetShakeX();
        const float Y = 560.0f - static_cast<float>(Sim.GetLastHitY()) * 0.8f + GameMode->GetShakeY();
        const bool bBlocked = Sim.WasLastHitBlocked();
        const FLinearColor Core0 = bBlocked ? FLinearColor(0.70f, 0.92f, 1.0f, 1.0f) : FLinearColor(1.0f, 0.92f, 0.62f, 1.0f);
        const FLinearColor Core1 = bBlocked ? FLinearColor(0.10f, 0.50f, 0.90f, 1.0f) : FLinearColor(1.0f, 0.50f, 0.12f, 1.0f);
        const float Fade = FMath::Clamp(1.0f - Age * 0.11f, 0.35f, 1.0f);

        PaintCircle(Brush, X, Y, 56.0f + Age * 6.0f, A(Core1, 0.16f * Fade));
        PaintRing(Brush, X, Y, 12.0f + Age * 7.0f, A(Core0, 0.80f * Fade), 3.4f, 26);
        PaintRing(Brush, X, Y, 6.0f + Age * 4.5f, A(Core1, 0.60f * Fade), 2.6f, 22);
        PaintRing(Brush, X, Y, 20.0f + Age * 9.5f, A(Core0, 0.35f * Fade), 1.8f, 30);
        for (int32 R = 0; R < 12; ++R)
        {
            const float Ang = (6.2831853f / 12.0f) * static_cast<float>(R) + 0.35f + Age * 0.05f;
            const float RayLen = (R % 3 == 0 ? 56.0f : (R % 3 == 1 ? 32.0f : 18.0f)) * (0.5f + Age * 0.10f) * Fade;
            Line(
                X + FMath::Cos(Ang) * 6.0f, Y + FMath::Sin(Ang) * 6.0f,
                X + FMath::Cos(Ang) * RayLen, Y + FMath::Sin(Ang) * RayLen,
                A(Core0, 0.88f * Fade), 4.4f);
            Line(
                X + FMath::Cos(Ang) * 6.0f, Y + FMath::Sin(Ang) * 6.0f,
                X + FMath::Cos(Ang) * RayLen, Y + FMath::Sin(Ang) * RayLen,
                A(Core1, 0.60f * Fade), 1.9f);
        }
        if (bBlocked)
        {
            Sprite(5, X, Y, 150.0f + Age * 22.0f, FLinearColor(0.62f, 0.90f, 1.0f, 0.85f * Fade));
        }
        else
        {
            Sprite(3, X, Y, 170.0f + Age * 30.0f, FLinearColor(1.0f, 0.88f, 0.62f, 0.75f * Fade));
        }
        Sprite(2, X, Y, 150.0f + Age * 26.0f, FLinearColor(1.0f, 0.92f, 0.70f, 0.90f * Fade));
        Sprite(0, X, Y, 190.0f + Age * 34.0f, A(Core0, 0.80f * Fade));
        PaintCircle(Brush, X, Y, 17.0f + Age * 1.6f, A(Core0, 0.95f * Fade));
        PaintCircle(Brush, X, Y, 10.0f + Age * 1.0f, A(Core1, 0.85f * Fade));
        PaintCircle(Brush, X, Y, 6.0f + Age * 0.7f, FLinearColor(1.0f, 1.0f, 1.0f, 0.97f * Fade));
        for (int32 S = 0; S < 10; ++S)
        {
            const float Ang = Hash01(S * 3 + 5) * 6.2831853f;
            const float D = 14.0f + Age * (8.0f + Hash01(S * 3 + 6) * 12.0f);
            const float SX = X + FMath::Cos(Ang) * D;
            const float SY = Y + FMath::Sin(Ang) * D + Age * Age * 0.4f;
            Rect(SX - 2.0f, SY - 2.0f, 4.0f, 4.0f, A(Core1, 0.9f * Fade));
        }
        if (Sim.GetHitstopTicks() > 0)
        {
            PaintCircle(Brush, X, Y, 84.0f, FLinearColor(1.0f, 0.95f, 0.80f, 0.05f));
        }
    };

    auto DrawPortrait = [&](int32 CharacterIndex, float CenterX, float CenterY, float Size)
    {
        const FightCore::CharacterDef& Def = FightCore::Simulation::GetCharacter(
            static_cast<FightCore::CharacterId>(CharacterIndex));
        const FLinearColor Main = CharacterColor(CharacterIndex);
        const FLinearColor Accent = CharacterAccent(CharacterIndex);
        const FCharPalette Pal = PaletteFor(static_cast<FightCore::CharacterId>(CharacterIndex));
        const float Head = Size * 0.34f;
        PaintCircle(Brush, CenterX - Size * 0.03f, CenterY + Size * 0.20f, Size * 0.40f, A(Main, 0.25f));
        PaintLimb(Brush, CenterX, CenterY + Size * 0.10f, CenterX, CenterY + Size * 0.42f, Size * 0.24f, Pal.Suit, Pal.Outline);
        PaintCircle(Brush, CenterX, CenterY + Size * 0.30f, Size * 0.10f, A(Main, 0.9f));
        PaintCircle(Brush, CenterX, CenterY - Size * 0.18f, Head + 4.0f, Pal.Outline);
        PaintCircle(Brush, CenterX, CenterY - Size * 0.18f, Head, Pal.Skin);
        PaintCircle(Brush, CenterX - Head * 0.28f, CenterY - Size * 0.24f, Head * 0.95f, Pal.Hair);
        PaintCircle(Brush, CenterX + Head * 0.20f, CenterY - Size * 0.16f, Head * 0.80f, Pal.Skin);
        Rect(CenterX + Head * 0.24f, CenterY - Size * 0.20f, 5.0f, 3.4f, Pal.Outline);
        if (static_cast<FightCore::CharacterId>(CharacterIndex) == FightCore::CharacterId::Kaia)
        {
            PaintLimb(Brush, CenterX - Head * 0.8f, CenterY - Size * 0.22f, CenterX - Head * 1.7f, CenterY - Size * 0.02f, 7.0f, Pal.Hair, Pal.Outline);
            Line(CenterX - Head * 0.75f, CenterY - Size * 0.235f, CenterX + Head * 0.70f, CenterY - Size * 0.235f, A(Main, 0.95f), 3.2f);
        }
        else if (static_cast<FightCore::CharacterId>(CharacterIndex) == FightCore::CharacterId::Riven)
        {
            for (int32 Spike = 0; Spike < 3; ++Spike)
            {
                PaintLimb(Brush, CenterX - Head * (0.3f + Spike * 0.28f), CenterY - Size * 0.26f, CenterX - Head * (0.9f + Spike * 0.26f), CenterY - Size * (0.36f + Spike * 0.06f), 6.0f, Pal.Hair, Pal.Outline);
            }
        }
        else
        {
            PaintCircle(Brush, CenterX + 2.0f, CenterY - Size * 0.06f, Head * 0.60f, Pal.Hair);
            Line(CenterX - Head * 0.55f, CenterY - Size * 0.265f, CenterX + Head * 0.60f, CenterY - Size * 0.265f, A(Accent, 0.9f), 3.6f);
        }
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
        {
            FightCore::Fighter Preview{};
            Preview.Character = static_cast<FightCore::CharacterId>(CharacterIndex);
            Preview.State = FightCore::ActorState::Neutral;
            Preview.Facing = 1;
            Preview.Meter = 0;
            Preview.Y = 0;
            Preview.X = 600;
            const float PreviewFeet = Y + 236.0f;
            const float PreviewTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
            PaintCircle(Brush, X + W * 0.5f, PreviewFeet - 96.0f, 92.0f, A(Main, 0.10f));
            PaintFighterArt(Brush, Preview, Def, X + W * 0.5f, PreviewFeet, 1.0f, Main, Accent, false, PreviewTime, CharacterIndex, PreviewFeet);
        }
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
        {
            const FightCore::CharacterDef& TDef0 = FightCore::Simulation::GetCharacter(FightCore::CharacterId::Kaia);
            FightCore::Fighter T0{};
            T0.Character = FightCore::CharacterId::Kaia;
            T0.State = FightCore::ActorState::Neutral;
            T0.Facing = 1;
            PaintFighterArt(Brush, T0, TDef0, 150.0f, 650.0f, 1.0f, Cyan, CharacterAccent(0), false, Time, 0, 650.0f);
            const FightCore::CharacterDef& TDef1 = FightCore::Simulation::GetCharacter(FightCore::CharacterId::Riven);
            FightCore::Fighter T1{};
            T1.Character = FightCore::CharacterId::Riven;
            T1.State = FightCore::ActorState::Neutral;
            T1.Facing = -1;
            PaintFighterArt(Brush, T1, TDef1, 1130.0f, 650.0f, -1.0f, Magenta, CharacterAccent(1), false, Time + 0.7f, 1, 650.0f);
        }
        const float Pulse = 0.5f + 0.5f * FMath::Sin(Time * 2.4f);
        Rect(180.0f, 112.0f, 920.0f, 6.0f, A(Cyan, 0.4f + Pulse * 0.45f));
        TextCentered(TEXT("SIDEWINDER ARENA"), 640.0f, 145.0f, 2.5f, Cream, FontLarge);
        TextCentered(TEXT("A DETERMINISTIC SIDE-VIEW FIGHTER  /  KOF-STYLE FRAME SYSTEM"), 640.0f, 220.0f, 1.0f, Cyan, FontMedium);
        TextCentered(TEXT("UNREAL ENGINE 5.3  /  REFERENCE BUILD 1.3.3  /  3 FIGHTERS  /  60 HZ SIMULATION"), 640.0f, 252.0f, 0.82f, Muted, FontSmall);

        Rect(280.0f, 320.0f, 720.0f, 200.0f, A(Ink, 0.72f));
        Border(280.0f, 320.0f, 720.0f, 200.0f, FLinearColor(0.22f, 0.35f, 0.52f, 0.85f), 2.0f);
        Text(TEXT("MOVE"), 316.0f, 336.0f, 0.9f, Amber, FontSmall);
        Text(TEXT("A / D or Arrows   Walk          W / Up   Jump"), 316.0f, 364.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("J  Light        K  Heavy        J in air  Aerial"), 316.0f, 390.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("S / Down  Guard      U  Throw      L  Special (50 meter)"), 316.0f, 416.0f, 0.92f, Cream, FontSmall);
        Text(TEXT("KOF rules: hitstop on impact, real recovery frames, Light>Light>Heavy>Special cancels."), 316.0f, 452.0f, 0.76f, Muted, FontSmall);
        Text(TEXT("Combos cap at 8 hits (forced knockdown); air juggles cap at 3; hitstun decays every hit."), 316.0f, 474.0f, 0.76f, Muted, FontSmall);
        Text(TEXT("Guard drains on block and breaks at zero."), 316.0f, 496.0f, 0.76f, Muted, FontSmall);

        TextCentered(TEXT("PRESS ENTER / SPACE TO BEGIN"), 640.0f, 566.0f, 1.35f + Pulse * 0.12f, Cream, FontMedium);
        TextCentered(TEXT("Esc: back     Build 1.3.3"), 640.0f, 650.0f, 0.78f, Muted, FontSmall);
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
    const FightCore::Fighter& P1 = Sim.GetFighter(0);
    const FightCore::Fighter& P2 = Sim.GetFighter(1);
    const FightCore::CharacterDef& C1 = Sim.GetCharacterFor(0);
    const FightCore::CharacterDef& C2 = Sim.GetCharacterFor(1);
    const FLinearColor P1Color = CharacterColor(static_cast<int32>(P1.Character));
    const FLinearColor P2Color = CharacterColor(static_cast<int32>(P2.Character));
    const float FightTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;

    // Buffer recent damage for the HP-bar "ghost" chunk and detect landings for dust puffs.
    for (int32 I = 0; I < 2; ++I)
    {
        const FightCore::Fighter& F = Sim.GetFighter(I);
        if (F.Health > GhostHealth[I])
        {
            GhostHealth[I] = F.Health;
            GhostTimer[I] = 0;
        }
        if (PrevHealthHUD[I] > F.Health)
        {
            GhostHealth[I] = FMath::Max(GhostHealth[I], PrevHealthHUD[I]);
            GhostTimer[I] = 24;
        }
        if (GhostHealth[I] > F.Health)
        {
            if (GhostTimer[I] > 0)
            {
                --GhostTimer[I];
            }
            else
            {
                GhostHealth[I] = FMath::Max(F.Health, GhostHealth[I] - FMath::Max(1, (GhostHealth[I] - F.Health) / 9 + 1));
            }
        }
        if (PrevYHUD[I] > 0 && F.Y == 0 && F.State != FightCore::ActorState::KO)
        {
            DustTimer[I] = 12;
            DustX[I] = 640.0f + (static_cast<float>(F.X) - 600.0f) * 0.8f;
        }
        if (DustTimer[I] > 0)
        {
            --DustTimer[I];
        }
        PrevHealthHUD[I] = F.Health;
        PrevYHUD[I] = F.Y;
    }

    // Super-move flash: dim the stage while either fighter is in Special startup.
    float SuperFlash = 0.0f;
    {
        const FightCore::Fighter* Both[2] = { &P1, &P2 };
        for (int32 I = 0; I < 2; ++I)
        {
            const FightCore::Fighter& F = *Both[I];
            if (F.State == FightCore::ActorState::Attacking && F.CurrentMove == FightCore::MoveId::Special)
            {
                const FightCore::MoveData& M = Sim.GetCharacterFor(I).GetMove(FightCore::MoveId::Special);
                const float T = 1.0f - static_cast<float>(F.MoveFrame) / static_cast<float>(FMath::Max(1, M.Startup + 3));
                SuperFlash = FMath::Max(SuperFlash, FMath::Clamp(T, 0.0f, 1.0f));
            }
        }
    }

    // 2.5D camera: zoom in when the fighters are close, pull back when they separate; pan follows their midpoint
    // within bounds so the stage always covers the screen. Small zoom punch on hits.
    {
        const float MidCore = 0.5f * (static_cast<float>(P1.X) + static_cast<float>(P2.X));
        const float MidDesign = 640.0f + (MidCore - 600.0f) * 0.8f;
        const float Sep = FMath::Abs(static_cast<float>(P1.X - P2.X));
        float TargetZoom = FMath::Clamp(1.30f - Sep / 1800.0f, 1.0f, 1.26f);
        TargetZoom += 0.03f * FMath::Clamp(static_cast<float>(Sim.GetHitFlashTicks()) / 7.0f, 0.0f, 1.0f);
        const float HalfView = 640.0f / TargetZoom;
        const float TargetCenter = FMath::Clamp(MidDesign, HalfView, 1280.0f - HalfView);
        const float Dt = GetWorld() ? FMath::Min(0.05f, GetWorld()->GetDeltaSeconds()) : 0.016f;
        const float K = FMath::Clamp(Dt * 6.0f, 0.0f, 1.0f);
        CamZoomCur = CamZoomCur + (TargetZoom - CamZoomCur) * K;
        CamCenterCur = CamCenterCur + (TargetCenter - CamCenterCur) * K;
        CamZoom = FMath::Clamp(CamZoomCur, 1.0f, 1.32f);
        CamCenterX = FMath::Clamp(CamCenterCur, 640.0f / CamZoom, 1280.0f - 640.0f / CamZoom);
    }
    bWorldPass = true;
    Brush.bCamActive = true;
    Brush.CamZ = CamZoom;
    Brush.CamCX = CamCenterX;

    DrawStage(true);

    if (SuperFlash > 0.0f)
    {
        Rect(0.0f, 0.0f, 1280.0f, 720.0f, FLinearColor(0.0f, 0.0f, 0.03f, 0.42f * SuperFlash));
        for (int32 Line2 = 0; Line2 < 9; ++Line2)
        {
            const float LY = 70.0f + static_cast<float>(Line2) * 70.0f;
            const float Off = FMath::Fmod(FightTime * 900.0f + static_cast<float>(Line2) * 173.0f, 1900.0f) - 300.0f;
            Line(Off, LY, Off + 170.0f, LY - 26.0f, FLinearColor(1.0f, 0.92f, 0.7f, 0.045f * SuperFlash), 2.2f);
        }
    }

    DrawProjectile(Sim.GetProjectile(0));
    DrawProjectile(Sim.GetProjectile(1));
    DrawFighter(0);
    DrawFighter(1);

    // Landing dust puffs.
    for (int32 I = 0; I < 2; ++I)
    {
        if (DustTimer[I] > 0)
        {
            const float T = 1.0f - static_cast<float>(DustTimer[I]) / 12.0f;
            const float DustA = (1.0f - T) * 0.45f;
            const float Spread = 16.0f + T * 44.0f;
            Sprite(6, DustX[I], 554.0f - T * 6.0f, 56.0f + T * 62.0f, FLinearColor(0.80f, 0.85f, 0.95f, DustA * 1.15f));
            PaintCircle(Brush, DustX[I] - Spread * 0.5f, 558.0f - T * 10.0f, 9.0f + T * 8.0f, FLinearColor(0.82f, 0.86f, 0.95f, DustA));
            PaintCircle(Brush, DustX[I] + Spread * 0.5f, 556.0f - T * 6.0f, 7.0f + T * 7.0f, FLinearColor(0.82f, 0.86f, 0.95f, DustA * 0.8f));
        }
    }

    DrawHitEffect();

    bWorldPass = false;
    Brush.bCamActive = false;

    // Red edge vignette when someone is being hit; subtle white flash during hitstop.
    {
        const int32 FlashTicks2 = Sim.GetHitFlashTicks();
        if (FlashTicks2 > 0 && !Sim.WasLastHitBlocked())
        {
            const float EdgeA = 0.018f * static_cast<float>(FMath::Min(7, FlashTicks2 + 1));
            for (int32 Edge = 0; Edge < 3; ++Edge)
            {
                const float EW = 20.0f * static_cast<float>(Edge + 1);
                const float LayerA = EdgeA * (1.0f - static_cast<float>(Edge) * 0.28f);
                Rect(0.0f, 0.0f, EW, 720.0f, FLinearColor(0.85f, 0.06f, 0.10f, LayerA));
                Rect(1280.0f - EW, 0.0f, EW, 720.0f, FLinearColor(0.85f, 0.06f, 0.10f, LayerA));
                Rect(0.0f, 0.0f, 1280.0f, EW * 0.6f, FLinearColor(0.85f, 0.06f, 0.10f, LayerA));
                Rect(0.0f, 720.0f - EW * 0.6f, 1280.0f, EW * 0.6f, FLinearColor(0.85f, 0.06f, 0.10f, LayerA));
            }
        }
        if (Sim.GetHitstopTicks() > 0)
        {
            Rect(0.0f, 0.0f, 1280.0f, 720.0f, FLinearColor(1.0f, 0.96f, 0.88f, 0.035f));
        }
    }

    // ---------------------------------------------------------------- top HUD

    auto DrawHpBar = [&](bool bP1, int32 Health, int32 MaxHealth, int32 Ghost, const FLinearColor& Main, const FLinearColor& GuardColor)
    {
        const float PlateX = bP1 ? 84.0f : 640.0f;
        const float BarX = bP1 ? 104.0f : 648.0f;
        const float BarY = 40.0f;
        const float BarW = 528.0f;
        const float BarH = 24.0f;

        // plate + accent strips
        Rect(PlateX, BarY - 16.0f, 556.0f, 68.0f, FLinearColor(0.012f, 0.018f, 0.045f, 0.66f));
        Rect(PlateX, BarY - 16.0f, 556.0f, 3.0f, A(Main, 0.85f));
        Rect(PlateX, BarY + 49.0f, 556.0f, 3.0f, A(Main, 0.35f));

        // frame
        Rect(BarX - 4.0f, BarY - 4.0f, BarW + 8.0f, BarH + 8.0f, FLinearColor(0.02f, 0.03f, 0.075f, 0.94f));
        Border(BarX - 4.0f, BarY - 4.0f, BarW + 8.0f, BarH + 8.0f, FLinearColor(0.5f, 0.62f, 0.9f, 0.95f), 2.0f);

        const float MaxHp = static_cast<float>(FMath::Max(1, MaxHealth));
        const float Ratio = FMath::Clamp(static_cast<float>(Health) / MaxHp, 0.0f, 1.0f);
        const float GhostRatio = FMath::Clamp(static_cast<float>(Ghost) / MaxHp, 0.0f, 1.0f);
        const bool bLow = Ratio < 0.25f && Health > 0;

        auto DrawFill = [&](float Level, const FLinearColor& Color, float Alpha, float Brightness)
        {
            if (Level <= 0.001f)
            {
                return;
            }
            const float Wd = BarW * Level;
            const float X0 = bP1 ? BarX : (BarX + BarW - Wd);
            const FLinearColor Base(Color.R * Brightness, Color.G * Brightness, Color.B * Brightness, Alpha);
            Rect(X0, BarY, Wd, BarH, Base);
            Rect(X0, BarY, Wd, BarH * 0.30f, FLinearColor(1.0f, 1.0f, 1.0f, 0.26f * Alpha));
            Rect(X0, BarY + BarH * 0.66f, Wd, BarH * 0.34f, FLinearColor(0.0f, 0.0f, 0.0f, 0.32f * Alpha));
            Rect(X0 + Wd - 3.0f, BarY, 3.0f, BarH, FLinearColor(1.0f, 1.0f, 1.0f, 0.35f * Alpha));
        };

        DrawFill(GhostRatio, FLinearColor(1.0f, 0.55f, 0.25f), 0.88f, 1.0f);
        const float LowPulse = bLow ? (0.82f + 0.18f * FMath::Sin(FightTime * 16.0f)) : 1.0f;
        DrawFill(Ratio, Main, 1.0f, LowPulse);
        if (bLow)
        {
            const float Pulse2 = 0.5f + 0.5f * FMath::Sin(FightTime * 16.0f);
            const float Wd = BarW * Ratio;
            const float X0 = bP1 ? BarX : (BarX + BarW - Wd);
            Rect(X0, BarY, Wd, BarH, FLinearColor(1.0f, 0.12f, 0.16f, 0.20f + 0.22f * Pulse2));
        }

        for (int32 Tick = 1; Tick < 4; ++Tick)
        {
            Rect(BarX + BarW * static_cast<float>(Tick) / 4.0f - 0.75f, BarY, 1.5f, BarH, FLinearColor(0.0f, 0.0f, 0.02f, 0.55f));
        }
        {
            const float Sweep = FMath::Fmod(FightTime * 0.42f + (bP1 ? 0.0f : 0.5f), 1.0f);
            const float SX = BarX - 40.0f + (BarW + 80.0f) * Sweep;
            const float SX0 = FMath::Max(BarX, SX);
            const float SX1 = FMath::Min(BarX + BarW, SX + 36.0f);
            if (SX1 > SX0)
            {
                Rect(SX0, BarY, SX1 - SX0, BarH, FLinearColor(1.0f, 1.0f, 1.0f, 0.075f));
            }
        }
        Rect(BarX, BarY, BarW, 2.0f, FLinearColor(1.0f, 1.0f, 1.0f, 0.16f));

        // guard bar (slim) under the HP bar
        const float GY = BarY + 33.0f;
        const float GW = 264.0f;
        const float GX = bP1 ? BarX : (BarX + BarW - GW);
        const float G = FMath::Clamp((bP1 ? P1.GuardMeter : P2.GuardMeter) / 100.0f, 0.0f, 1.0f);
        Rect(GX, GY, GW, 7.0f, FLinearColor(0.02f, 0.03f, 0.06f, 0.85f));
        Rect(bP1 ? GX : GX + GW * (1.0f - G), GY, GW * G, 7.0f, GuardColor);
        Rect(GX, GY, GW, 2.0f, FLinearColor(1.0f, 1.0f, 1.0f, 0.22f));
        if (bP1)
        {
            Text(TEXT("GUARD"), GX + GW + 8.0f, GY - 4.0f, 0.56f, Muted, FontSmall);
        }
        else
        {
            Text(TEXT("GUARD"), GX - 46.0f, GY - 4.0f, 0.56f, Muted, FontSmall);
        }
    };

    DrawHpBar(true, P1.Health, P1.MaxHealth, GhostHealth[0], P1Color, Cyan);
    DrawHpBar(false, P2.Health, P2.MaxHealth, GhostHealth[1], P2Color, Magenta);

    // names + HP numbers
    Text(FString::Printf(TEXT("P1  %s"), ANSI_TO_TCHAR(C1.Name)), 104.0f, 12.0f, 1.05f, P1Color, FontMedium);
    Text(FString::Printf(TEXT("%d / %d"), P1.Health, P1.MaxHealth), 566.0f, 88.0f, 0.66f, Muted, FontSmall);
    TextCentered(FString::Printf(TEXT("%s  AI"), ANSI_TO_TCHAR(C2.Name)), 1192.0f, 12.0f, 1.05f, P2Color, FontMedium);
    Text(FString::Printf(TEXT("%d / %d"), P2.Health, P2.MaxHealth), 656.0f, 88.0f, 0.66f, Muted, FontSmall);

    // round timer medallion
    const int32 SecondsLeft = FMath::Max(0, (Sim.GetTimeLeftTicks() + 59) / 60);
    PaintCircle(Brush, 640.0f, 66.0f, 41.0f, FLinearColor(0.012f, 0.02f, 0.05f, 0.94f));
    PaintRing(Brush, 640.0f, 66.0f, 41.0f, FLinearColor(0.55f, 0.68f, 0.95f, 0.95f), 3.0f, 28);
    PaintRing(Brush, 640.0f, 66.0f, 35.0f, A(Cream, 0.22f), 1.5f, 28);
    TextCentered(FString::Printf(TEXT("%02d"), SecondsLeft), 640.0f, 40.0f, 1.9f, SecondsLeft <= 10 ? Bad : Cream, FontLarge);
    TextCentered(FString::Printf(TEXT("ROUND %d"), Sim.GetRoundNumber()), 640.0f, 114.0f, 0.8f, Muted, FontSmall);

    // round win pips (diamonds)
    for (int32 Win = 0; Win < 2; ++Win)
    {
        if (Win < Sim.GetRoundWins(0))
        {
            PaintCircle(Brush, 590.0f - static_cast<float>(Win) * 16.0f, 84.0f, 6.0f, P1Color);
            PaintCircle(Brush, 590.0f - static_cast<float>(Win) * 16.0f, 84.0f, 2.6f, Cream);
        }
        if (Win < Sim.GetRoundWins(1))
        {
            PaintCircle(Brush, 690.0f + static_cast<float>(Win) * 16.0f, 84.0f, 6.0f, P2Color);
            PaintCircle(Brush, 690.0f + static_cast<float>(Win) * 16.0f, 84.0f, 2.6f, Cream);
        }
    }

    // ---------------------------------------------------------------- power gauges
    auto DrawPower = [&](bool bP1, int32 Meter, const FLinearColor& Color)
    {
        const float Wm = 420.0f;
        const float X = bP1 ? 96.0f : (1280.0f - 96.0f - Wm);
        const float Y = 672.0f;
        const float R = FMath::Clamp(static_cast<float>(Meter) / 100.0f, 0.0f, 1.0f);
        const bool bReady = Meter >= 50;
        const float Pulse = 0.75f + 0.25f * FMath::Sin(FightTime * 8.0f);

        Rect(X - 4.0f, Y - 4.0f, Wm + 8.0f, 26.0f, FLinearColor(0.012f, 0.018f, 0.045f, 0.85f));
        Border(X - 4.0f, Y - 4.0f, Wm + 8.0f, 26.0f, FLinearColor(0.42f, 0.55f, 0.85f, 0.9f), 1.6f);
        const float FillW = Wm * R;
        const float FX = bP1 ? X : (X + Wm - FillW);
        const FLinearColor Fill = bReady ? Color : FLinearColor(Color.R * 0.42f, Color.G * 0.42f, Color.B * 0.42f, 1.0f);
        Rect(FX, Y, FillW, 18.0f, Fill);
        Rect(FX, Y, FillW, 5.0f, FLinearColor(1.0f, 1.0f, 1.0f, 0.30f));
        Rect(FX, Y + 12.0f, FillW, 6.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.28f));
        for (int32 Seg = 1; Seg < 10; ++Seg)
        {
            Rect(X + Wm * static_cast<float>(Seg) / 10.0f - 0.5f, Y, 1.0f, 18.0f, FLinearColor(0.0f, 0.0f, 0.0f, 0.40f));
        }
        // 50-meter notch
        Rect(X + Wm * 0.5f - 1.0f, Y - 4.0f, 2.0f, 26.0f, FLinearColor(1.0f, 0.9f, 0.5f, 0.85f));
        if (bReady)
        {
            Rect(X - 4.0f, Y + 22.0f, Wm + 8.0f, 3.0f, A(Color, 0.35f * Pulse));
        }
        const FString Label = bReady ? FString::Printf(TEXT("POWER %d   SPECIAL READY [L]"), Meter) : FString::Printf(TEXT("POWER %d"), Meter);
        if (bP1)
        {
            Text(Label, X, Y - 20.0f, 0.76f, bReady ? Color : Muted, FontSmall);
        }
        else
        {
            TextCentered(Label, X + Wm, Y - 20.0f, 0.76f, bReady ? Color : Muted, FontSmall);
        }
    };
    DrawPower(true, P1.Meter, Cyan);
    DrawPower(false, P2.Meter, Magenta);
    Text(TEXT("A/D MOVE   W JUMP   S GUARD   J LIGHT   K HEAVY   U THROW   L SPECIAL"), 640.0f, 707.0f, 0.60f, Muted, FontSmall);

    // Training-style frame readout for P1: startup / active / recovery and hitstop.
    {
        FString PhaseText;
        FLinearColor PhaseColor = Muted;
        if (P1.State == FightCore::ActorState::Attacking)
        {
            const FightCore::MoveData& Move = C1.GetMove(P1.CurrentMove);
            if (P1.MoveFrame < Move.Startup)
            {
                PhaseText = FString::Printf(TEXT("%s  STARTUP %d/%d"), ANSI_TO_TCHAR(Move.Name), P1.MoveFrame, Move.Startup);
                PhaseColor = Amber;
            }
            else if (P1.MoveFrame < Move.Startup + Move.Active)
            {
                PhaseText = FString::Printf(TEXT("%s  ACTIVE %d/%d"), ANSI_TO_TCHAR(Move.Name), P1.MoveFrame - Move.Startup, Move.Active);
                PhaseColor = Good;
            }
            else
            {
                PhaseText = FString::Printf(TEXT("%s  RECOVERY %d/%d"), ANSI_TO_TCHAR(Move.Name), P1.MoveFrame - Move.Startup - Move.Active, Move.Recovery);
                PhaseColor = Bad;
            }
        }
        else if (P1.State == FightCore::ActorState::Hitstun)
        {
            PhaseText = FString::Printf(TEXT("HITSTUN %d"), P1.StateTimer);
            PhaseColor = Bad;
        }
        else if (P1.State == FightCore::ActorState::Blockstun)
        {
            PhaseText = FString::Printf(TEXT("BLOCKSTUN %d"), P1.StateTimer);
            PhaseColor = Cyan;
        }
        else if (P1.State == FightCore::ActorState::Knockdown)
        {
            PhaseText = FString::Printf(TEXT("KNOCKDOWN %d"), P1.StateTimer);
            PhaseColor = Muted;
        }
        else
        {
            PhaseText = TEXT("READY");
        }
        if (Sim.GetHitstopTicks() > 0)
        {
            PhaseText += FString::Printf(TEXT("   HITSTOP %d"), Sim.GetHitstopTicks());
            PhaseColor = Cream;
        }
        Rect(64.0f, 620.0f, 430.0f, 22.0f, FLinearColor(0.012f, 0.018f, 0.045f, 0.62f));
        Rect(64.0f, 620.0f, 3.0f, 22.0f, A(PhaseColor, 0.9f));
        Text(PhaseText, 74.0f, 622.0f, 0.74f, PhaseColor, FontSmall);
    }

    // "FIGHT!" banner at the start of each round.
    if (Sim.GetPhase() == FightCore::MatchPhase::Fighting)
    {
        const int32 SinceRoundStart = FightCore::RoundTicks - Sim.GetTimeLeftTicks();
        if (SinceRoundStart < 42 && SinceRoundStart >= 0)
        {
            const float T = static_cast<float>(SinceRoundStart) / 42.0f;
            const float Pop = 1.0f + (1.0f - FMath::Min(1.0f, T * 3.0f)) * 0.8f;
            const float Fade = 1.0f - FMath::Clamp((T - 0.55f) / 0.45f, 0.0f, 1.0f);
            TextCentered(TEXT("FIGHT!"), 640.0f, 250.0f, 3.0f * Pop, A(Amber, Fade), FontLarge);
        }
    }

    // Combo counters.
    if (Sim.GetComboTimer(0) > 0 && Sim.GetComboCount(0) >= 2)
    {
        const float Pop = 1.0f + 0.35f * FMath::Clamp((Sim.GetComboTimer(0) - 48.0f) / 12.0f, 0.0f, 1.0f);
        Text(FString::Printf(TEXT("%d HIT COMBO"), Sim.GetComboCount(0)), 100.0f, 136.0f, 1.5f * Pop, P1Color, FontMedium);
    }
    if (Sim.GetComboTimer(1) > 0 && Sim.GetComboCount(1) >= 2)
    {
        const float Pop = 1.0f + 0.35f * FMath::Clamp((Sim.GetComboTimer(1) - 48.0f) / 12.0f, 0.0f, 1.0f);
        TextCentered(FString::Printf(TEXT("%d HIT COMBO"), Sim.GetComboCount(1)), 1180.0f, 136.0f, 1.5f * Pop, P2Color, FontMedium);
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
