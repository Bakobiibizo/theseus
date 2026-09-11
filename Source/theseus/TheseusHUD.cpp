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
    if (Mode->BombFlash > 0) { DrawRect(FLinearColor(.4f, .8f, 1.f, Mode->BombFlash), 0, 0, W, H); }
    DrawRect(Ink, 0, 0, W, 70 * S);
    DrawRect(Mint.CopyWithNewOpacity(.35f), 24 * S, 69 * S, W - 48 * S, S);
    Text(TEXT("THESEUS"), 26, 15, White, 1.6f);
    Text(TEXT("RECOVER. REBUILD. KEEP FLYING."), 27, 46, Muted, .7f);
    Text(TEXT("HULL"), 380, 16, Muted, .8f);
    for (int32 Index = 0; Index < 1; ++Index)
    { DrawRect(Index < Mode->Hull ? Mint : FLinearColor(.12f, .17f, .2f), (380 + Index * 30) * S, 40 * S, 23 * S, 8 * S); }
    Text(TEXT("WEAPON SLOTS"), 530, 16, Muted, .8f);
    for (int32 Index = 0; Index < 4; ++Index)
    { DrawRect(Mode->Loadout.Slots[Index] ? Mode->WeaponColor(Mode->Loadout.Types[Index]) : FLinearColor(.12f, .17f, .2f), (530 + Index * 31) * S, 38 * S, 23 * S, 13 * S); }
    Text(FString::Printf(TEXT("BLASTER %d/2"), Mode->Loadout.Parts), 720, 9, Mint, .7f);
    Text(FString::Printf(TEXT("LASER   %d/2"), Mode->Loadout.LaserParts), 720, 28, Mode->WeaponColor(ETheseusWeapon::Laser), .7f);
    Text(FString::Printf(TEXT("MISSILE %d/2"), Mode->Loadout.MissileParts), 720, 47, Mode->WeaponColor(ETheseusWeapon::Missile), .7f);
    Text(FString::Printf(TEXT("SCORE %05d"), Mode->Score), 920, 15, White, .9f);
    Text(FString::Printf(TEXT("BEST  %05d"), Mode->BestScore), 920, 40, Muted, .7f);
    Text(FString::Printf(TEXT("B: BOMB %d  %d/8"), Mode->Bombs, Mode->BombParts), 1010, 44, Mint, .7f);
    Text(FString::Printf(TEXT("%02d:%02d"), int32(Mode->RunTime) / 60, int32(Mode->RunTime) % 60), 1160, 30, White, 1.f);
    DrawRect(Ink, 0, H - 42 * S, W, 42 * S);
    DrawText(TEXT("WASD / ARROWS   MOVE     SPACE / CLICK   FIRE     B   BOMB     P / ESC   PAUSE     M   AUDIO"), Muted, 26 * S, H - 27 * S, GEngine->GetMediumFont(), .8f * S);
    Text(Mode->bBossSpawned ? TEXT("WARDEN") : FString::Printf(TEXT("SECTOR %d / 4"), Mode->Sector), 1080, 650, Mint, .8f);
    if (IsValid(Mode->Boss) && !Mode->Boss->IsActorBeingDestroyed() && !Mode->bGameOver)
    {
        Text(TEXT("THE WARDEN"), 490, 119, White, .8f);
        DrawRect(Ink, 390 * S, 143 * S, 500 * S, 8 * S);
        DrawRect(FLinearColor(1.f, .3f, .25f), 390 * S, 143 * S, 500 * S * FMath::Clamp(Mode->Boss->Health / Mode->BossMaxHealth, 0.f, 1.f), 8 * S);
    }
    if (Mode->ToastTime > 0 && !Mode->bGameOver)
    {
        float TW, TH;
        GetTextSize(Mode->Toast, TW, TH, GEngine->GetMediumFont(), .85f * S);
        DrawText(Mode->Toast, Mint, (W - TW) * .5f, 88 * S, GEngine->GetMediumFont(), .85f * S);
    }
    if (Mode->bTitle || Mode->bPaused || Mode->bGameOver)
    {
        DrawRect(FLinearColor(.008f, .018f, .03f, .88f), 0, 70 * S, W, H - 112 * S);
        if (Mode->bTitle)
        {
            Text(TEXT("THESEUS"), 410, 205, White, 3.f);
            Text(TEXT("HOW MUCH OF YOU WILL MAKE IT HOME?"), 410, 276, Mint, 1.f);
            Text(TEXT("Cross four sectors. Defeat the Warden."), 410, 324, White, .9f);
            Text(TEXT("Two matching parts build a weapon. Hits tear it away."), 410, 356, Muted, .85f);
            Text(TEXT("BLASTER: rapid   LASER: piercing   MISSILE: homing"), 410, 390, Muted, .8f);
            Text(TEXT("FULL: UPGRADE OR SALVAGE 8 PARTS FOR A BOMB [B]"), 410, 417, Mint, .75f);
            Text(TEXT("ENTER  /  LAUNCH"), 410, 449, White, 1.4f);
        }
        else if (Mode->bPaused)
        {
            Text(TEXT("HOLDING POSITION"), 410, 258, White, 2.f);
            Text(TEXT("P / ESC  /  RESUME"), 410, 342, Mint, 1.2f);
            Text(TEXT("R  /  RESTART RUN"), 410, 394, White, 1.f);
        }
        else
        {
            Text(Mode->bVictory ? TEXT("YOU MADE IT HOME.") : TEXT("THE SHIP IS LOST."), 410, 240, White, 2.f);
            Text(Mode->bVictory ? TEXT("EVERY PIECE CHANGED. YOU KEPT FLYING.") : TEXT("THE NEXT ONE STARTS WITH YOU."), 410, 298, Muted, .9f);
            Text(FString::Printf(TEXT("SCORE %d   /   BEST %d"), Mode->Score, Mode->BestScore), 410, 351, Mint, 1.2f);
            Text(FString::Printf(TEXT("%d KILLS   /   %d:%02d FLIGHT TIME"), Mode->Kills, int32(Mode->RunTime) / 60, int32(Mode->RunTime) % 60), 410, 391, Muted, .9f);
            Text(TEXT("ENTER / R  /  FLY AGAIN"), 410, 449, White, 1.25f);
        }
        Text(Mode->bMuted ? TEXT("M  /  AUDIO OFF") : TEXT("M  /  AUDIO ON"), 410, 511, Muted, .8f);
        Text(TEXT("Q  /  EXIT (STANDALONE)"), 410, 544, Muted, .8f);
    }
}
