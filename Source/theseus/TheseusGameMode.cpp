#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "TheseusHUD.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/Parse.h"
#include "HAL/FileManager.h"
#include "Sound/SoundWave.h"
#include "UnrealClient.h"

ATheseusGameMode::ATheseusGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = nullptr;
    HUDClass = ATheseusHUD::StaticClass();
}

void ATheseusGameMode::BeginPlay()
{
    Super::BeginPlay();
    bSmokeTest = FParse::Param(FCommandLine::Get(), TEXT("TheseusSmokeTest"));
    Random.Initialize(bSmokeTest ? 731 : FMath::Rand());
    LoadProgress();
    PlayerTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Player.T_Player"));
    EnemyTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Enemy.T_Enemy"));
    PartTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Part.T_Part"));
    ShotTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Shot.T_Shot"));
    LaserPartTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserPart.T_LaserPart"));
    MissilePartTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissilePart.T_MissilePart"));
    HunterTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Hunter.T_Hunter"));
    BomberTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Bomber.T_Bomber"));
    BossTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Boss.T_Boss"));
    BossAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BossAnimation.T_BossAnimation"));
    BlasterPartAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BlasterPartAnimation.T_BlasterPartAnimation"));
    LaserPartAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserPartAnimation.T_LaserPartAnimation"));
    MissilePartAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissilePartAnimation.T_MissilePartAnimation"));
    BlasterImpactAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BlasterImpactAnimation.T_BlasterImpactAnimation"));
    LaserImpactAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserImpactAnimation.T_LaserImpactAnimation"));
    ShieldHitAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_ShieldHitAnimation.T_ShieldHitAnimation"));
    ShieldUpAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_ShieldUpAnimation.T_ShieldUpAnimation"));
    ShieldDownAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_ShieldDownAnimation.T_ShieldDownAnimation"));
    UpgradeAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_UpgradeAnimation.T_UpgradeAnimation"));
    BlasterMountL = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BlasterMountL.T_BlasterMountL"));
    BlasterMountR = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BlasterMountR.T_BlasterMountR"));
    LaserMountL = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserMountL.T_LaserMountL"));
    LaserMountR = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserMountR.T_LaserMountR"));
    MissileMountL = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissileMountL.T_MissileMountL"));
    MissileMountR = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissileMountR.T_MissileMountR"));

    BackgroundTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_PlanetBackground.T_PlanetBackground"));
    ExplosionTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Explosion.T_Explosion"));
    ExhaustTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Exhaust.T_Exhaust"));
    ExhaustAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_ExhaustAnimation.T_ExhaustAnimation"));
    ImpactAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_ImpactAnimation.T_ImpactAnimation"));
    DestructionAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_DestructionAnimation.T_DestructionAnimation"));
    LaserAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_LaserAnimation.T_LaserAnimation"));
    MissileFlightAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissileFlightAnimation.T_MissileFlightAnimation"));
    PlayerExhaustAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_PlayerExhaustAnimation.T_PlayerExhaustAnimation"));
    MissileAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_MissileAnimation.T_MissileAnimation"));
    EnemyShotAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_EnemyShotAnimation.T_EnemyShotAnimation"));
    BossLaserAnimation = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_BossLaserAnimation.T_BossLaserAnimation"));
    LaserSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Laser.S_Laser"));
    MissileSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Missile.S_Missile"));
    FireSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Fire.S_Fire"));
    HitSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Hit.S_Hit"));
    PickupSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Pickup.S_Pickup"));
    Music = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_WaveMusic.S_WaveMusic"));
    EndingSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Ending.S_Ending"));
    DefeatSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Defeat.S_Defeat"));
    MenuMusic = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_MenuMusic.S_MenuMusic"));
    BossMusic = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_BossMusic.S_BossMusic"));
    auto* Camera = GetWorld()->SpawnActor<ACameraActor>(FVector(0, 0, 1500), FRotator(-90, 90, 0));
    auto* Lens = Camera->GetCameraComponent();
    Lens->ProjectionMode = ECameraProjectionMode::Orthographic;
    Lens->OrthoWidth = 1280.f;
    Lens->SetAutoCalculateOrthoPlanes(false);
    Lens->SetUpdateOrthoPlanes(false);
    Lens->OrthoNearClipPlane = 1.f;
    Lens->OrthoFarClipPlane = 3000.f;
    Lens->AspectRatio = 16.f / 9.f;
    Lens->bConstrainAspectRatio = true;
    Lens->PostProcessSettings.bOverride_AutoExposureMethod = true;
    Lens->PostProcessSettings.AutoExposureMethod = EAutoExposureMethod::AEM_Manual;
    Lens->PostProcessSettings.bOverride_AutoExposureApplyPhysicalCameraExposure = true;
    Lens->PostProcessSettings.AutoExposureApplyPhysicalCameraExposure = false;
    Lens->PostProcessSettings.bOverride_AutoExposureBias = true;
    Lens->PostProcessSettings.AutoExposureBias = 0;
    if (auto* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->bAutoManageActiveCameraTarget = false;
        PC->SetViewTarget(Camera);
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }
    RestartRun();
    bTitle = !bSmokeTest;
    if (bTitle) { ChangeMusic(MenuMusic, 0.f); }
    if (BackgroundTexture)
    {
        auto* Backdrop = GetWorld()->SpawnActor<ATheseusEntity>(FVector(0, 0, -30), FRotator::ZeroRotator);
        Backdrop->SetVisual(BackgroundTexture, 1280, FLinearColor(.3f, .3f, .45f));
        Backdrop->Visual->SetWorldScale3D(FVector(12.8f, 7.2f, 1));
    }
    // Background stars are world geometry so ships and effects always cover them.
    for (int32 Index = 0; Index < 95; ++Index)
    {
        auto* Star = GetWorld()->SpawnActor<ATheseusEntity>(FVector(0, 0, -20), FRotator::ZeroRotator);
        const float Bright = .15f + (Index % 4) * .09f;
        Star->SetBeam(Index % 5 == 0 ? 2.f : 1.f, 2.f, FLinearColor(Bright * .7f, Bright * .85f, Bright));
        BackgroundStars.Add(Star);
    }
    UE_LOG(LogTemp, Display, TEXT("THESEUS: Arena ready; smoke=%d; textures=%d"), bSmokeTest, PlayerTexture && EnemyTexture && PartTexture && ShotTexture);
}

