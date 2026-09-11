#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TheseusRules.h"
#include "TheseusEntity.generated.h"

class UStaticMeshComponent;
class UTexture2D;

UENUM()
enum class ETheseusEntity : uint8 { Enemy, PlayerShot, EnemyShot, Salvage, Effect, LaserBeam, Telegraph };

UCLASS()
class THESEUS_API ATheseusEntity : public AActor
{
    GENERATED_BODY()
public:
    ATheseusEntity();
    void SetVisual(UTexture2D* Texture, float Size, FLinearColor Tint);
    void SetBeam(float Width, float Length, FLinearColor Tint);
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
    int32 ScoreValue = 100;
    ETheseusWeapon Weapon = ETheseusWeapon::Blaster;
    ETheseusEnemy EnemyRole = ETheseusEnemy::Scout;
};
