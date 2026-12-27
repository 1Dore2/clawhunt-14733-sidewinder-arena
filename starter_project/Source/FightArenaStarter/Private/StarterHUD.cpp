#include "StarterHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "StarterGameMode.h"

void AStarterHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !GEngine || !GetWorld())
    {
        return;
    }

    UFont* FontMedium = GEngine->GetMediumFont();
    UFont* FontSmall = GEngine->GetSmallFont();
    const float ViewWidth = static_cast<float>(Canvas->SizeX);
    const float ViewHeight = static_cast<float>(Canvas->SizeY);
    const float Scale = FMath::Min(ViewWidth / 1280.0f, ViewHeight / 720.0f);
    const float OffsetX = (ViewWidth - 1280.0f * Scale) * 0.5f;
    const float OffsetY = (ViewHeight - 720.0f * Scale) * 0.5f;

    // Flat background so the starter window is readable even without any asset or map setup.
    DrawRect(FLinearColor(0.02f, 0.03f, 0.07f, 1.0f), 0.0f, 0.0f, ViewWidth, ViewHeight);

    auto Text = [&](const FString& Value, float X, float Y, float FontScale, const FLinearColor& Color, UFont* Font)
    {
        DrawText(Value, Color, OffsetX + X * Scale, OffsetY + Y * Scale, Font, FontScale * Scale, false);
    };

    float Elapsed = 0.0f;
    if (AStarterGameMode* GameMode = Cast<AStarterGameMode>(GetWorld()->GetAuthGameMode()))
    {
        Elapsed = GameMode->GetElapsedSeconds();
    }

    Text(TEXT("SIDEWINDER ARENA - STARTER PROJECT"), 80.0f, 70.0f, 1.7f, FLinearColor(0.96f, 0.93f, 0.83f, 1.0f), FontMedium);
    Text(FString::Printf(TEXT("Elapsed: %.1f s (raw delta, NOT the required fixed 60 Hz step)"), Elapsed), 80.0f, 120.0f, 0.9f, FLinearColor(0.56f, 0.64f, 0.76f, 1.0f), FontSmall);
    Text(TEXT("TODO checklist (see task_brief.md for the full rules):"), 80.0f, 170.0f, 1.0f, FLinearColor(0.06f, 0.78f, 0.95f, 1.0f), FontMedium);
    Text(TEXT("R-01 rounds / best of three          R-06 states and arena bounds"), 80.0f, 205.0f, 0.85f, FLinearColor(0.85f, 0.88f, 0.95f, 1.0f), FontSmall);
    Text(TEXT("R-02 meter and specials              R-07 three AI difficulty levels"), 80.0f, 230.0f, 0.85f, FLinearColor(0.85f, 0.88f, 0.95f, 1.0f), FontSmall);
    Text(TEXT("R-03 guard / chip / guard break      R-08 deterministic 60 Hz step"), 80.0f, 255.0f, 0.85f, FLinearColor(0.85f, 0.88f, 0.95f, 1.0f), FontSmall);
    Text(TEXT("R-04 combo and cancel scaling        R-09 screens and HUD feedback"), 80.0f, 280.0f, 0.85f, FLinearColor(0.85f, 0.88f, 0.95f, 1.0f), FontSmall);
    Text(TEXT("R-05 throw and knockdown             R-10 robustness and restart"), 80.0f, 305.0f, 0.85f, FLinearColor(0.85f, 0.88f, 0.95f, 1.0f), FontSmall);
    Text(TEXT("Reference implementation: ../reference_project (FightCore + FightGameMode + FightHUD)."), 80.0f, 360.0f, 0.8f, FLinearColor(0.56f, 0.64f, 0.76f, 1.0f), FontSmall);
}