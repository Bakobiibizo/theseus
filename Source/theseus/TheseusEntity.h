#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TheseusRules.h"
#include "TheseusEntity.generated.h"

class UStaticMeshComponent;
class UTexture2D;
class UMaterialInstanceDynamic;

UENUM()
enum class ETheseusEntity : uint8 { Enemy, PlayerShot, EnemyShot, Salvage, Effect, LaserBeam, Telegraph };

UCLASS()
class THESEUS_API ATheseusEntity : public AActor
{
    GENERATED_BODY()
public:
    ATheseusEntity();
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    void SetVisual(UTexture2D* Texture, float Size, FLinearColor Tint);
    void SetBeam(float Width, float Length, FLinearColor Tint);
    void PlayAnimation(UTexture2D* Texture, int32 Frames, float FramesPerSecond, FVector2D Size, bool Loop = false, int32 Columns = 0);
    void UpdateAnimation(float DeltaSeconds);
    void SetAnimationFrame(int32 Frame);
    void BeginLaserCharge(FLinearColor Tint);
    void UpdateLaserCharge();
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> ChargeMaterial;
    FLinearColor ChargeTint = FLinearColor::White;
    int32 AnimationFrame = 0;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> AnimationMaterial;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Visual;
    ETheseusEntity Kind = ETheseusEntity::Enemy;
    FVector Velocity = FVector::ZeroVector;
    float Radius = 18.f;
    float Health = 60.f;
    float Lifetime = 12.f;
    float FireCountdown = 2.f;
    float Age = 0.f;
    float BaseX = 0.f;
    float Damage = 30.f;
    bool bMissileInFlight = false;
    bool bEntering = false;
    TArray<TWeakObjectPtr<ATheseusEntity>> LaserHits;
    UPROPERTY() TObjectPtr<ATheseusEntity> Exhaust;
    int32 ScoreValue = 100;
    ETheseusWeapon Weapon = ETheseusWeapon::Blaster;
    ETheseusEnemy EnemyRole = ETheseusEnemy::Scout;
    int32 WeaponMounts = 1;
    int32 AttackNumber = 0;
    float AttackLockUntil = 0.f;
    ETheseusPattern FirePattern = ETheseusPattern::Aimed;
    float BeamWidth = 38.f;
    float BeamLength = 620.f;
    float BeamDelay = .95f;
    float BeamDamageDelay = .95f;
    float BeamDamageEnd = 1.35f;
    float BeamAnimationRate = 40.f;
    float BeamAnimationYaw = 0.f;
    int32 BeamHoldFrame = INDEX_NONE;
    UPROPERTY() TObjectPtr<UTexture2D> BeamAnimation;
private:
    int32 AnimationFrames = 1;
    int32 AnimationColumns = 1;
    int32 AnimationRows = 1;
    float AnimationRate = 0;
    float AnimationTime = 0;
    float AnimationStride = 1;
    bool bAnimationLoop = false;
};
