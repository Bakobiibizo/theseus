#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "TheseusSaveGame.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

void ATheseusGameMode::ChangeMusic(USoundWave* Track, float FadeSeconds)
{
    // Stop any older fade before starting another transition (e.g. rapid replay).
    if (IsValid(FadingMusicComponent)) { FadingMusicComponent->Stop(); }
    FadingMusicComponent = nullptr;
    if (IsValid(MusicComponent))
    {
        MusicComponent->SetPaused(false);
        MusicComponent->bAutoDestroy = true;
        if (FadeSeconds > 0.f)
        {
            FadingMusicComponent = MusicComponent;
            MusicComponent->FadeOut(FadeSeconds, 0.f);
        }
        else { MusicComponent->Stop(); }
    }
    CurrentMusic = Track;
    MusicComponent = Track ? UGameplayStatics::SpawnSound2D(this, Track, bMuted ? 0.f : .2f,
        1.f, 0.f, nullptr, false, false) : nullptr;
    if (MusicComponent && FadeSeconds > 0.f) { MusicComponent->FadeIn(FadeSeconds, 1.f); }
}

void ATheseusGameMode::LoadProgress()
{
    const TCHAR* Slot = bSmokeTest ? TEXT("TheseusAutomation") : TEXT("TheseusProgress");
    if (auto* Save = Cast<UTheseusSaveGame>(UGameplayStatics::LoadGameFromSlot(Slot, 0)))
    { BestScore = FMath::Max(0, Save->BestScore); bMuted = Save->bMuted; }
}

void ATheseusGameMode::SaveProgress()
{
    auto* Save = Cast<UTheseusSaveGame>(UGameplayStatics::CreateSaveGameObject(UTheseusSaveGame::StaticClass()));
    Save->BestScore = BestScore;
    Save->bMuted = bMuted;
    const TCHAR* Slot = bSmokeTest ? TEXT("TheseusAutomation") : TEXT("TheseusProgress");
    if (!UGameplayStatics::SaveGameToSlot(Save, Slot, 0))
    { UE_LOG(LogTemp, Warning, TEXT("THESEUS: Local progress could not be saved")); }
}

void ATheseusGameMode::TogglePause()
{
    if (bTitle || bGameOver) { return; }
    bPaused = !bPaused;
    if (IsValid(MusicComponent)) { MusicComponent->SetPaused(bPaused); }
    if (IsValid(FadingMusicComponent)) { FadingMusicComponent->SetPaused(bPaused); }
}

void ATheseusGameMode::EndRun(bool Victory)
{
    if (bGameOver) { return; }
    bGameOver = true;
    bVictory = Victory;
    bPaused = false;
    if (IsValid(Player)) { Player->StopExhaust(); }
    if (Victory) { Score += 5000 + Hull * 500; }
    BestScore = FMath::Max(BestScore, Score);
    SaveProgress();
    ChangeMusic(Victory ? EndingSound.Get() : DefeatSound.Get(), .25f);
}

void ATheseusGameMode::AdvanceRun(float DeltaSeconds)
{
    if (!IsPlaying()) { return; }
    RunTime += DeltaSeconds;
    SpawnCountdown -= DeltaSeconds;
    const int32 NextSector = FMath::Min(4, 1 + int32(RunTime / FMath::Max(15.f, SectorDuration)));
    if (NextSector != Sector)
    {
        Sector = NextSector;
        Invulnerability = 2.f;

        Toast = FString::Printf(TEXT("SECTOR %d"), Sector);
        ToastTime = 4.f;
    }
    if (!bBossSpawned && RunTime >= 4 * FMath::Max(15.f, SectorDuration))
    {
        bBossSpawned = true;
        ChangeMusic(BossMusic);
        Boss = SpawnEnemy(ETheseusEnemy::Boss, FVector(0, 465, 5));
        Boss->bEntering = true;
        Boss->Health = BossMaxHealth; Boss->Radius = 65;
        Boss->Velocity = FVector::ZeroVector; Boss->Lifetime = 3600;
        Boss->PlayAnimation(BossAnimation, 36, 0, FVector2D(170, 170), false, 6);
        AddEnemyExhaust(Boss);
        Boss->FireCountdown = 3.f;
        Invulnerability = 3.f;

        Toast = TEXT("THE WARDEN / WATCH THE GLOWING GUNS"); ToastTime = 5.f;
        SpawnCountdown = 6.f;
    }
    if (SpawnCountdown <= 0)
    {
        const int32 EnemyType = Sector == 1 ? (Random.FRand() < .25f ? 1 : 0) : Random.RandRange(0, 2);
        const auto Pattern = EnemyType == 0 && Sector > 1 ? static_cast<ETheseusPattern>(Random.RandRange(0, 2)) : ETheseusPattern::Aimed;
        const int32 Mounts = Sector >= 4 && MaxEnemyMounts >= 4 ? 4 : Sector >= 3 && MaxEnemyMounts >= 2 ? 2 : 1;
        SpawnEnemy(static_cast<ETheseusEnemy>(EnemyType), FVector(Random.FRandRange(-470, 470), 290, 5), Mounts, Pattern);
        SpawnCountdown = bBossSpawned ? 6.f : FMath::Max(.7f, SpawnInterval - (Sector - 1) * .4f);
    }
}

