#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TheseusRules.h"
#include "TheseusEntity.h"
#include "TheseusGameMode.generated.h"

class ATheseusPawn;
class UTexture2D;
class USoundWave;
class UAudioComponent;

UCLASS()
class THESEUS_API ATheseusGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ATheseusGameMode();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void Fire();
    void UseBomb();
    int32 BombParts = 0;
    int32 Bombs = 0;
    float BombFlash = 0;
    void RestartRun();
    void AdvanceRun(float DeltaSeconds);
    void UpdateBoss(ATheseusEntity* Enemy, float DeltaSeconds);
    void EndRun(bool Victory);
    void LoadProgress();
    void SaveProgress();
    void TogglePause();
    void ChangeMusic(USoundWave* Track, float FadeSeconds = .6f);
    bool IsPlaying() const { return !bTitle && !bPaused && !bGameOver; }
    void DamagePlayer(int32 WeaponBay = INDEX_NONE, ETheseusWeapon Kind = ETheseusWeapon::Blaster);
    static constexpr int32 NoPlayerHit = -2;
    int32 PlayerSegmentHit(FVector Start, FVector End, float Radius) const;
    int32 PlayerBeamHit(FVector Center, float Width, float Length) const;
    void UpdatePlayerLaser(ATheseusEntity* Beam);
    void UpdateMissile(ATheseusEntity* Missile);
    void SpawnImpact(FVector Position, ETheseusWeapon Kind, float Size = 55.f);
    void AddEnemyExhaust(ATheseusEntity* Enemy);
    void CollectPart(ETheseusWeapon Kind = ETheseusWeapon::Blaster);
    void FireWeapon(ETheseusWeapon Kind, FVector Origin);
    void HitEnemy(ATheseusEntity* Enemy, float Damage, ETheseusWeapon Kind = ETheseusWeapon::Blaster);
    ATheseusEntity* SpawnEnemy(ETheseusEnemy EnemyType, FVector Position, int32 Mounts = 1, ETheseusPattern Pattern = ETheseusPattern::Aimed);
    void FireEnemyWeapons(ATheseusEntity* Enemy);
    ATheseusEntity* SpawnPart(ETheseusWeapon Kind, FVector Position);
    void PlayerEffect(UTexture2D* Texture, int32 Frames, float FPS, float Size);
    UTexture2D* MountTextureFor(ETheseusWeapon Kind, bool Left) const;
    UTexture2D* PartTextureFor(ETheseusWeapon Kind) const;
    static FLinearColor WeaponColor(ETheseusWeapon Kind);
    ATheseusEntity* SpawnEntity(ETheseusEntity Kind, FVector Position);
    static float WeaponOffset(int32 Index) { const float Offsets[] = {-32.f, 32.f, -57.f, 57.f}; return Offsets[Index]; }

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0.08")) float FireInterval = .22f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Movement", meta=(ClampMin="50")) float PlayerSpeed = 360.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0.5")) float SpawnInterval = 2.2f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="10")) float EnemySpeed = 48.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0", ClampMax="1")) float DropChance = .75f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") int32 Hull = 1;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") int32 Kills = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") float RunTime = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") bool bGameOver = false;
    UPROPERTY() TObjectPtr<UTexture2D> PlayerTexture;
    UPROPERTY() TObjectPtr<UTexture2D> EnemyTexture;
    UPROPERTY() TObjectPtr<UTexture2D> PartTexture;
    UPROPERTY() TObjectPtr<UTexture2D> ShotTexture;
    UPROPERTY() TObjectPtr<UTexture2D> LaserPartTexture;
    UPROPERTY() TObjectPtr<UTexture2D> MissilePartTexture;
    UPROPERTY() TObjectPtr<UTexture2D> HunterTexture;
    UPROPERTY() TObjectPtr<UTexture2D> BomberTexture;
    UPROPERTY() TObjectPtr<UTexture2D> BossTexture;
    UPROPERTY() TObjectPtr<UTexture2D> BossAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> BlasterPartAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> LaserPartAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> MissilePartAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> BlasterImpactAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> LaserImpactAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> ShieldHitAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> ShieldUpAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> ShieldDownAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> UpgradeAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> BlasterMountL;
    UPROPERTY() TObjectPtr<UTexture2D> BlasterMountR;
    UPROPERTY() TObjectPtr<UTexture2D> LaserMountL;
    UPROPERTY() TObjectPtr<UTexture2D> LaserMountR;
    UPROPERTY() TObjectPtr<UTexture2D> MissileMountL;
    UPROPERTY() TObjectPtr<UTexture2D> MissileMountR;

    UPROPERTY() TObjectPtr<UTexture2D> BackgroundTexture;
    UPROPERTY() TObjectPtr<UTexture2D> ExplosionTexture;
    UPROPERTY() TObjectPtr<UTexture2D> ExhaustTexture;
    UPROPERTY() TObjectPtr<UTexture2D> ExhaustAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> ImpactAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> DestructionAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> LaserAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> MissileAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> MissileFlightAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> PlayerExhaustAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> EnemyShotAnimation;
    UPROPERTY() TObjectPtr<UTexture2D> BossLaserAnimation;
    UPROPERTY() TObjectPtr<USoundWave> LaserSound;
    UPROPERTY() TObjectPtr<USoundWave> MissileSound;
    UPROPERTY() TObjectPtr<USoundWave> FireSound;
    UPROPERTY() TObjectPtr<USoundWave> HitSound;
    UPROPERTY() TObjectPtr<USoundWave> PickupSound;
    UPROPERTY() TObjectPtr<USoundWave> Music;
    UPROPERTY() TObjectPtr<USoundWave> MenuMusic;
    UPROPERTY() TObjectPtr<USoundWave> BossMusic;
    UPROPERTY() TObjectPtr<USoundWave> CurrentMusic;
    UPROPERTY() TObjectPtr<UAudioComponent> FadingMusicComponent;
    UPROPERTY() TObjectPtr<USoundWave> EndingSound;
    UPROPERTY() TObjectPtr<USoundWave> DefeatSound;
    UPROPERTY() TObjectPtr<UAudioComponent> MusicComponent;
    UPROPERTY() TObjectPtr<ATheseusPawn> Player;
    UPROPERTY() TArray<TObjectPtr<ATheseusEntity>> Entities;
    UPROPERTY() TArray<TObjectPtr<ATheseusEntity>> BackgroundStars;
    FTheseusLoadout Loadout;
    float Invulnerability = 0.f;
    float ToastTime = 0.f;
    FString Toast = TEXT("SALVAGE TWO PARTS. BUILD A NEW WEAPON.");
    bool bMuted = false;
    bool bSmokeTest = false;
    bool bTitle = false;
    bool bPaused = false;
    bool bVictory = false;
    bool bBossSpawned = false;
    int32 Sector = 1;
    int32 Score = 0;
    int32 BestScore = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Run", meta=(ClampMin="15")) float SectorDuration = 32.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Run", meta=(ClampMin="1", ClampMax="4")) int32 MaxEnemyMounts = 1;
    UPROPERTY() TObjectPtr<ATheseusEntity> Boss;
    static constexpr float BossMaxHealth = 16000.f * (2.f / 3.f);

private:
    float ShotCooldown = 0.f;
    float SpawnCountdown = 1.f;
    float SmokeTime = 0.f;
    int32 SmokeStage = 0;
    bool bSmokeFailed = false;
    int32 SmokeChecks = 0;
    FRandomStream Random;
    float WeaponCooldowns[4] = {};
    void TickSmoke(float DeltaSeconds);
    void CheckSmoke(bool Condition, const TCHAR* Description);
    void FinishSmoke();
};
