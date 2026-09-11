#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

FLinearColor ATheseusGameMode::WeaponColor(ETheseusWeapon Kind)
{
    if (Kind == ETheseusWeapon::Laser) { return FLinearColor(.3f, .65f, 1.f); }
    if (Kind == ETheseusWeapon::Missile) { return FLinearColor(1.f, .25f, .2f); }
    return FLinearColor(.3f, 1.f, .8f);
}

UTexture2D* ATheseusGameMode::PartTextureFor(ETheseusWeapon Kind) const
{
    if (Kind == ETheseusWeapon::Laser) { return LaserPartTexture; }
    if (Kind == ETheseusWeapon::Missile) { return MissilePartTexture; }
    return PartTexture;
}

UTexture2D* ATheseusGameMode::MountTextureFor(ETheseusWeapon Kind, bool Left) const
{
    if (Kind == ETheseusWeapon::Laser) { return Left ? LaserMountL : LaserMountR; }
    if (Kind == ETheseusWeapon::Missile) { return Left ? MissileMountL : MissileMountR; }
    return Left ? BlasterMountL : BlasterMountR;
}

void ATheseusGameMode::PlayerEffect(UTexture2D* Texture, int32 Frames, float FPS, float Size)
{
    if (!IsValid(Player) || !Texture) { return; }
    auto* Effect = SpawnEntity(ETheseusEntity::Effect, Player->GetActorLocation() + FVector(0, 0, 3));
    Effect->PlayAnimation(Texture, Frames, FPS, FVector2D(Size, Size));
    Effect->Velocity = FVector::ZeroVector; Effect->Lifetime = Frames / FPS;
    Effect->AttachToActor(Player, FAttachmentTransformRules::KeepWorldTransform);
}

ATheseusEntity* ATheseusGameMode::SpawnPart(ETheseusWeapon Kind, FVector Position)
{
    auto* Part = SpawnEntity(ETheseusEntity::Salvage, Position);
    Part->Weapon = Kind;
    auto* Texture = Kind == ETheseusWeapon::Laser ? LaserPartAnimation.Get() :
        Kind == ETheseusWeapon::Missile ? MissilePartAnimation.Get() : BlasterPartAnimation.Get();
    Part->PlayAnimation(Texture, Kind == ETheseusWeapon::Blaster ? 15 : 12, 10,
        FVector2D(30, Kind == ETheseusWeapon::Blaster ? 24 : 30), true);
    return Part;
}

ATheseusEntity* ATheseusGameMode::SpawnEnemy(ETheseusEnemy EnemyType, FVector Position, int32 Mounts, ETheseusPattern Pattern)
{
    auto* Enemy = SpawnEntity(ETheseusEntity::Enemy, Position);
    Enemy->EnemyRole = EnemyType;
    Enemy->WeaponMounts = Mounts >= 4 ? 4 : Mounts >= 2 ? 2 : 1;
    Enemy->FirePattern = Pattern;
    if (EnemyType == ETheseusEnemy::Hunter)
    {
        Enemy->Health = 90; Enemy->ScoreValue = 150;
        Enemy->Velocity.Y = -EnemySpeed * .85f;
        Enemy->SetVisual(HunterTexture, 60, FLinearColor(.8f, .7f, 1.f));
    }
    else if (EnemyType == ETheseusEnemy::Bomber)
    {
        Enemy->Health = 150; Enemy->ScoreValue = 250; Enemy->Radius = 25;
        Enemy->Velocity.Y = -EnemySpeed * .65f;
        Enemy->SetVisual(BomberTexture, 70, FLinearColor(1.f, .85f, .6f));
    }
    if (EnemyType != ETheseusEnemy::Boss) { AddEnemyExhaust(Enemy); }
    return Enemy;
}

void ATheseusGameMode::HitEnemy(ATheseusEntity* Enemy, float Damage, ETheseusWeapon Kind)
{
    if (bGameOver || !IsValid(Enemy) || Enemy->IsActorBeingDestroyed()) { return; }
    Enemy->Health -= Damage;
    SpawnImpact(Enemy->GetActorLocation(), Kind);
    if (Enemy->Health > 0) { return; }
    ++Kills;
    Score += Enemy->ScoreValue;
    auto* Destruction = SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation());
    const float Size = Enemy->EnemyRole == ETheseusEnemy::Boss ? 190.f : 75.f;
    Destruction->PlayAnimation(DestructionAnimation, 8, 16, FVector2D(Size, Size));
    Destruction->SetActorLocation(Enemy->GetActorLocation() + FVector(0, 0, 17));
    Destruction->Velocity = FVector::ZeroVector; Destruction->Lifetime = .5f;
    if (Enemy->EnemyRole == ETheseusEnemy::Boss)
    {
        Enemy->Destroy();
        EndRun(true);
        return;
    }
    const auto Weapon = Enemy->EnemyRole == ETheseusEnemy::Hunter ? ETheseusWeapon::Laser :
        Enemy->EnemyRole == ETheseusEnemy::Bomber ? ETheseusWeapon::Missile : ETheseusWeapon::Blaster;
    if (bSmokeTest || Random.FRand() < DropChance) { SpawnPart(Weapon, Enemy->GetActorLocation()); }
    Enemy->Destroy();
}

