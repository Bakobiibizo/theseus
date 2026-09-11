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
            Text(TEXT("THESEUS"), 190, 174, White, 3.f);
            Text(TEXT("HOW MUCH OF YOU WILL MAKE IT HOME?"), 190, 248, Mint, .85f);
            Text(TEXT("Cross four sectors. Defeat the Warden."), 190, 299, White, .85f);
            Text(TEXT("Two matching parts build a weapon."), 190, 333, Muted, .8f);
            Text(TEXT("Hits tear it away. Keep rebuilding."), 190, 362, Muted, .8f);
            Text(TEXT("8 surplus parts earn a screen-clearing bomb."), 190, 400, Mint, .75f);
            Text(TEXT("ENTER  /  LAUNCH"), 190, 457, White, 1.4f);
        }
        if (Mode->bTitle || Mode->bPaused)
        {
            const float X = Mode->bTitle ? 760.f : 800.f;
            Text(TEXT("CONTROLS"), X, 185, Mint, 1.1f);
            Text(TEXT("WASD / ARROWS   Move"), X, 230, White, .85f);
            Text(TEXT("SPACE / L-CLICK Fire"), X, 265, White, .85f);
            Text(TEXT("B              Use bomb"), X, 300, White, .85f);
            Text(TEXT("P / ESC        Pause / resume"), X, 335, White, .85f);
            Text(TEXT("M              Toggle audio"), X, 370, White, .85f);
            Text(TEXT("ENTER          Launch / replay"), X, 405, White, .85f);
            Text(TEXT("R              Restart when paused"), X, 440, Muted, .75f);
            Text(TEXT("               or on results"), X, 462, Muted, .75f);
            Text(TEXT("Q              Quit from menus"), X, 495, Muted, .75f);

        }
        if (Mode->bPaused)
        {
            Text(TEXT("HOLDING POSITION"), 190, 258, White, 2.f);
            Text(TEXT("P / ESC  /  RESUME"), 190, 342, Mint, 1.2f);
            Text(TEXT("R  /  RESTART RUN"), 190, 394, White, 1.f);
        }
        else if (Mode->bGameOver)
        {
            Text(Mode->bVictory ? TEXT("YOU MADE IT HOME.") : TEXT("THE SHIP IS LOST."), 410, 240, White, 2.f);
            Text(Mode->bVictory ? TEXT("EVERY PIECE CHANGED. YOU KEPT FLYING.") : TEXT("THE NEXT ONE STARTS WITH YOU."), 410, 298, Muted, .9f);
            Text(FString::Printf(TEXT("SCORE %d   /   BEST %d"), Mode->Score, Mode->BestScore), 410, 351, Mint, 1.2f);
            Text(FString::Printf(TEXT("%d KILLS   /   %d:%02d FLIGHT TIME"), Mode->Kills, int32(Mode->RunTime) / 60, int32(Mode->RunTime) % 60), 410, 391, Muted, .9f);
            Text(TEXT("ENTER / R  /  FLY AGAIN"), 410, 449, White, 1.25f);
        }
        if (!Mode->bTitle)
        {
        Text(Mode->bMuted ? TEXT("M  /  AUDIO OFF") : TEXT("M  /  AUDIO ON"), 410, 511, Muted, .8f);
        Text(TEXT("Q  /  EXIT (STANDALONE)"), 410, 544, Muted, .8f);
        }
    }
}