void ATheseusGameMode::RestartRun()
{
    for (auto Entity : Entities) { if (IsValid(Entity)) { Entity->Destroy(); } }
    Entities.Empty();
    if (IsValid(Player)) { Player->Destroy(); }
    Hull = 1;
    BombParts = 0; Bombs = 0; BombFlash = 0;
    Kills = 0;
    RunTime = 0;
    Sector = 1;
    Score = 0;
    Boss = nullptr;
    bBossSpawned = false;
    bTitle = false;
    bPaused = false;
    bVictory = false;
    ChangeMusic(Music);
    ShotCooldown = 0;
    for (float& Cooldown : WeaponCooldowns) { Cooldown = 0; }
    SpawnCountdown = 1.f;
    Invulnerability = 0;
    bGameOver = false;
    Loadout = FTheseusLoadout();
    Toast = TEXT("SALVAGE TWO PARTS. BUILD A NEW WEAPON.");
    ToastTime = 5.f;
    Player = GetWorld()->SpawnActor<ATheseusPawn>(FVector(0, -220, 5), FRotator::ZeroRotator);
    Player->MoveSpeed = PlayerSpeed;
    if (auto* PC = GetWorld()->GetFirstPlayerController()) { PC->Possess(Player); }
}

ATheseusEntity* ATheseusGameMode::SpawnEntity(ETheseusEntity Kind, FVector Position)
{
    auto* Entity = GetWorld()->SpawnActor<ATheseusEntity>(Position, FRotator::ZeroRotator);
    Entity->Kind = Kind;
    // Higher Z faces the camera: explosions cover hulls, mounts and salvage.
    if (Kind == ETheseusEntity::Effect) { Entity->SetActorLocation(FVector(Position.X, Position.Y, 20)); }
    if (Kind == ETheseusEntity::Salvage) { Entity->SetActorLocation(FVector(Position.X, Position.Y, 3)); }
    if (Kind == ETheseusEntity::PlayerShot || Kind == ETheseusEntity::EnemyShot ||
        Kind == ETheseusEntity::LaserBeam || Kind == ETheseusEntity::Telegraph)
    { Entity->SetActorLocation(FVector(Position.X, Position.Y, 12)); }
    Entity->BaseX = Position.X;
    switch (Kind)
    {
    case ETheseusEntity::Enemy:
        Entity->SetVisual(EnemyTexture, 56, FLinearColor::White);
        Entity->SetActorRotation(FRotator(0, 180, 0));
        Entity->Velocity.Y = -EnemySpeed;
        Entity->Health = 60;
        Entity->Radius = 20;
        Entity->Lifetime = 24;
        Entity->FireCountdown = Random.FRandRange(1.2f, 2.8f);
        break;
    case ETheseusEntity::PlayerShot:
        Entity->SetActorRotation(FRotator(0, 180, 0));
        Entity->PlayAnimation(ShotTexture, 6, 24, FVector2D(16.f * 4.f / 7.f, 16), true);
        Entity->Velocity.Y = 700;
        Entity->Radius = 5;
        Entity->Lifetime = 1.6f;
        break;
    case ETheseusEntity::EnemyShot:
        Entity->SetActorRotation(FRotator(0, 180, 0));
        Entity->PlayAnimation(EnemyShotAnimation, 6, 24, FVector2D(18.f * 4.f / 7.f, 18), true);
        Entity->Velocity.Y = -220;
        Entity->Radius = 6;
        Entity->Lifetime = 5;
        break;
    case ETheseusEntity::Salvage:
        Entity->SetVisual(PartTexture, 30, FLinearColor(.4f, 1.f, .85f));
        Entity->Velocity.Y = -40;
        Entity->Radius = 22;
        Entity->Lifetime = 14;
        break;
    case ETheseusEntity::Effect:
        Entity->PlayAnimation(ImpactAnimation, 11, 22, FVector2D(55, 55));
        Entity->Lifetime = .5f;
        Entity->Velocity = FVector::ZeroVector;
        break;
    case ETheseusEntity::LaserBeam:
        Entity->Lifetime = .12f;
        break;
    case ETheseusEntity::Telegraph:
        Entity->Lifetime = .8f;
        break;
    }
    Entities.Add(Entity);
    return Entity;
}

