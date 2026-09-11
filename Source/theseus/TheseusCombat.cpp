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
    return Enemy;
}

void ATheseusGameMode::HitEnemy(ATheseusEntity* Enemy, float Damage, ETheseusWeapon Kind)
{
    if (bGameOver || !IsValid(Enemy) || Enemy->IsActorBeingDestroyed()) { return; }
    Enemy->Health -= Damage;
    auto* Impact = SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation());
    if (Kind == ETheseusWeapon::Laser) { Impact->PlayAnimation(LaserImpactAnimation, 8, 16, FVector2D(40, 40)); }
    else if (Kind == ETheseusWeapon::Missile) { Impact->PlayAnimation(ImpactAnimation, 11, 22, FVector2D(55, 55)); }
    else { Impact->PlayAnimation(BlasterImpactAnimation, 5, 10, FVector2D(24, 28)); }
    Impact->Lifetime = .5f;
    Impact->Velocity = FVector::ZeroVector;
    if (Enemy->Health > 0) { return; }
    ++Kills;
    Score += Enemy->ScoreValue;
    auto* Destruction = SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation());
    const float Size = Enemy->EnemyRole == ETheseusEnemy::Boss ? 190.f : 75.f;
    Destruction->PlayAnimation(DestructionAnimation, 8, 16, FVector2D(Size, Size));
    Destruction->Velocity = FVector::ZeroVector; Destruction->Lifetime = .5f;
    if (Enemy->EnemyRole == ETheseusEnemy::Boss)
    {
        for (int32 Particle = 0; Particle < 35; ++Particle) { SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation()); }
        Enemy->Destroy();
        EndRun(true);
        return;
    }
    const auto Weapon = Enemy->EnemyRole == ETheseusEnemy::Hunter ? ETheseusWeapon::Laser :
        Enemy->EnemyRole == ETheseusEnemy::Bomber ? ETheseusWeapon::Missile : ETheseusWeapon::Blaster;
    if (bSmokeTest || Random.FRand() < DropChance) { SpawnPart(Weapon, Enemy->GetActorLocation()); }
    for (int32 Particle = 0; Particle < 10; ++Particle) { SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation()); }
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
        const auto Targets = Entities;
        for (auto Enemy : Targets)
        {
            if (!IsValid(Enemy) || Enemy->Kind != ETheseusEntity::Enemy || Enemy->IsActorBeingDestroyed()) { continue; }
            const FVector Relative = Enemy->GetActorLocation() - Origin;
            if (Relative.Y >= 0 && Relative.Y <= 600 && FMath::Abs(Relative.X) < Enemy->Radius + 5)
            { HitEnemy(Enemy, 60, ETheseusWeapon::Laser); }
        }
    }
    else
    {
        auto* Shot = SpawnEntity(ETheseusEntity::PlayerShot, Origin);
        Shot->Weapon = Kind;
        if (Kind == ETheseusWeapon::Missile)
        {
            Shot->Damage = 90; Shot->Lifetime = 3.f; Shot->Velocity.Y = 260;
            Shot->PlayAnimation(MissileAnimation, 9, 18, FVector2D(36, 36), true);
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
            Beam->SetBeam(16, Length, FLinearColor(.01f, .03f, .12f));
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
                Shot->PlayAnimation(MissileAnimation, 9, 18, FVector2D(36, 36), true);
                Shot->SetActorRotation(FRotator(0, 180, 0));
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
    const bool Installed = Loadout.Collect(Kind);
    Player->RefreshWeapons();
    if (Installed) { PlayerEffect(UpgradeAnimation, 12, 20, 66); }
    const TCHAR* Name = Kind == ETheseusWeapon::Laser ? TEXT("LASER") : Kind == ETheseusWeapon::Missile ? TEXT("MISSILE") : TEXT("BLASTER");
    Toast = FString::Printf(TEXT("%s %s"), Name, Installed ? (PreviousCount == 4 ? TEXT("UPGRADE INSTALLED") : TEXT("ASSEMBLED")) : Loadout.Count() == 4 ? TEXT("PART STORED / SLOTS FULL") : TEXT("PART RECOVERED"));
    ToastTime = 2.5f;
    if (!bMuted && PickupSound) { UGameplayStatics::PlaySound2D(this, PickupSound, .4f); }
}
