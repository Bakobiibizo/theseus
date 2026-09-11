#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Texture2D.h"

void ATheseusGameMode::SpawnImpact(FVector Position, ETheseusWeapon Kind, float Size)
{
    auto* Impact = SpawnEntity(ETheseusEntity::Effect, Position);
    if (Kind == ETheseusWeapon::Laser)
    { Impact->PlayAnimation(LaserImpactAnimation, 8, 16, FVector2D(Size, Size)); }
    else { Impact->PlayAnimation(ImpactAnimation, 11, 22, FVector2D(Size, Size)); }
    Impact->SetActorRotation(FRotator(0, 180, 0));
    Impact->Velocity = FVector::ZeroVector; Impact->Lifetime = .5f;
}

void ATheseusGameMode::UpdateMissile(ATheseusEntity* Missile)
{
    // Both source sheets face up. The arena camera requires 180 degrees to
    // display the source orientation; rotate that orientation with the course.
    Missile->SetActorRotation(FRotator(0, 180.f + FMath::RadiansToDegrees(
        FMath::Atan2(-Missile->Velocity.X, Missile->Velocity.Y)), 0));
    if (Missile->Age < .3f) { return; }
    if (!Missile->bMissileInFlight)
    {
        Missile->bMissileInFlight = true;
        Missile->PlayAnimation(MissileFlightAnimation, 16, 0, FVector2D(36, 324));
    }
    const int32 Frame = FMath::Clamp(int32((Missile->Age - .3f) * 10.f), 0, 15);
    Missile->SetAnimationFrame(Frame);
    // The 20x180 flight cells already move the rocket upward within the canvas.
    // Counter that baked motion so the visible rocket stays on its moving hitbox.
    const float RocketY[] = {178, 178, 177, 177, 176, 166, 150, 134, 118, 102, 86, 70, 54, 39, 23, 6};
    Missile->Visual->SetRelativeLocation(FVector(0, (90.f - RocketY[Frame]) * 1.8f, 0));
}

void ATheseusGameMode::AddEnemyExhaust(ATheseusEntity* Enemy)
{
    auto* Exhaust = SpawnEntity(ETheseusEntity::Effect, Enemy->GetActorLocation());
    Exhaust->PlayAnimation(ExhaustAnimation, 10, 20, FVector2D(18, 18), true);
    Exhaust->SetActorRotation(FRotator(0, 180, 0));
    const float Offset = Enemy->EnemyRole == ETheseusEnemy::Boss ? 82.f :
        Enemy->EnemyRole == ETheseusEnemy::Bomber ? 36.f : 29.f;
    Exhaust->SetActorLocation(Enemy->GetActorLocation() + FVector(0, Offset, -1));
    Exhaust->Velocity = FVector::ZeroVector; Exhaust->Lifetime = 3600;
    Exhaust->AttachToActor(Enemy, FAttachmentTransformRules::KeepWorldTransform);
    Enemy->Exhaust = Exhaust;
}

void ATheseusGameMode::UpdatePlayerLaser(ATheseusEntity* Beam)
{
    // Source frames grow upward from the muzzle. Damage follows the visible tip,
    // once per target, rather than appearing before the firing animation.
    const float Top[] = {176, 176, 174, 174, 160, 128, 80, 33, 0, 0, 1};
    const int32 Frame = FMath::Clamp(Beam->AnimationFrame, 0, 10);
    const float Reach = (180.f - Top[Frame]) / 180.f * 600.f;
    const FVector Origin = Beam->GetActorLocation() - FVector(0, 300, 0);
    const auto Targets = Entities;
    for (auto Target : Targets)
    {
        if (!IsValid(Target) || Target->IsActorBeingDestroyed() || Target->Kind != ETheseusEntity::Enemy || Beam->LaserHits.Contains(Target)) { continue; }
        const FVector Relative = Target->GetActorLocation() - Origin;
        if (Relative.Y >= 0 && Relative.Y <= Reach && FMath::Abs(Relative.X) < Target->Radius + 5)
        { Beam->LaserHits.Add(Target); HitEnemy(Target, 60, ETheseusWeapon::Laser); }
    }
}