void ATheseusGameMode::FireWeapon(ETheseusWeapon Kind, FVector Origin)
{
    if (Kind == ETheseusWeapon::Laser)
    {
        auto* Beam = SpawnEntity(ETheseusEntity::LaserBeam, Origin + FVector(0, 300, 0));
        Beam->PlayAnimation(LaserAnimation, 11, 32, FVector2D(24, 600));
        Beam->SetActorRotation(FRotator(0, 180, 0));
        Beam->Lifetime = 11.f / 32.f;
    }
    else
    {
        auto* Shot = SpawnEntity(ETheseusEntity::PlayerShot, Origin);
        Shot->Weapon = Kind;
        if (Kind == ETheseusWeapon::Missile)
        {
            Shot->Damage = 90; Shot->Lifetime = 3.f; Shot->Velocity.Y = 260;
            Shot->PlayAnimation(MissileAnimation, 9, 30, FVector2D(36, 36));
            UpdateMissile(Shot);
        }
    }
    USoundWave* Sound = Kind == ETheseusWeapon::Laser ? LaserSound.Get() : Kind == ETheseusWeapon::Missile ? MissileSound.Get() : FireSound.Get();
    if (!bMuted && Sound) { UGameplayStatics::PlaySound2D(this, Sound, Kind == ETheseusWeapon::Blaster ? .08f : .18f); }
}

void ATheseusGameMode::FireEnemyWeapons(ATheseusEntity* Enemy)
{
    const FVector Position = Enemy->GetActorLocation();
    const auto Family = Enemy->EnemyRole == ETheseusEnemy::Hunter ? ETheseusWeapon::Laser :
        Enemy->EnemyRole == ETheseusEnemy::Bomber ? ETheseusWeapon::Missile : ETheseusWeapon::Blaster;
    ++Enemy->AttackNumber;
    for (int32 Mount = 0; Mount < Enemy->WeaponMounts; ++Mount)
    {
        const float X = (Mount - (Enemy->WeaponMounts - 1) * .5f) * 24.f;
        const FVector Origin = Position + FVector(X, -24, 1);
        if (Family == ETheseusWeapon::Laser)
        {
            // Lock the lane when the warning appears, leaving time to escape.
            const float Length = FMath::Max(1.f, Origin.Y + 310.f);
            auto* Beam = SpawnEntity(ETheseusEntity::Telegraph, FVector(Origin.X, Origin.Y - Length * .5f, -5));
            Beam->Weapon = Family; Beam->BeamWidth = 16; Beam->BeamLength = Length;
            Beam->BeamDelay = .7f; Beam->BeamDamageDelay = .95f; Beam->Lifetime = 1.25f;
            Beam->BeamAnimation = LaserAnimation;
            Beam->BeginLaserCharge(FLinearColor(.3f, 1.5f, 6.f));
            Enemy->AttackLockUntil = Enemy->Age + Beam->Lifetime;
            continue;
        }
        const int32 ShotCount = Family == ETheseusWeapon::Blaster && Enemy->FirePattern == ETheseusPattern::Fan ? 3 : 1;
        for (int32 Index = 0; Index < ShotCount; ++Index)
        {
            auto* Shot = SpawnEntity(ETheseusEntity::EnemyShot, Origin);
            Shot->Weapon = Family;
            const float Speed = Family == ETheseusWeapon::Missile ? 160.f : 210.f;
            const FVector Aim = (Player->GetActorLocation() - Origin).GetSafeNormal2D() * Speed;
            float Angle = (Index - (ShotCount - 1) * .5f) * 24.f;
            if (Enemy->FirePattern == ETheseusPattern::Alternating) { Angle += Enemy->AttackNumber % 2 ? -14.f : 14.f; }
            Shot->Velocity = Aim.RotateAngleAxis(Angle, FVector::UpVector);
            if (Family == ETheseusWeapon::Missile)
            {
                Shot->PlayAnimation(MissileAnimation, 9, 30, FVector2D(36, 36));
                UpdateMissile(Shot);
            }
        }
    }
    // More mounts trade firing frequency for volley size; four mounts are opt-in.
    Enemy->FireCountdown = (Family == ETheseusWeapon::Laser ? 2.8f : Family == ETheseusWeapon::Missile ? 3.f : 2.6f) * Enemy->WeaponMounts;
}

