#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "TheseusHUD.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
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
    PlayerTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Player.T_Player"));
    EnemyTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Enemy.T_Enemy"));
    PartTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Part.T_Part"));
    ShotTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/Theseus/Art/T_Shot.T_Shot"));
    FireSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Fire.S_Fire"));
    HitSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Hit.S_Hit"));
    PickupSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Pickup.S_Pickup"));
    Music = LoadObject<USoundWave>(nullptr, TEXT("/Game/Theseus/Audio/S_Music.S_Music"));
    if (Music) { MusicComponent = UGameplayStatics::SpawnSound2D(this, Music, .2f); }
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
    UE_LOG(LogTemp, Display, TEXT("THESEUS: Arena ready; smoke=%d; textures=%d"), bSmokeTest, PlayerTexture && EnemyTexture && PartTexture && ShotTexture);
}

void ATheseusGameMode::RestartRun()
{
    for (auto Entity : Entities) { if (IsValid(Entity)) { Entity->Destroy(); } }
    Entities.Empty();
    if (IsValid(Player)) { Player->Destroy(); }
    Hull = 3;
    Kills = 0;
    RunTime = 0;
    ShotCooldown = 0;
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
        Entity->SetVisual(ShotTexture, 16, FLinearColor(.3f, 1.f, .85f));
        Entity->Velocity.Y = 700;
        Entity->Radius = 5;
        Entity->Lifetime = 1.6f;
        break;
    case ETheseusEntity::EnemyShot:
        Entity->SetVisual(ShotTexture, 18, FLinearColor(1.f, .2f, .28f));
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
        Entity->SetVisual(ShotTexture, 9, FLinearColor(1.f, .6f, .2f));
        Entity->Lifetime = .4f;
        Entity->Velocity = FVector(Random.FRandRange(-140, 140), Random.FRandRange(-140, 140), 0);
        break;
    }
    Entities.Add(Entity);
    return Entity;
}

void ATheseusGameMode::Fire()
{
    if (bGameOver || ShotCooldown > 0.f || !IsValid(Player)) { return; }
    ShotCooldown = FMath::Max(.08f, FireInterval);
    const FVector Origin = Player->GetActorLocation() + FVector(0, 28, 1);
    SpawnEntity(ETheseusEntity::PlayerShot, Origin);
    for (int32 Index = 0; Index < FTheseusLoadout::SlotCount; ++Index)
    {
        if (Loadout.Slots[Index]) { SpawnEntity(ETheseusEntity::PlayerShot, Origin + FVector(WeaponOffset(Index), 0, 0)); }
    }
    if (!bMuted && FireSound) { UGameplayStatics::PlaySound2D(this, FireSound, .12f); }
}

void ATheseusGameMode::CollectPart()
{
    const bool Installed = Loadout.Collect();
    Player->RefreshWeapons();
    Toast = Installed ? TEXT("WEAPON ASSEMBLED") : Loadout.Count() == 4 ? TEXT("ALL SLOTS FULL / SPARE PARTS STORED") : TEXT("PART RECOVERED / ONE MORE TO BUILD");
    ToastTime = 2.5f;
    if (!bMuted && PickupSound) { UGameplayStatics::PlaySound2D(this, PickupSound, .4f); }
}

