#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Sound/SoundWave.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"
#include "GameFramework/PlayerController.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "UnrealClient.h"
#include "Kismet/GameplayStatics.h"

// Executed only when explicitly launched with -TheseusSmokeTest.
void ATheseusGameMode::CheckSmoke(bool Condition, const TCHAR* Description)
{
    ++SmokeChecks;
    if (!Condition) { bSmokeFailed = true; }
    UE_LOG(LogTemp, Display, TEXT("THESEUS_CHECK %s: %s"), Condition ? TEXT("PASS") : TEXT("FAIL"), Description);
}

void ATheseusGameMode::TickSmoke(float DeltaSeconds)
{
    SmokeTime += DeltaSeconds;
    if (SmokeStage == 0)
    {
        CheckSmoke(PlayerTexture && EnemyTexture && PartTexture && ShotTexture && FireSound && HitSound && PickupSound && Music, TEXT("Imported assets load"));
        CheckSmoke(MenuMusic && Music && BossMusic && MenuMusic->bLooping && Music->bLooping && BossMusic->bLooping,
            TEXT("All three soundtrack sections load as loops"));
        CheckSmoke(FMath::IsNearlyEqual(MenuMusic->Duration, 64.f, .05f) && FMath::IsNearlyEqual(Music->Duration, 43.636f, .05f)
            && FMath::IsNearlyEqual(BossMusic->Duration, 72.f, .05f), TEXT("Music contains both intro and main variations and the complete boss loop"));
        ChangeMusic(MenuMusic, 0.f);
        CheckSmoke(CurrentMusic == MenuMusic, TEXT("Menu selects intro pair"));
        RestartRun();
        CheckSmoke(CurrentMusic == Music, TEXT("Launch selects main loop pair"));
        if (MusicComponent)
        {
            CheckSmoke(MusicComponent->IsPlaying() && MusicComponent->Sound == Music, TEXT("Audio device plays the selected soundtrack"));
            TogglePause();
            CheckSmoke(MusicComponent->bIsPaused && (!IsValid(FadingMusicComponent) || FadingMusicComponent->bIsPaused), TEXT("Pause freezes both sides of music crossfade"));
            TogglePause();
            CheckSmoke(!MusicComponent->bIsPaused, TEXT("Resume unpauses music"));
        }
        CheckSmoke(IsValid(Player) && Player->GetController(), TEXT("Player spawned and possessed"));
        CheckSmoke(FMath::IsNearlyEqual(SectorDuration, 32.5f), TEXT("Four shortened sectors reach boss at 130 seconds"));
        CheckSmoke(ExhaustAnimation && ImpactAnimation && DestructionAnimation && LaserAnimation && MissileAnimation && EnemyShotAnimation && BossLaserAnimation, TEXT("Original effect and authored red laser animation atlases load"));
        auto* Animated = SpawnEntity(ETheseusEntity::Effect, FVector(200, 0, 5));
        Animated->PlayAnimation(ImpactAnimation, 11, 22, FVector2D(38, 38));
        Animated->UpdateAnimation(.1f);
        CheckSmoke(Animated->AnimationMaterial && Animated->AnimationFrame == 2, TEXT("Effect advances through original animation frames"));
        Animated->UpdateAnimation(1.f);
        CheckSmoke(Animated->AnimationFrame == 10, TEXT("One-shot animation holds its final frame"));
        Animated->PlayAnimation(ExhaustAnimation, 10, 20, FVector2D(18, 18), true);
        Animated->UpdateAnimation(.55f);
        CheckSmoke(Animated->AnimationFrame == 1, TEXT("Exhaust animation loops its frames"));
        Animated->Destroy();
        CheckSmoke(BossAnimation && BlasterPartAnimation && LaserPartAnimation && MissilePartAnimation &&
            BlasterImpactAnimation && LaserImpactAnimation && ShieldHitAnimation && ShieldUpAnimation && ShieldDownAnimation && UpgradeAnimation,
            TEXT("Boss, salvage, weapon impact, shield and upgrade sheets load"));
        auto* Grid = SpawnEntity(ETheseusEntity::Effect, FVector(0, 0, 5));
        Grid->PlayAnimation(BossAnimation, 36, 0, FVector2D(170, 170), false, 6);
        Grid->SetAnimationFrame(13);
        CheckSmoke(Grid->AnimationFrame == 13 &&
            FMath::IsNearlyEqual(Grid->AnimationMaterial->K2_GetScalarParameterValue(TEXT("UOffset")), 1.f / 6.f) &&
            FMath::IsNearlyEqual(Grid->AnimationMaterial->K2_GetScalarParameterValue(TEXT("VOffset")), 2.f / 6.f),
            TEXT("Boss grid atlas selects the correct column and row"));
        Grid->Destroy();
        for (auto Family : {ETheseusWeapon::Blaster, ETheseusWeapon::Laser, ETheseusWeapon::Missile})
        {
            auto* Part = SpawnPart(Family, FVector(400, 0, 5));
            Part->UpdateAnimation(.3f);
            CheckSmoke(Part->AnimationMaterial && Part->AnimationFrame == 3 && Part->Weapon == Family,
                TEXT("Salvage animation preserves its weapon family"));
            Part->Destroy();
        }
        const FVector Start = Player->GetActorLocation();
        Player->MoveInArena(FVector2D(1, 1), .1f);
        CheckSmoke(FMath::IsNearlyEqual(FVector::Dist2D(Start, Player->GetActorLocation()), Player->MoveSpeed * .1f, .01f), TEXT("Diagonal movement is normalized"));
        CheckSmoke(Player->GetActorLocation().X < Start.X && Player->GetActorLocation().Y > Start.Y, TEXT("Right and up use camera-aligned directions"));
        Player->MoveInArena(FVector2D(1, 1), 10.f);
        CheckSmoke(FMath::IsNearlyEqual(Player->GetActorLocation().X, -550.f) && FMath::IsNearlyEqual(Player->GetActorLocation().Y, 235.f), TEXT("Movement clamps to arena bounds"));
        Player->SetActorLocation(Start);
        auto* Target = SpawnEntity(ETheseusEntity::Enemy, FVector(0, -70, 5));
        Target->Velocity = FVector::ZeroVector;
        SmokeStage = 1;
    }
    if (SmokeStage == 1)
    {
        Fire();
        if (Kills > 0)
        {
            CheckSmoke(Kills == 1, TEXT("Real projectile collision destroys enemy"));
            for (auto Entity : Entities)
            {
                if (Entity->Kind == ETheseusEntity::Salvage) { Player->SetActorLocation(Entity->GetActorLocation()); break; }
            }
            SmokeStage = 2;
        }
    }
    else if (SmokeStage == 2 && Loadout.Parts == 1)
    {
        CheckSmoke(true, TEXT("Enemy drop collected through overlap"));
        SpawnEntity(ETheseusEntity::Salvage, Player->GetActorLocation());
        SmokeStage = 3;
    }
    else if (SmokeStage == 3 && Loadout.Count() == 1)
    {
        CheckSmoke(Loadout.Parts == 0, TEXT("Two parts assemble one weapon"));
        ShotCooldown = 0;
        const int32 Before = Entities.Num();
        Fire();
        CheckSmoke(Entities.Num() == Before + 2, TEXT("Installed weapon adds a projectile"));
        // Reproduce the reported case: multiple weapons and one spare part.
        CollectPart(); CollectPart(); CollectPart();
        SpawnEntity(ETheseusEntity::EnemyShot, Player->GetActorLocation());
        SmokeStage = 4;
    }
    else if (SmokeStage == 4 && Loadout.Count() == 1)
    {
        CheckSmoke(Hull == 1, TEXT("Attachment absorbs hit before hull"));
        const bool HasSalvage = Entities.ContainsByPredicate([](const auto& Entity)
        { return IsValid(Entity) && !Entity->IsActorBeingDestroyed() && Entity->Kind == ETheseusEntity::Salvage; });
        CheckSmoke(!HasSalvage, TEXT("Destroyed player weapon creates no collectible salvage"));
        CheckSmoke(Loadout.Parts == 1, TEXT("Weapon damage preserves existing spare parts"));
        DamagePlayer();
        CheckSmoke(Hull == 1, TEXT("Damage grace period prevents repeated hit"));
        SmokeStage = 7;
        SmokeTime = 0;
    }
    else if (SmokeStage == 7 && SmokeTime > 1.5f)
    {
        CheckSmoke(Loadout.Count() == 1 && Loadout.Parts == 1, TEXT("Lost weapon stays lost after the pickup and immunity windows"));
        for (int32 Part = 0; Part < 9; ++Part) { CollectPart(); }
        Loadout.Parts = 2; // Existing reserves must still never repair damage automatically.
        Invulnerability = 0;
        DamagePlayer();
        CheckSmoke(Loadout.Count() == 3 && Loadout.Parts == 2, TEXT("Stored reserve does not auto-repair weapon damage"));
        for (auto Entity : Entities) { if (IsValid(Entity)) { Entity->Destroy(); } }
        Entities.Empty();
        Loadout = FTheseusLoadout();
        Player->RefreshWeapons();
        Invulnerability = 0; DamagePlayer();
        CheckSmoke(bGameOver && Hull == 0, TEXT("One unprotected hull hit ends run"));
        RestartRun();
        CheckSmoke(!bGameOver && Hull == 1 && Kills == 0 && Loadout.Count() == 0 && Entities.IsEmpty(), TEXT("Restart clears run state"));
        CheckSmoke(LaserPartTexture && MissilePartTexture && HunterTexture && BomberTexture && BossTexture && LaserSound && MissileSound && EndingSound && DefeatSound && BackgroundTexture && ExplosionTexture && ExhaustTexture, TEXT("Weapon variety and authored presentation assets load"));
        auto* Near = SpawnEnemy(ETheseusEnemy::Hunter, FVector(0, -30, 5));
        auto* Far = SpawnEnemy(ETheseusEnemy::Bomber, FVector(0, 100, 5));
        auto* Outside = SpawnEnemy(ETheseusEnemy::Scout, FVector(160, 100, 5));
        FireWeapon(ETheseusWeapon::Laser, FVector(0, -120, 5));
        ATheseusEntity* PlayerBeam = nullptr;
        for (auto Entity : Entities) { if (Entity->Kind == ETheseusEntity::LaserBeam) { PlayerBeam = Entity; break; } }
        CheckSmoke(Near->Health == 90 && Far->Health == 150, TEXT("Laser launch does not hit before the beam grows"));
        PlayerBeam->SetAnimationFrame(8); UpdatePlayerLaser(PlayerBeam); UpdatePlayerLaser(PlayerBeam);
        CheckSmoke(Near->Health == 30 && Far->Health == 90 && Outside->Health == 60, TEXT("Laser pierces aligned enemies without hitting outside lane"));
        HitEnemy(Near, 30);
        const bool LaserDrop = Entities.ContainsByPredicate([](const auto& Entity) { return IsValid(Entity) && Entity->Kind == ETheseusEntity::Salvage && Entity->Weapon == ETheseusWeapon::Laser; });
        CheckSmoke(LaserDrop, TEXT("Hunter drops laser salvage"));
        RestartRun();
        SpawnEnemy(ETheseusEnemy::Bomber, FVector(55, -20, 5))->Velocity = FVector::ZeroVector;
        SpawnEnemy(ETheseusEnemy::Scout, FVector(80, -15, 5))->Velocity = FVector::ZeroVector;
        FireWeapon(ETheseusWeapon::Missile, FVector(0, -200, 5));
        SmokeStage = 8;
        SmokeTime = 0;
    }
    else if (SmokeStage == 8 && SmokeTime > 2.5f)
    {
        bool DamagedBomber = false;
        for (auto Entity : Entities) { if (IsValid(Entity) && !Entity->IsActorBeingDestroyed() && Entity->EnemyRole == ETheseusEnemy::Bomber && Entity->Kind == ETheseusEntity::Enemy) { DamagedBomber = Entity->Health == 60; } }
        CheckSmoke(DamagedBomber && Kills == 1, TEXT("Missile homes off-axis and blast damages adjacent enemies"));
        SpawnPart(ETheseusWeapon::Missile, Player->GetActorLocation());
        SmokeStage = 9;
        SmokeTime = 0;
    }
    else if (SmokeStage == 9 && SmokeTime > .2f)
    {
        CheckSmoke(Loadout.MissileParts == 1, TEXT("Typed pickup collision preserves missile family"));
        RestartRun();
        auto* Blue = SpawnEnemy(ETheseusEnemy::Hunter, FVector(-300, 200, 5));
        FireEnemyWeapons(Blue);
        CheckSmoke(Entities.ContainsByPredicate([this](const auto& Entity) { return Entity->Kind == ETheseusEntity::Telegraph && Entity->Weapon == ETheseusWeapon::Laser && Entity->BeamAnimation == LaserAnimation; }), TEXT("Blue enemy fires a warned animated laser"));
        auto* Red = SpawnEnemy(ETheseusEnemy::Bomber, FVector(300, 200, 5));
        FireEnemyWeapons(Red);
        CheckSmoke(Entities.ContainsByPredicate([](const auto& Entity) { return Entity->Kind == ETheseusEntity::EnemyShot && Entity->Weapon == ETheseusWeapon::Missile && Entity->AnimationMaterial; }), TEXT("Red enemy fires animated missiles instead of blasters"));
        auto* Grey = SpawnEnemy(ETheseusEnemy::Scout, FVector(0, 200, 5), 1, ETheseusPattern::Fan);
        FireEnemyWeapons(Grey);
        int32 BlasterShots = 0;
        for (auto Entity : Entities) { if (Entity->Kind == ETheseusEntity::EnemyShot && Entity->Weapon == ETheseusWeapon::Blaster && FMath::IsNearlyEqual(FMath::Abs(Entity->GetActorRotation().Yaw), 180.f)) { ++BlasterShots; } }
        CheckSmoke(BlasterShots == 3, TEXT("Grey fan variant fires three blaster shots with corrected facing"));
        auto* Heavy = SpawnEnemy(ETheseusEnemy::Hunter, FVector(0, 200, 5), 4);
        FireEnemyWeapons(Heavy);
        int32 LaserLanes = 0;
        for (auto Entity : Entities) { if (Entity->Kind == ETheseusEntity::Telegraph && Entity->Weapon == ETheseusWeapon::Laser) { ++LaserLanes; } }
        CheckSmoke(LaserLanes == 5 && MaxEnemyMounts == 1, TEXT("Four laser mounts are supported but opt-in for regular waves"));
        RestartRun();
        Hull = 1;
        AdvanceRun(SectorDuration + .1f);
        CheckSmoke(Sector == 2 && Hull == 1, TEXT("Sector advances without increasing one-HP hull"));
        TogglePause();
        const float PausedTime = RunTime;
        const int32 PausedEntities = Entities.Num();
        AdvanceRun(20.f); Fire();
        CheckSmoke(bPaused && RunTime == PausedTime && Entities.Num() == PausedEntities, TEXT("Pause blocks progression and firing"));
        TogglePause();
        auto* Retained = SpawnEnemy(ETheseusEnemy::Scout, FVector(400, 150, 5));
        auto* RetainedShot = SpawnEntity(ETheseusEntity::EnemyShot, FVector(400, 100, 5));
        AdvanceRun(SectorDuration * 3);
        CheckSmoke(IsValid(Retained) && !Retained->IsActorBeingDestroyed() && !RetainedShot->IsActorBeingDestroyed(), TEXT("Boss arrival retains existing enemies and hostile fire"));
        CheckSmoke(CurrentMusic == BossMusic, TEXT("Boss arrival changes soundtrack"));
        CheckSmoke(Boss->bEntering && Boss->GetActorLocation().Y > 445 && FMath::IsNearlyEqual(BossMaxHealth, 16000.f * 2.f / 3.f, .01f), TEXT("Reduced-health boss starts fully above the screen"));
        UpdateBoss(Boss, 1.f);
        CheckSmoke(Boss->bEntering && Boss->GetActorLocation().Y > 120 && Boss->AttackNumber == 0, TEXT("Boss descends without attacking during its entrance"));
        UpdateBoss(Boss, 2.f);
        CheckSmoke(Sector == 4 && IsValid(Boss) && bBossSpawned && Boss->Health == BossMaxHealth, TEXT("Four sectors lead to final boss"));
        CheckSmoke(Boss->AnimationMaterial && Boss->AnimationFrame < 12, TEXT("Boss enters with authored idle animation"));
        Boss->FireCountdown = 0;
        UpdateBoss(Boss, .01f);
        CheckSmoke(Boss->AnimationFrame == 12, TEXT("Boss begins authored charge sequence with warning"));
        int32 Warnings = 0;
        for (auto Entity : Entities) { if (Entity->Kind == ETheseusEntity::Telegraph) { ++Warnings; } }
        CheckSmoke(Warnings == 1, TEXT("Boss attack gives a warning lane"));
        Boss->Health = BossMaxHealth * .4f; Boss->FireCountdown = 0;
        UpdateBoss(Boss, .01f);
        int32 EnragedWarnings = 0;
        for (auto Entity : Entities) { if (Entity->Kind == ETheseusEntity::Telegraph) { ++EnragedWarnings; } }
        CheckSmoke(EnragedWarnings == Warnings + 2, TEXT("Boss second phase adds a warning lane"));
        HitEnemy(Boss, BossMaxHealth);
        CheckSmoke(CurrentMusic == EndingSound, TEXT("Victory selects ending cue"));
        CheckSmoke(bGameOver && bVictory && Score >= 5000, TEXT("Boss destruction awards victory and score"));
        auto* LateTarget = SpawnEnemy(ETheseusEnemy::Scout, FVector(200, 100, 5));
        const int32 FinalScore = Score;
        HitEnemy(LateTarget, 100);
        CheckSmoke(Score == FinalScore && LateTarget->Health == 60, TEXT("Final score cannot change from remaining splash hits after victory"));
        const int32 ExpectedBest = BestScore;
        bMuted = true; SaveProgress(); BestScore = 0; bMuted = false; LoadProgress();
        CheckSmoke(BestScore == ExpectedBest && bMuted, TEXT("Best score and audio survive save/load"));
        UGameplayStatics::DeleteGameInSlot(TEXT("TheseusAutomation"), 0);
        bMuted = false;
        RestartRun();
        CheckSmoke(CurrentMusic == Music, TEXT("Replay restores main music after victory"));
        CheckSmoke(!bPaused && !bVictory && !bBossSpawned && Sector == 1 && Score == 0, TEXT("Replay clears progression and ending state"));
        auto* Warning = SpawnEntity(ETheseusEntity::Telegraph, FVector(Player->GetActorLocation().X, 0, -5));
        Warning->Lifetime = 1.35f;
        Warning->BeamAnimation = BossLaserAnimation;
        Warning->BeamAnimationYaw = 180;
        Warning->BeginLaserCharge(FLinearColor(6.f, .3f, .1f));
        SmokeTime = 0; SmokeStage = 16;
    }
    else if (SmokeStage == 16 && SmokeTime > .2f)
    {
        CheckSmoke(Hull == 1, TEXT("Warning lane gives time to dodge before damage"));
        SmokeStage = 17;
    }
    else if (SmokeStage == 17 && SmokeTime > 1.1f)
    {
        CheckSmoke(Hull == 0 && bGameOver, TEXT("Active boss beam destroys an unprotected one-HP ship"));
        RestartRun();
        // A stable rendered scene is left briefly for screenshot verification.
        bool MountFacing = true;
        for (auto Mount : Player->Weapons) { MountFacing &= FMath::IsNearlyEqual(FMath::Abs(Mount->GetRelativeRotation().Yaw), 180.f); }
        CheckSmoke(MountFacing, TEXT("All mounted weapons face 180 degrees from their original orientation"));
        const float SavedInvulnerability = Invulnerability;
        Invulnerability = .12f; Player->RefreshWeapons();
        bool HiddenMounts = true;
        for (auto Mount : Player->Weapons) { HiddenMounts &= !Mount->IsVisible(); }
        CheckSmoke(!Player->Ship->IsVisible() && HiddenMounts, TEXT("Hull and mounted weapons share the hidden flash phase even during refresh"));
        Invulnerability = .04f; Player->UpdateDamageFlash();
        bool VisibleMounts = true;
        for (int32 Index = 0; Index < Player->Weapons.Num(); ++Index)
        { VisibleMounts &= Player->Weapons[Index]->IsVisible() == Loadout.Slots[Index]; }
        CheckSmoke(Player->Ship->IsVisible() && VisibleMounts, TEXT("Flash restores only equipped weapons with the hull"));
        Invulnerability = SavedInvulnerability; Player->UpdateDamageFlash();
        Player->UpdateExhaust();
        CollectPart(); CollectPart(); CollectPart(); CollectPart();
        SpawnEntity(ETheseusEntity::Enemy, FVector(-180, 170, 5))->Velocity = FVector::ZeroVector;
        SpawnEntity(ETheseusEntity::Enemy, FVector(180, 100, 5))->Velocity = FVector::ZeroVector;
        SpawnEntity(ETheseusEntity::Salvage, FVector(80, -100, 5));
        SmokeStage = 5;
        SmokeTime = 0;
    }
    else if (SmokeStage == 5 && SmokeTime > 2)
    {
        if (auto* PC = GetWorld()->GetFirstPlayerController())
        {
            FVector ViewLocation; FRotator ViewRotation; FVector2D Screen;
            PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
            PC->ProjectWorldLocationToScreen(Player->GetActorLocation(), Screen);
            UE_LOG(LogTemp, Display, TEXT("THESEUS_VIEW target=%s location=%s rotation=%s player=%s screen=%s"), *GetNameSafe(PC->GetViewTarget()), *ViewLocation.ToString(), *ViewRotation.ToString(), *Player->GetActorLocation().ToString(), *Screen.ToString());
        }
        IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir() / TEXT("Automation")), true);
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Theseus.png"), false, false);
        SmokeStage = 6;
    }
    else if (SmokeStage == 6 && SmokeTime > 4)
    {
        bTitle = true;
        SmokeTime = 0; SmokeStage = 10;
    }
    else if (SmokeStage == 10 && SmokeTime > .6f)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Title.png"), false, false);
        SmokeTime = 0; SmokeStage = 11;
    }
    else if (SmokeStage == 11 && SmokeTime > .6f)
    {
        RestartRun();
        SpawnEnemy(ETheseusEnemy::Scout, FVector(400, 150, 5))->Velocity = FVector::ZeroVector;
        AdvanceRun(SectorDuration * 4);
        SmokeTime = 0; SmokeStage = 27;
    }
    else if (SmokeStage == 27 && SmokeTime > 1.2f)
    {
        CheckSmoke(IsValid(Boss) && Boss->bEntering && Boss->GetActorLocation().Y < 465 && Boss->GetActorLocation().Y > 120,
            TEXT("Runtime boss entrance survives offscreen culling and moves downward"));
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/BossEntry.png"), false, false);
        SmokeStage = 28;
    }
    else if (SmokeStage == 28 && SmokeTime > 3.f)
    {
        CheckSmoke(!Boss->bEntering && FMath::IsNearlyEqual(Boss->GetActorLocation().Y, 120.f), TEXT("Boss reaches its arena position before firing"));
        Invulnerability = 5.f; // Keep the visual checkpoint alive after the entrance delay.
        Boss->SetActorLocation(FVector(0, 120, 5)); Boss->AttackLockUntil = Boss->Age + 1.45f;
        Boss->FireCountdown = 0; UpdateBoss(Boss, .01f);
        auto* Blue = SpawnEnemy(ETheseusEnemy::Hunter, FVector(-220, 140, 5));
        Blue->Velocity = FVector::ZeroVector; FireEnemyWeapons(Blue);
        SmokeTime = 0; SmokeStage = 25;
    }
    else if (SmokeStage == 25 && SmokeTime > .4f)
    {
        int32 GlowingMuzzles = 0;
        for (auto Entity : Entities)
        {
            if (Entity->Kind != ETheseusEntity::Telegraph) { continue; }
            const FVector Tip = Entity->Visual->GetComponentLocation();
            if (Entity->ChargeMaterial && Entity->Visual->GetComponentScale().Y < .3f &&
                FMath::IsNearlyEqual(Tip.Y, Entity->GetActorLocation().Y + Entity->BeamLength * .5f)) { ++GlowingMuzzles; }
        }
        CheckSmoke(GlowingMuzzles == 2, TEXT("Blue and red laser warnings are compact glows at the muzzle"));
        CheckSmoke(Hull == 1, TEXT("Muzzle charge preserves the harmless warning delay"));
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/LaserCharge.png"), false, false);
        SmokeStage = 12;
    }
    else if (SmokeStage == 12 && SmokeTime > 1.04f)
    {
        CheckSmoke(Entities.ContainsByPredicate([this](const auto& Entity) {
            return Entity->Kind == ETheseusEntity::Telegraph && Entity->BeamAnimation == BossLaserAnimation &&
                Entity->AnimationFrame == 8 && Entity->GetActorLocation().Y + Entity->BeamLength * .5f <= Boss->GetActorLocation().Y - 74.f;
        }), TEXT("Boss red beam stays fully visible during damage and starts below its gun"));
        CheckSmoke(Boss->AnimationFrame >= 24 && Boss->AnimationFrame <= 26, TEXT("Boss firing frames synchronize with active laser"));
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Boss.png"), false, false);
        SmokeTime = 0; SmokeStage = 13;
    }
    else if (SmokeStage == 13 && SmokeTime > .3f)
    {
        HitEnemy(Boss, BossMaxHealth);
        SmokeTime = 0; SmokeStage = 14;
    }
    else if (SmokeStage == 14 && SmokeTime > .6f)
    {
        CheckSmoke(bVictory, TEXT("Boss visual checkpoint reaches victory after its entrance and attacks"));
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Victory.png"), false, false);
        SmokeTime = 0; SmokeStage = 15;
    }
    else if (SmokeStage == 15 && SmokeTime > .6f)
    {
        UGameplayStatics::DeleteGameInSlot(TEXT("TheseusAutomation"), 0);
        RestartRun();
        Player->UpdateExhaust();
        auto* Impact = SpawnEntity(ETheseusEntity::Effect, FVector(-260, 0, 5));
        // A bright backing exposes opaque frame rectangles hidden by black space.
        auto* AlphaBackdrop = SpawnEntity(ETheseusEntity::Effect, FVector(120, 0, 0));
        AlphaBackdrop->SetBeam(110, 110, FLinearColor(.06f, .28f, .38f));
        AlphaBackdrop->SetActorLocation(FVector(120, 0, 0));
        AlphaBackdrop->Lifetime = 5; AlphaBackdrop->Velocity = FVector::ZeroVector;
        Impact->PlayAnimation(ImpactAnimation, 11, 11, FVector2D(64, 64), true);
        Impact->Lifetime = 5; Impact->Velocity = FVector::ZeroVector;
        auto* Burst = SpawnEntity(ETheseusEntity::Effect, FVector(120, 0, 5));
        Burst->PlayAnimation(DestructionAnimation, 8, 8, FVector2D(80, 80), true);
        Burst->Lifetime = 5; Burst->Velocity = FVector::ZeroVector;
        auto* Laser = SpawnEntity(ETheseusEntity::Effect, FVector(-90, 0, 5));
        Laser->PlayAnimation(LaserAnimation, 11, 11, FVector2D(32, 180), true);
        Laser->Lifetime = 5; Laser->Velocity = FVector::ZeroVector;
        auto* Missile = SpawnEntity(ETheseusEntity::Effect, FVector(280, 0, 5));
        Missile->PlayAnimation(MissileAnimation, 9, 9, FVector2D(40, 40), true);
        Missile->Lifetime = 5; Missile->Velocity = FVector::ZeroVector;
        auto* RedLaser = SpawnEntity(ETheseusEntity::Effect, FVector(-410, 0, 5));
        RedLaser->PlayAnimation(BossLaserAnimation, 11, 11, FVector2D(32, 180), true);
        RedLaser->SetActorRotation(FRotator(0, 180, 0));
        RedLaser->Lifetime = 5; RedLaser->Velocity = FVector::ZeroVector;
        SmokeTime = 0; SmokeStage = 18;
    }
    else if (SmokeStage == 18 && SmokeTime > .2f)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/EffectsA.png"), false, false);
        SmokeStage = 19;
    }
    else if (SmokeStage == 19 && SmokeTime > .6f)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/EffectsB.png"), false, false);
        SmokeStage = 20;
    }
    else if (SmokeStage == 20 && SmokeTime > 1.f)
    {
        RestartRun();
        for (auto Family : {ETheseusWeapon::Missile, ETheseusWeapon::Missile, ETheseusWeapon::Laser, ETheseusWeapon::Laser})
        { CollectPart(Family); CollectPart(Family); }
        bool MatchingMounts = true;
        for (int32 Index = 0; Index < 4; ++Index)
        {
            auto* Material = Cast<UMaterialInstanceDynamic>(Player->Weapons[Index]->GetMaterial(0));
            MatchingMounts &= Material && Material->K2_GetTextureParameterValue(TEXT("Sprite")) == MountTextureFor(Loadout.Types[Index], WeaponOffset(Index) > 0);
        }
        CheckSmoke(MatchingMounts && Loadout.Types[0] == ETheseusWeapon::Missile && Loadout.Types[2] == ETheseusWeapon::Laser,
            TEXT("Player equips matching left and right rocket and laser mounts"));
        Player->UpdateExhaust();
        Fire();
        int32 Rockets = 0, Lasers = 0;
        for (auto Entity : Entities)
        {
            if (Entity->Kind == ETheseusEntity::PlayerShot && Entity->Weapon == ETheseusWeapon::Missile && Entity->AnimationMaterial &&
                Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == MissileAnimation) { ++Rockets; }
            if (Entity->Kind == ETheseusEntity::LaserBeam && Entity->AnimationMaterial &&
                Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == LaserAnimation) { ++Lasers; }
        }
        CheckSmoke(Entities.ContainsByPredicate([](const auto& Entity) {
            return Entity->Kind == ETheseusEntity::PlayerShot && Entity->Weapon == ETheseusWeapon::Blaster &&
                FMath::IsNearlyEqual(FMath::Abs(Entity->GetActorRotation().Yaw), 180.f);
        }), TEXT("Player blaster uses the corrected sprite orientation"));
        CheckSmoke(Rockets == 2 && Lasers == 2, TEXT("Normal player fire launches both equipped animated weapon families"));
        SmokeTime = 0; SmokeStage = 21;
    }
    else if (SmokeStage == 21 && SmokeTime > .24f)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/PlayerWeapons.png"), false, false);
        SmokeStage = 22;
    }
    else if (SmokeStage == 22 && SmokeTime > 1.f)
    {
        int32 Flights = 0;
        for (auto Entity : Entities)
        {
            if (Entity->Kind == ETheseusEntity::PlayerShot && Entity->Weapon == ETheseusWeapon::Missile)
            {
                if (Entity->GetActorLocation().Y > 0 && Entity->GetActorLocation().Y < 120 && Entity->bMissileInFlight && Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == MissileFlightAnimation &&
                    FMath::IsNearlyEqual(FMath::Abs(Entity->GetActorRotation().Yaw), 180.f)) { ++Flights; }
            }
        }
        CheckSmoke(Flights == 2, TEXT("Player rockets transition from launch to authored flight facing upward"));
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/PlayerWeaponsFlight.png"), false, false);
        SmokeTime = 0; SmokeStage = 23;
    }
    else if (SmokeStage == 23 && SmokeTime > .3f)
    {
        auto* Enemy = SpawnEnemy(ETheseusEnemy::Scout, FVector(400, 200, 5));
        CheckSmoke(Enemy->Exhaust && Enemy->Exhaust->GetActorLocation().Y > Enemy->GetActorLocation().Y &&
            Enemy->Exhaust->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == ExhaustAnimation,
            TEXT("Enemy red exhaust sits behind the hull"));
        HitEnemy(Enemy, 1);
        auto* Salvage = SpawnPart(ETheseusWeapon::Blaster, Enemy->GetActorLocation());
        CheckSmoke(Entities.ContainsByPredicate([this, Salvage](const auto& Entity) {
            return Entity->Kind == ETheseusEntity::Effect && Entity->AnimationMaterial &&
                Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == ImpactAnimation &&
                Entity->GetActorLocation().Z > Salvage->GetActorLocation().Z;
        }), TEXT("Base missile-hit explosion draws above weapon parts"));
        CheckSmoke(Enemy->Exhaust->GetActorLocation().Z > Enemy->GetActorLocation().Z + 2,
            TEXT("Enemy exhaust draws above ships and mounted weapons"));
        SpawnImpact(Enemy->GetActorLocation(), ETheseusWeapon::Laser);
        CheckSmoke(Entities.Last()->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == ImpactAnimation &&
            FMath::IsNearlyEqual(Entities.Last()->AnimationMaterial->K2_GetScalarParameterValue(TEXT("USpan")), 1.f / 11.f), TEXT("Laser hits use the regular impact sequence"));
        bool ParticleLayers = true;
        for (auto Kind : {ETheseusEntity::PlayerShot, ETheseusEntity::EnemyShot, ETheseusEntity::LaserBeam, ETheseusEntity::Telegraph})
        {
            auto* Particle = SpawnEntity(Kind, FVector(400, 200, -5));
            ParticleLayers &= Particle->Visual->GetComponentLocation().Z > 7 && Particle->Visual->GetComponentLocation().Z < 20;
            Particle->Destroy();
        }
        CheckSmoke(ParticleLayers, TEXT("All weapon fire renders above ships and below impacts"));
        CheckSmoke(BackgroundStars.Num() == 95 && BackgroundStars[0]->GetActorLocation().Z < Salvage->GetActorLocation().Z,
            TEXT("Stars are world background elements below salvage and ships"));
        CheckSmoke(Entities.ContainsByPredicate([this](const auto& Entity) {
            return Entity->Kind == ETheseusEntity::Effect && Entity->AnimationMaterial &&
                Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == PlayerExhaustAnimation &&
                Entity->GetActorLocation().Z > Player->GetActorLocation().Z + 2;
        }), TEXT("Player exhaust renders above the hull and weapon mounts"));
        auto* Exhaust = Enemy->Exhaust.Get(); Enemy->Destroy();
        CheckSmoke(!IsValid(Exhaust) || Exhaust->IsActorBeingDestroyed(), TEXT("Enemy destruction removes its exhaust"));
        CheckSmoke(Entities.ContainsByPredicate([this](const auto& Entity) {
            return Entity->Kind == ETheseusEntity::Effect && Entity->AnimationMaterial &&
                Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite")) == PlayerExhaustAnimation &&
                FMath::IsNearlyEqual(FMath::Abs(Entity->GetActorRotation().Yaw), 180.f);
        }), TEXT("Player uses blue exhaust"));
        const FVector Bay = Player->Weapons[2]->GetComponentLocation();
        CheckSmoke(PlayerSegmentHit(Bay + FVector(0, 70, 0), Bay - FVector(0, 70, 0), 6) == 2,
            TEXT("Swept projectile hits outer weapon bay without touching hull"));
        CheckSmoke(PlayerBeamHit(Player->Weapons[3]->GetComponentLocation(), 10, 80) == 3,
            TEXT("Laser lane hits outer weapon bay without touching hull"));
        Invulnerability = 0;
        auto* Shot = SpawnEntity(ETheseusEntity::EnemyShot, Bay + FVector(0, 40, 0));
        Shot->Velocity = FVector(0, -1000, 0);
        SmokeTime = 0; SmokeStage = 24;
    }
    else if (SmokeStage == 24 && SmokeTime > .15f)
    {
        CheckSmoke(!Loadout.Slots[2] && Loadout.Slots[3] && Hull == 1,
            TEXT("Real projectile collision destroys the struck bay, not the opposite weapon"));
        const FVector EmptyBay = Player->Weapons[2]->GetComponentLocation();
        CheckSmoke(PlayerSegmentHit(EmptyBay, EmptyBay, 1) == NoPlayerHit,
            TEXT("Destroyed weapon bay no longer has a hitbox"));
        const bool ShieldVisible = Entities.ContainsByPredicate([this](const auto& Entity) {
            if (!Entity->AnimationMaterial) { return false; }
            const auto* Texture = Entity->AnimationMaterial->K2_GetTextureParameterValue(TEXT("Sprite"));
            return Texture == ShieldHitAnimation || Texture == ShieldUpAnimation || Texture == ShieldDownAnimation;
        });
        CheckSmoke(!ShieldVisible, TEXT("Player has no automatic shield effects"));
        RestartRun();
        for (int32 Part = 0; Part < 8; ++Part) { CollectPart(ETheseusWeapon::Laser); }
        for (int32 Part = 0; Part < 7; ++Part) { CollectPart(ETheseusWeapon::Blaster); }
        CheckSmoke(BombParts == 7 && Bombs == 0 && Loadout.Count() == 4, TEXT("Seven unusable full-loadout parts charge but do not award a bomb"));
        CollectPart(ETheseusWeapon::Missile);
        CheckSmoke(BombParts == 0 && Bombs == 1, TEXT("Eight excess parts across families award one bomb"));
        for (int32 Part = 0; Part < 8; ++Part) { CollectPart(ETheseusWeapon::Laser); }
        CheckSmoke(Bombs == 2, TEXT("Additional excess salvage banks another bomb"));
        AdvanceRun(SectorDuration * 4); UpdateBoss(Boss, 3.f);
        auto* Enemy = SpawnEnemy(ETheseusEnemy::Scout, FVector(250, 150, 5));
        auto* Shot = SpawnEntity(ETheseusEntity::EnemyShot, FVector(100, 150, 5));
        auto* Warning = SpawnEntity(ETheseusEntity::Telegraph, FVector(100, 0, 5));
        auto* Part = SpawnPart(ETheseusWeapon::Laser, FVector(300, -100, 3));
        TogglePause(); UseBomb();
        CheckSmoke(Bombs == 2 && Enemy->Health == 60, TEXT("Bomb cannot be used while paused"));
        TogglePause(); UseBomb();
        CheckSmoke(Bombs == 1 && Enemy->IsActorBeingDestroyed() && Shot->IsActorBeingDestroyed() && Warning->IsActorBeingDestroyed(), TEXT("Bomb consumes one charge and clears ordinary enemies and hostile fire"));
        CheckSmoke(FMath::IsNearlyEqual(Boss->Health, BossMaxHealth * .95f, .01f) && !Part->IsActorBeingDestroyed(), TEXT("Bomb deals five percent maximum boss health and preserves salvage"));
        Bombs = 0; const float Before = Boss->Health; UseBomb();
        CheckSmoke(Boss->Health == Before, TEXT("Empty bomb inventory cannot damage boss"));
        SmokeTime = 0; SmokeStage = 29;
    }
    else if (SmokeStage == 29 && SmokeTime > .08f)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Bomb.png"), false, false);
        SmokeStage = 30;
    }
    else if (SmokeStage == 30 && SmokeTime > .4f)
    {
        RestartRun();
        CheckSmoke(Bombs == 0 && BombParts == 0 && Hull == 1, TEXT("Replay resets bombs and restores one hull HP"));
        for (int32 Part = 0; Part < 8; ++Part) { CollectPart(); }
        CollectPart(ETheseusWeapon::Laser); CollectPart(ETheseusWeapon::Laser);
        CheckSmoke(BombParts == 0 && Loadout.Types[0] == ETheseusWeapon::Laser, TEXT("Useful full-loadout upgrades take priority over bomb conversion"));
        FinishSmoke();
    }
    if (SmokeStage < 5 && SmokeTime > 20) { CheckSmoke(false, TEXT("Gameplay smoke timed out")); FinishSmoke(); }
}

void ATheseusGameMode::FinishSmoke()
{
    IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir() / TEXT("Automation")), true);
    FFileHelper::SaveStringToFile(FString::Printf(TEXT("{\"passed\":%s,\"checks\":%d}"), bSmokeFailed ? TEXT("false") : TEXT("true"), SmokeChecks), *(FPaths::ProjectSavedDir() / TEXT("Automation/smoke.json")));
    UE_LOG(LogTemp, Display, TEXT("THESEUS_SMOKE %s"), bSmokeFailed ? TEXT("FAIL") : TEXT("PASS"));
    FPlatformMisc::RequestExitWithStatus(false, bSmokeFailed ? 1 : 0);
}