void ATheseusGameMode::DamagePlayer(int32 WeaponBay, ETheseusWeapon Kind)
{
    if (Invulnerability > 0.f || bGameOver) { return; }
    Invulnerability = 1.2f;
    const bool BayHit = WeaponBay >= 0 && WeaponBay < FTheseusLoadout::SlotCount && Loadout.Slots[WeaponBay];
    const FVector ImpactPosition = BayHit ? Player->Weapons[WeaponBay]->GetComponentLocation() : Player->GetActorLocation();
    SpawnImpact(ImpactPosition, Kind);
    if (BayHit) { Loadout.Slots[WeaponBay] = false; }
    if (BayHit || Loadout.LoseOuterWeapon())
    {
        Toast = TEXT("WEAPON LOST / KEEP THE HULL ALIVE");
        // Damage must leave an empty slot. Only a subsequent enemy pickup can
        // trigger assembly; don't mint salvage or spend the reserve here.
        Player->RefreshWeapons();
    }
    else
    {
        --Hull;
        Toast = TEXT("HULL DAMAGED");
        if (Hull <= 0)
        {
            auto* Destruction = SpawnEntity(ETheseusEntity::Effect, Player->GetActorLocation());
            Destruction->PlayAnimation(DestructionAnimation, 8, 16, FVector2D(75, 75));
            Destruction->SetActorLocation(Player->GetActorLocation() + FVector(0, 0, 17));
            Destruction->Velocity = FVector::ZeroVector; Destruction->Lifetime = .5f;
            EndRun(false);
            Player->SetActorHiddenInGame(true);
            Toast = TEXT("HULL LOST");
        }
    }
    ToastTime = 2.f;
    if (!bMuted && HitSound) { UGameplayStatics::PlaySound2D(this, HitSound, .35f); }
}

void ATheseusGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    for (int32 Index = 0; Index < BackgroundStars.Num(); ++Index)
    {
        const float X = FMath::Frac(Index * .6180339f) * 1280.f;
        const float Y = FMath::Fmod(Index * 83.f + RunTime * (9.f + Index % 3 * 10.f), 720.f);
        BackgroundStars[Index]->SetActorLocation(FVector(640.f - X, 360.f - Y, -20.f));
    }
    if (auto* PC = GetWorld()->GetFirstPlayerController())
    {
        if ((bTitle || bGameOver) && PC->WasInputKeyJustPressed(EKeys::Enter)) { RestartRun(); }
        if ((bGameOver || bPaused) && PC->WasInputKeyJustPressed(EKeys::R)) { RestartRun(); }
        if (PC->WasInputKeyJustPressed(EKeys::B)) { UseBomb(); }
        if (PC->WasInputKeyJustPressed(EKeys::M))
        {
            bMuted = !bMuted;
            if (IsValid(MusicComponent)) { MusicComponent->SetVolumeMultiplier(bMuted ? 0.f : .2f); }
            if (IsValid(FadingMusicComponent)) { FadingMusicComponent->SetVolumeMultiplier(bMuted ? 0.f : .2f); }
            SaveProgress();
        }
        if (PC->WasInputKeyJustPressed(EKeys::Escape) || PC->WasInputKeyJustPressed(EKeys::P)) { TogglePause(); }
        if ((bTitle || bGameOver || bPaused) && PC->WasInputKeyJustPressed(EKeys::Q) && GetWorld()->WorldType != EWorldType::PIE)
        { PC->ConsoleCommand(TEXT("quit")); }
    }
    if (!bPaused) { BombFlash = FMath::Max(0.f, BombFlash - DeltaSeconds); }
    if (!IsPlaying())
    {
        // Let destruction finish on result screens; a pause still freezes effects.
        if (bGameOver)
        {
            for (auto Entity : Entities)
            {
                if (!IsValid(Entity) || Entity->IsActorBeingDestroyed() || Entity->Kind != ETheseusEntity::Effect) { continue; }
                Entity->Age += DeltaSeconds; Entity->UpdateAnimation(DeltaSeconds);
                if (Entity->Age > Entity->Lifetime) { Entity->Destroy(); }
            }
        }
        if (bSmokeTest) { TickSmoke(DeltaSeconds); } return;
    }
    ShotCooldown = FMath::Max(0.f, ShotCooldown - DeltaSeconds);
    for (float& Cooldown : WeaponCooldowns) { Cooldown = FMath::Max(0.f, Cooldown - DeltaSeconds); }
    Invulnerability = FMath::Max(0.f, Invulnerability - DeltaSeconds);
    ToastTime = FMath::Max(0.f, ToastTime - DeltaSeconds);
    if (!bGameOver)
    {
        if (!bSmokeTest) { AdvanceRun(DeltaSeconds); }
        else { RunTime += DeltaSeconds; }
        const auto Snapshot = Entities;
        for (auto Entity : Snapshot)
        {
            if (bGameOver) { break; }
            if (!IsValid(Entity) || Entity->IsActorBeingDestroyed()) { continue; }
            Entity->Age += DeltaSeconds;
            Entity->UpdateAnimation(DeltaSeconds);
            if (Entity->Kind == ETheseusEntity::LaserBeam) { UpdatePlayerLaser(Entity); }
            const FVector PreviousPosition = Entity->GetActorLocation();
            if (Entity->Kind == ETheseusEntity::PlayerShot && Entity->Weapon == ETheseusWeapon::Missile)
            {
                ATheseusEntity* Nearest = nullptr;
                float Distance = 500.f;
                for (auto Target : Snapshot)
                {
                    if (!IsValid(Target) || Target->IsActorBeingDestroyed() || Target->Kind != ETheseusEntity::Enemy) { continue; }
                    const float Candidate = FVector::Dist2D(PreviousPosition, Target->GetActorLocation());
                    if (Target->GetActorLocation().Y > PreviousPosition.Y - 30 && Candidate < Distance)
                    { Nearest = Target; Distance = Candidate; }
                }
                if (Nearest)
                {
                    const FVector Desired = (Nearest->GetActorLocation() - PreviousPosition).GetSafeNormal2D() * 340.f;
                    Entity->Velocity = FMath::VInterpTo(Entity->Velocity, Desired, DeltaSeconds, 4.f);
                }
            }
            if (Entity->Kind == ETheseusEntity::EnemyShot && Entity->Weapon == ETheseusWeapon::Missile && Entity->Age < .7f)
            {
                // A short, gentle tracking phase then a committed, dodgeable course.
                const FVector Desired = (Player->GetActorLocation() - PreviousPosition).GetSafeNormal2D() * 160.f;
                Entity->Velocity = FMath::VInterpTo(Entity->Velocity, Desired, DeltaSeconds, 1.5f);
            }
            if ((Entity->Kind == ETheseusEntity::PlayerShot || Entity->Kind == ETheseusEntity::EnemyShot) && Entity->Weapon == ETheseusWeapon::Missile)
            { UpdateMissile(Entity); }
            FVector Position = PreviousPosition + Entity->Velocity * DeltaSeconds;
            if (Entity->Kind == ETheseusEntity::Enemy && Entity->EnemyRole == ETheseusEnemy::Boss)
            { UpdateBoss(Entity, DeltaSeconds); Position = Entity->GetActorLocation(); }
            else if (Entity->Kind == ETheseusEntity::Enemy)
            {
                if (!bSmokeTest)
                {
                    if (Entity->EnemyRole == ETheseusEnemy::Hunter)
                    { if (Entity->Age >= Entity->AttackLockUntil) { Position.X = FMath::FInterpConstantTo(Position.X, Player->GetActorLocation().X, DeltaSeconds, 75.f); } else { Position = PreviousPosition; } }
                    else { Position.X = Entity->BaseX + FMath::Sin(Entity->Age * 1.5f) * 55.f; }
                }
                Entity->FireCountdown -= DeltaSeconds;
                if (!bSmokeTest && Entity->FireCountdown <= 0 && Position.Y > -160)
                {
                    FireEnemyWeapons(Entity);
                }
            }
            if (Entity->Kind == ETheseusEntity::Salvage && FVector::Dist2D(Position, Player->GetActorLocation()) < 110)
            { Position += (Player->GetActorLocation() - Position).GetSafeNormal2D() * 150.f * DeltaSeconds; }
            Entity->SetActorLocation(Position);
            if (Entity->Kind == ETheseusEntity::Telegraph && Entity->Age < Entity->BeamDelay) { Entity->UpdateLaserCharge(); }
            if (Entity->Kind == ETheseusEntity::Telegraph && Entity->Age >= Entity->BeamDelay)
            {
                if (Entity->Age - DeltaSeconds < Entity->BeamDelay)
                {
                    if (Entity->BeamAnimation)
                    {
                        Entity->Visual->SetRelativeLocation(FVector::ZeroVector);
                        Entity->PlayAnimation(Entity->BeamAnimation, 11, Entity->BeamAnimationRate, FVector2D(Entity->BeamWidth, Entity->BeamLength));
                        Entity->SetActorRotation(FRotator(0, Entity->BeamAnimationYaw, 0));
                    }
                    else { Entity->SetBeam(Entity->BeamWidth, Entity->BeamLength, FLinearColor(1.f, .15f, .05f)); }
                }
                if (Entity->BeamHoldFrame != INDEX_NONE && Entity->Age >= Entity->BeamDamageDelay)
                {
                    const int32 Frame = Entity->Age <= Entity->BeamDamageEnd ? Entity->BeamHoldFrame :
                        Entity->BeamHoldFrame + 1 + FMath::FloorToInt((Entity->Age - Entity->BeamDamageEnd) * 20.f);
                    Entity->SetAnimationFrame(Frame);
                }
                if (Entity->Age >= Entity->BeamDamageDelay && Entity->Age <= Entity->BeamDamageEnd)
                {
                    const int32 Hit = PlayerBeamHit(Position, Entity->BeamWidth, Entity->BeamLength);
                    if (Hit != NoPlayerHit) { DamagePlayer(Hit, ETheseusWeapon::Laser); }
                }
            }
            const bool TransientBeam = Entity->Kind == ETheseusEntity::LaserBeam || Entity->Kind == ETheseusEntity::Telegraph || Entity->bEntering || Entity->GetAttachParentActor() != nullptr;
            if (Entity->Age > Entity->Lifetime || (!TransientBeam && (FMath::Abs(Position.Y) > 380 || FMath::Abs(Position.X) > 680)))
            { if (IsValid(Entity->Exhaust)) { Entity->Exhaust->Destroy(); } Entity->Destroy(); continue; }
            if (Entity->Kind == ETheseusEntity::PlayerShot)
            {
                for (auto Target : Snapshot)
                {
                    if (!IsValid(Target) || Target->IsActorBeingDestroyed() || Target->Kind != ETheseusEntity::Enemy) { continue; }
                    const FVector Target2D(Target->GetActorLocation().X, Target->GetActorLocation().Y, 0);
                    if (FMath::PointDistToSegment(Target2D, FVector(PreviousPosition.X, PreviousPosition.Y, 0), FVector(Position.X, Position.Y, 0)) < Entity->Radius + Target->Radius)
                    {
                        Entity->Destroy();
                        if (Entity->Weapon == ETheseusWeapon::Missile)
                        {
                            const FVector Impact = Target->GetActorLocation();
                            for (auto Nearby : Snapshot)
                            {
                                if (IsValid(Nearby) && !Nearby->IsActorBeingDestroyed() && Nearby->Kind == ETheseusEntity::Enemy && FVector::Dist2D(Impact, Nearby->GetActorLocation()) < 85)
                                { HitEnemy(Nearby, Entity->Damage, ETheseusWeapon::Missile); }
                            }
                        }
                        else { HitEnemy(Target, Entity->Damage); }
                        break;
                    }
                }
            }
            else if (Entity->Kind == ETheseusEntity::Salvage)
            {
                if (FVector::Dist2D(Position, Player->GetActorLocation()) < Entity->Radius + 16.f)
                { CollectPart(Entity->Weapon); Entity->Destroy(); }
            }
            else if (Entity->Kind == ETheseusEntity::EnemyShot || Entity->Kind == ETheseusEntity::Enemy)
            {
                const int32 Hit = PlayerSegmentHit(PreviousPosition, Position, Entity->Radius);
                if (Hit != NoPlayerHit)
                {
                    DamagePlayer(Hit, Entity->Weapon);
                    if (Entity->EnemyRole != ETheseusEnemy::Boss)
                    {
                        if (IsValid(Entity->Exhaust)) { Entity->Exhaust->Destroy(); }
                        if (Entity->Kind == ETheseusEntity::Enemy)
                        {
                            auto* Burst = SpawnEntity(ETheseusEntity::Effect, Position);
                            Burst->PlayAnimation(DestructionAnimation, 8, 16, FVector2D(75, 75));
                            Burst->SetActorLocation(FVector(Position.X, Position.Y, 22));
                            Burst->Velocity = FVector::ZeroVector; Burst->Lifetime = .5f;
                        }
                        Entity->Destroy();
                    }
                }
            }
        }
        Entities.RemoveAll([](const auto& Entity) { return !IsValid(Entity) || Entity->IsActorBeingDestroyed(); });
    }
    if (bSmokeTest) { TickSmoke(DeltaSeconds); }
}