void ATheseusGameMode::DamagePlayer()
{
    if (Invulnerability > 0.f || bGameOver) { return; }
    Invulnerability = 1.2f;
    if (Loadout.LoseOuterWeapon())
    {
        Toast = TEXT("WEAPON LOST / KEEP THE HULL ALIVE");
        // A lost attachment becomes a recoverable part, not a free complete weapon.
        SpawnEntity(ETheseusEntity::Salvage, Player->GetActorLocation() + FVector(0, 65, 1));
        Loadout.Install();
        Player->RefreshWeapons();
    }
    else
    {
        --Hull;
        Toast = TEXT("HULL DAMAGED");
        if (Hull <= 0)
        {
            bGameOver = true;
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
    if (auto* PC = GetWorld()->GetFirstPlayerController())
    {
        if (PC->WasInputKeyJustPressed(EKeys::R)) { RestartRun(); }
        if (PC->WasInputKeyJustPressed(EKeys::M))
        {
            bMuted = !bMuted;
            if (MusicComponent) { MusicComponent->SetVolumeMultiplier(bMuted ? 0.f : .2f); }
        }
        if (PC->WasInputKeyJustPressed(EKeys::Escape) && GetWorld()->WorldType != EWorldType::PIE)
        { PC->ConsoleCommand(TEXT("quit")); }
    }
    ShotCooldown = FMath::Max(0.f, ShotCooldown - DeltaSeconds);
    Invulnerability = FMath::Max(0.f, Invulnerability - DeltaSeconds);
    ToastTime = FMath::Max(0.f, ToastTime - DeltaSeconds);
    if (!bGameOver)
    {
        RunTime += DeltaSeconds;
        SpawnCountdown -= DeltaSeconds;
        if (!bSmokeTest && SpawnCountdown <= 0)
        {
            SpawnEntity(ETheseusEntity::Enemy, FVector(Random.FRandRange(-470, 470), 290, 5));
            SpawnCountdown = FMath::Max(.65f, SpawnInterval - RunTime * .008f);
        }
        const auto Snapshot = Entities;
        for (auto Entity : Snapshot)
        {
            if (bGameOver) { break; }
            if (!IsValid(Entity) || Entity->IsActorBeingDestroyed()) { continue; }
            Entity->Age += DeltaSeconds;
            const FVector PreviousPosition = Entity->GetActorLocation();
            FVector Position = PreviousPosition + Entity->Velocity * DeltaSeconds;
            if (Entity->Kind == ETheseusEntity::Enemy)
            {
                if (!bSmokeTest) { Position.X = Entity->BaseX + FMath::Sin(Entity->Age * 1.5f) * 55.f; }
                Entity->FireCountdown -= DeltaSeconds;
                if (!bSmokeTest && Entity->FireCountdown <= 0 && Position.Y > -160)
                {
                    auto* Shot = SpawnEntity(ETheseusEntity::EnemyShot, Position + FVector(0, -24, 1));
                    Shot->Velocity = (Player->GetActorLocation() - Position).GetSafeNormal() * 210.f;
                    Entity->FireCountdown = 2.6f;
                }
            }
            if (Entity->Kind == ETheseusEntity::Salvage && FVector::Dist2D(Position, Player->GetActorLocation()) < 110)
            { Position += (Player->GetActorLocation() - Position).GetSafeNormal2D() * 150.f * DeltaSeconds; }
            Entity->SetActorLocation(Position);
            if (Entity->Age > Entity->Lifetime || FMath::Abs(Position.Y) > 380 || FMath::Abs(Position.X) > 680)
            { Entity->Destroy(); continue; }
            if (Entity->Kind == ETheseusEntity::PlayerShot)
            {
                for (auto Target : Snapshot)
                {
                    if (!IsValid(Target) || Target->IsActorBeingDestroyed() || Target->Kind != ETheseusEntity::Enemy) { continue; }
                    const FVector Target2D(Target->GetActorLocation().X, Target->GetActorLocation().Y, 0);
                    if (FMath::PointDistToSegment(Target2D, FVector(PreviousPosition.X, PreviousPosition.Y, 0), FVector(Position.X, Position.Y, 0)) < Entity->Radius + Target->Radius)
                    {
                        Target->Health -= 30;
                        Entity->Destroy();
                        if (Target->Health <= 0)
                        {
                            ++Kills;
                            if (bSmokeTest || Random.FRand() < DropChance) { SpawnEntity(ETheseusEntity::Salvage, Target->GetActorLocation()); }
                            for (int32 Particle = 0; Particle < 7; ++Particle) { SpawnEntity(ETheseusEntity::Effect, Target->GetActorLocation()); }
                            Target->Destroy();
                        }
                        break;
                    }
                }
            }
            else if (FVector::Dist2D(Position, Player->GetActorLocation()) < Entity->Radius + 16.f)
            {
                if (Entity->Kind == ETheseusEntity::Salvage) { CollectPart(); Entity->Destroy(); }
                else if (Entity->Kind == ETheseusEntity::EnemyShot || Entity->Kind == ETheseusEntity::Enemy)
                { DamagePlayer(); Entity->Destroy(); }
            }
        }
        Entities.RemoveAll([](const auto& Entity) { return !IsValid(Entity) || Entity->IsActorBeingDestroyed(); });
    }
    if (bSmokeTest) { TickSmoke(DeltaSeconds); }
}