void ATheseusGameMode::Fire()
{
    if (!IsPlaying() || !IsValid(Player)) { return; }
    const FVector Origin = Player->GetActorLocation() + FVector(0, 28, 1);
    if (ShotCooldown <= 0)
    {
        FireWeapon(ETheseusWeapon::Blaster, Origin);
        ShotCooldown = FMath::Max(.08f, FireInterval);
    }
    for (int32 Index = 0; Index < FTheseusLoadout::SlotCount; ++Index)
    {
        if (!Loadout.Slots[Index] || WeaponCooldowns[Index] > 0) { continue; }
        const auto Kind = Loadout.Types[Index];
        FireWeapon(Kind, Origin + FVector(WeaponOffset(Index), 0, 0));
        WeaponCooldowns[Index] = Kind == ETheseusWeapon::Laser ? 1.1f : Kind == ETheseusWeapon::Missile ? .85f : FireInterval;
    }
}

void ATheseusGameMode::CollectPart(ETheseusWeapon Kind)
{
    const int32 PreviousCount = Loadout.Count();
    bool CanUpgrade = false;
    for (int32 Slot = 0; Slot < FTheseusLoadout::SlotCount; ++Slot)
    { CanUpgrade |= FTheseusLoadout::Priority(Kind) > FTheseusLoadout::Priority(Loadout.Types[Slot]); }
    if (PreviousCount == FTheseusLoadout::SlotCount && !CanUpgrade)
    {
        if (++BombParts == 8) { BombParts = 0; ++Bombs; Toast = TEXT("BOMB READY / PRESS B"); }
        else { Toast = FString::Printf(TEXT("SALVAGE TO BOMB / %d OF 8"), BombParts); }
        ToastTime = 2.5f;
        if (!bMuted && PickupSound) { UGameplayStatics::PlaySound2D(this, PickupSound, .4f); }
        return;
    }
    const bool Installed = Loadout.Collect(Kind);
    Player->RefreshWeapons();
    if (Installed) { PlayerEffect(UpgradeAnimation, 12, 20, 66); }
    const TCHAR* Name = Kind == ETheseusWeapon::Laser ? TEXT("LASER") : Kind == ETheseusWeapon::Missile ? TEXT("MISSILE") : TEXT("BLASTER");
    Toast = FString::Printf(TEXT("%s %s"), Name, Installed ? (PreviousCount == 4 ? TEXT("UPGRADE INSTALLED") : TEXT("ASSEMBLED")) : Loadout.Count() == 4 ? TEXT("PART STORED / SLOTS FULL") : TEXT("PART RECOVERED"));
    ToastTime = 2.5f;
    if (!bMuted && PickupSound) { UGameplayStatics::PlaySound2D(this, PickupSound, .4f); }
}

void ATheseusGameMode::UseBomb()
{
    if (!IsPlaying() || Bombs <= 0) { return; }
    --Bombs; BombFlash = .35f;
    const auto Targets = Entities;
    // Clear hostile fire first; salvage and the player's own shots remain.
    for (auto Entity : Targets)
    {
        if (IsValid(Entity) && (Entity->Kind == ETheseusEntity::EnemyShot || Entity->Kind == ETheseusEntity::Telegraph)) { Entity->Destroy(); }
    }
    for (auto Entity : Targets)
    {
        if (!IsValid(Entity) || Entity->IsActorBeingDestroyed() || Entity->Kind != ETheseusEntity::Enemy) { continue; }
        if (Entity->EnemyRole != ETheseusEnemy::Boss) { HitEnemy(Entity, Entity->Health, ETheseusWeapon::Missile); }
    }
    if (IsValid(Boss) && !Boss->IsActorBeingDestroyed()) { HitEnemy(Boss, BossMaxHealth * .05f, ETheseusWeapon::Missile); }
    Toast = TEXT("SALVAGE BOMB / FIELD CLEARED"); ToastTime = 2.f;
    if (!bMuted && MissileSound) { UGameplayStatics::PlaySound2D(this, MissileSound, .5f); }
}
