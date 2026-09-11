#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

FLinearColor ATheseusGameMode::WeaponColor(ETheseusWeapon Kind)
{
    if (Kind == ETheseusWeapon::Laser) { return FLinearColor(.6f, .45f, 1.f); }
    if (Kind == ETheseusWeapon::Missile) { return FLinearColor(1.f, .65f, .25f); }
    return FLinearColor(.3f, 1.f, .8f);
}

UTexture2D* ATheseusGameMode::PartTextureFor(ETheseusWeapon Kind) const
{
    if (Kind == ETheseusWeapon::Laser) { return LaserPartTexture; }
    if (Kind == ETheseusWeapon::Missile) { return MissilePartTexture; }
    return PartTexture;
}

ATheseusEntity* ATheseusGameMode::SpawnPart(ETheseusWeapon Kind, FVector Position)
{
    auto* Part = SpawnEntity(ETheseusEntity::Salvage, Position);
    Part->Weapon = Kind;
    Part->SetVisual(PartTextureFor(Kind), 32, WeaponColor(Kind));
    return Part;
}

ATheseusEntity* ATheseusGameMode::SpawnEnemy(ETheseusEnemy EnemyType, FVector Position)
{
    auto* Enemy = SpawnEntity(ETheseusEntity::Enemy, Position);
    Enemy->EnemyRole = EnemyType;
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

void ATheseusGameMode::HitEnemy(ATheseusEntity* Enemy, float Damage)
{
    if (bGameOver || !IsValid(Enemy) || Enemy->IsActorBeingDestroyed()) { return; }
    Enemy->Health -= Damage;
    auto* Impact = SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation());
    if (ExplosionTexture) { Impact->SetVisual(ExplosionTexture, 38, FLinearColor::White); }
    Impact->Velocity = FVector::ZeroVector;
    if (Enemy->Health > 0) { return; }
    ++Kills;
    Score += Enemy->ScoreValue;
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
        Beam->SetBeam(7, 600, WeaponColor(Kind));
        const auto Targets = Entities;
        for (auto Enemy : Targets)
        {
            if (!IsValid(Enemy) || Enemy->Kind != ETheseusEntity::Enemy || Enemy->IsActorBeingDestroyed()) { continue; }
            const FVector Relative = Enemy->GetActorLocation() - Origin;
            if (Relative.Y >= 0 && Relative.Y <= 600 && FMath::Abs(Relative.X) < Enemy->Radius + 5)
            { HitEnemy(Enemy, 60); }
        }
    }
    else
    {
        auto* Shot = SpawnEntity(ETheseusEntity::PlayerShot, Origin);
        Shot->Weapon = Kind;
        if (Kind == ETheseusWeapon::Missile)
        {
            Shot->Damage = 90; Shot->Lifetime = 3.f; Shot->Velocity.Y = 260;
            Shot->SetVisual(MissilePartTexture, 20, WeaponColor(Kind));
        }
    }
    USoundWave* Sound = Kind == ETheseusWeapon::Laser ? LaserSound.Get() : Kind == ETheseusWeapon::Missile ? MissileSound.Get() : FireSound.Get();
    if (!bMuted && Sound) { UGameplayStatics::PlaySound2D(this, Sound, Kind == ETheseusWeapon::Blaster ? .08f : .18f); }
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
    const bool Installed = Loadout.Collect(Kind);
    Player->RefreshWeapons();
    const TCHAR* Name = Kind == ETheseusWeapon::Laser ? TEXT("LASER") : Kind == ETheseusWeapon::Missile ? TEXT("MISSILE") : TEXT("BLASTER");
    Toast = FString::Printf(TEXT("%s %s"), Name, Installed ? TEXT("ASSEMBLED") : Loadout.Count() == 4 ? TEXT("PART STORED / SLOTS FULL") : TEXT("PART RECOVERED"));
    ToastTime = 2.5f;
    if (!bMuted && PickupSound) { UGameplayStatics::PlaySound2D(this, PickupSound, .4f); }
}
