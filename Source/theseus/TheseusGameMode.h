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
    void RestartRun();
    void DamagePlayer();
    void CollectPart();
    ATheseusEntity* SpawnEntity(ETheseusEntity Kind, FVector Position);
    static float WeaponOffset(int32 Index) { const float Offsets[] = {-32.f, 32.f, -57.f, 57.f}; return Offsets[Index]; }

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0.08")) float FireInterval = .22f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Movement", meta=(ClampMin="50")) float PlayerSpeed = 360.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0.5")) float SpawnInterval = 2.2f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="10")) float EnemySpeed = 48.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus|Combat", meta=(ClampMin="0", ClampMax="1")) float DropChance = .75f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") int32 Hull = 3;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") int32 Kills = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") float RunTime = 0.f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Theseus") bool bGameOver = false;
    UPROPERTY() TObjectPtr<UTexture2D> PlayerTexture;
    UPROPERTY() TObjectPtr<UTexture2D> EnemyTexture;
    UPROPERTY() TObjectPtr<UTexture2D> PartTexture;
    UPROPERTY() TObjectPtr<UTexture2D> ShotTexture;
    UPROPERTY() TObjectPtr<USoundWave> FireSound;
    UPROPERTY() TObjectPtr<USoundWave> HitSound;
    UPROPERTY() TObjectPtr<USoundWave> PickupSound;
    UPROPERTY() TObjectPtr<USoundWave> Music;
    UPROPERTY() TObjectPtr<UAudioComponent> MusicComponent;
    UPROPERTY() TObjectPtr<ATheseusPawn> Player;
    UPROPERTY() TArray<TObjectPtr<ATheseusEntity>> Entities;
    FTheseusLoadout Loadout;
    float Invulnerability = 0.f;
    float ToastTime = 0.f;
    FString Toast = TEXT("SALVAGE TWO PARTS. BUILD A NEW WEAPON.");
    bool bMuted = false;
    bool bSmokeTest = false;

private:
    float ShotCooldown = 0.f;
    float SpawnCountdown = 1.f;
    float SmokeTime = 0.f;
    int32 SmokeStage = 0;
    bool bSmokeFailed = false;
    int32 SmokeChecks = 0;
    FRandomStream Random;
    void TickSmoke(float DeltaSeconds);
    void CheckSmoke(bool Condition, const TCHAR* Description);
    void FinishSmoke();
};