void ATheseusGameMode::UpdateBoss(ATheseusEntity* Enemy, float DeltaSeconds)
{
    if (Enemy->bEntering)
    {
        FVector Position = Enemy->GetActorLocation();
        Position.Y = FMath::FInterpConstantTo(Position.Y, 120.f, DeltaSeconds, 120.f);
        Enemy->SetActorLocation(Position);
        Enemy->SetAnimationFrame(int32(Enemy->Age * 10.f) % 12);
        Enemy->bEntering = Position.Y > 120.f;
        return;
    }
    if (Enemy->Age >= Enemy->AttackLockUntil)
    {
        const float X = FMath::FInterpConstantTo(Enemy->GetActorLocation().X, FMath::Sin(Enemy->Age * .45f) * 270, DeltaSeconds, 100.f);
        Enemy->SetActorLocation(FVector(X, 120, 5));
    }
    Enemy->FireCountdown -= DeltaSeconds;
    // The authored 6x6 atlas has Idle, Charge, Fire, and Recover tags.
    const float AttackAge = Enemy->Age - (Enemy->AttackLockUntil - 1.45f);
    int32 Frame = int32(Enemy->Age * 10.f) % 12;
    if (Enemy->AttackNumber > 0 && AttackAge < 2.2f)
    {
        if (AttackAge < .95f) { Frame = 12 + FMath::Clamp(int32(AttackAge / .95f * 12), 0, 11); }
        else if (AttackAge < 1.35f) { Frame = 24 + FMath::Clamp(int32((AttackAge - .95f) / .4f * 3), 0, 2); }
        else { Frame = 27 + FMath::Clamp(int32((AttackAge - 1.35f) / .85f * 9), 0, 8); }
    }
    Enemy->SetAnimationFrame(Frame);
    if (Enemy->FireCountdown > 0) { return; }
    ++Enemy->AttackNumber;
    Enemy->SetAnimationFrame(12);
    const bool Enraged = Enemy->Health < BossMaxHealth * .5f;
    const FVector Origin = Enemy->GetActorLocation() + FVector(0, -75, 1);
    const FVector Aim = (Player->GetActorLocation() - Origin).GetSafeNormal2D() * (Enraged ? 230.f : 180.f);
    for (int32 Index = -2; Index <= 2; ++Index)
    {
        auto* Shot = SpawnEntity(ETheseusEntity::EnemyShot, Origin);
        Shot->Velocity = Aim.RotateAngleAxis(Index * 18.f, FVector::UpVector);
    }
    for (int32 Lane = 0; Lane < (Enraged ? 2 : 1); ++Lane)
    {
        const float X = Origin.X + (Enraged ? (Lane == 0 ? -54.f : 54.f) : 0.f);
        const float Length = Origin.Y + 310.f;
        auto* Warning = SpawnEntity(ETheseusEntity::Telegraph, FVector(X, Origin.Y - Length * .5f, -5));
        Warning->BeamLength = Length;
        Warning->Lifetime = 1.45f;
        Warning->BeamAnimation = BossLaserAnimation;
        Warning->BeamAnimationYaw = 180.f;
        Warning->BeamDelay = .7f;
        Warning->BeamAnimationRate = 32.f;
        Warning->BeamHoldFrame = 8;
        Warning->BeginLaserCharge(FLinearColor(6.f, .3f, .1f));
    }
    Enemy->AttackLockUntil = Enemy->Age + 1.45f;
    Enemy->FireCountdown = Enraged ? 2.2f : 3.2f;
}
