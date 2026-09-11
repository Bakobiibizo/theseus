#include "TheseusHUD.h"
#include "TheseusGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"

void ATheseusHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>();
    if (!Canvas || !Mode) { return; }
    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;
    const float S = FMath::Min(W / 1280.f, H / 720.f);
    const FLinearColor Ink(.025f, .045f, .07f, .96f);
    const FLinearColor Muted(.42f, .55f, .64f);
    const FLinearColor White(.85f, .92f, .96f);
    const FLinearColor Mint(.3f, .95f, .78f);
    auto Text = [&](const FString& Value, float X, float Y, FLinearColor Color, float Scale = 1.f)
    { DrawText(Value, Color, X * S, Y * S, GEngine->GetMediumFont(), Scale * S); };
    // Deterministic, slowly scrolling star field. Canvas keeps the visual inexpensive.
    for (int32 Index = 0; Index < 95; ++Index)
    {
        const float X = FMath::Frac(Index * .6180339f) * W;
        const float Y = FMath::Fmod(Index * 83.f + Mode->RunTime * (9.f + Index % 3 * 10.f), H);
        const float Bright = .15f + (Index % 4) * .09f;
        DrawRect(FLinearColor(Bright * .7f, Bright * .85f, Bright, .8f), X, Y, (Index % 5 == 0 ? 2 : 1) * S, 2 * S);
    }
    DrawRect(Ink, 0, 0, W, 70 * S);
    DrawRect(Mint.CopyWithNewOpacity(.35f), 24 * S, 69 * S, W - 48 * S, S);
    Text(TEXT("THESEUS"), 26, 15, White, 1.6f);
    Text(TEXT("RECOVER. REBUILD. KEEP FLYING."), 27, 46, Muted, .7f);
    Text(TEXT("HULL"), 380, 16, Muted, .8f);
    for (int32 Index = 0; Index < 3; ++Index)
    { DrawRect(Index < Mode->Hull ? Mint : FLinearColor(.12f, .17f, .2f), (380 + Index * 30) * S, 40 * S, 23 * S, 8 * S); }
    Text(TEXT("WEAPON SLOTS"), 530, 16, Muted, .8f);
    for (int32 Index = 0; Index < 4; ++Index)
    { DrawRect(Mode->Loadout.Slots[Index] ? Mint : FLinearColor(.12f, .17f, .2f), (530 + Index * 31) * S, 38 * S, 23 * S, 13 * S); }
    Text(FString::Printf(TEXT("PARTS  %d / 2"), Mode->Loadout.Parts), 720, 30, Mint, 1.f);
    Text(FString::Printf(TEXT("KILLS  %02d"), Mode->Kills), 930, 30, White, 1.f);
    Text(FString::Printf(TEXT("%02d:%02d"), int32(Mode->RunTime) / 60, int32(Mode->RunTime) % 60), 1160, 30, White, 1.f);
    DrawRect(Ink, 0, H - 42 * S, W, 42 * S);
    DrawText(TEXT("WASD / ARROWS   MOVE       SPACE / CLICK   FIRE       R   RESTART       M   AUDIO"), Muted, 26 * S, H - 27 * S, GEngine->GetMediumFont(), .8f * S);
    if (Mode->ToastTime > 0 && !Mode->bGameOver)
    {
        float TW, TH;
        GetTextSize(Mode->Toast, TW, TH, GEngine->GetMediumFont(), .85f * S);
        DrawText(Mode->Toast, Mint, (W - TW) * .5f, 88 * S, GEngine->GetMediumFont(), .85f * S);
    }
    if (Mode->bGameOver)
    {
        DrawRect(FLinearColor(.008f, .018f, .03f, .88f), 0, 70 * S, W, H - 112 * S);
        Text(TEXT("THE SHIP IS LOST."), 435, 258, White, 2.f);
        Text(TEXT("THE NEXT ONE STARTS WITH YOU."), 439, 312, Muted, 1.f);
        Text(FString::Printf(TEXT("%d KILLS   /   %d SECONDS SURVIVED"), Mode->Kills, int32(Mode->RunTime)), 439, 363, Mint, 1.f);
        Text(TEXT("PRESS R TO REBUILD"), 439, 419, White, 1.25f);
    }
}
