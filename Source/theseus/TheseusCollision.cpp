#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Components/StaticMeshComponent.h"

int32 ATheseusGameMode::PlayerSegmentHit(FVector Start, FVector End, float Radius) const
{
    Start.Z = End.Z = 0;
    const FVector Travel = End - Start;
    int32 Hit = NoPlayerHit;
    float First = 2.f;
    auto Circle = [&](FVector Center, float BodyRadius, int32 Bay)
    {
        Center.Z = 0;
        const float R = Radius + BodyRadius;
        const FVector Relative = Start - Center;
        const float A = Travel.SizeSquared();
        float T = 0;
        if (Relative.SizeSquared() > R * R)
        {
            if (A <= SMALL_NUMBER) { return; }
            const float B = FVector::DotProduct(Relative, Travel);
            const float Disc = B * B - A * (Relative.SizeSquared() - R * R);
            if (Disc < 0) { return; }
            T = (-B - FMath::Sqrt(Disc)) / A;
            if (T < 0 || T > 1) { return; }
        }
        if (T < First) { First = T; Hit = Bay; }
    };
    Circle(Player->GetActorLocation(), 16.f, INDEX_NONE);
    for (int32 Bay = 0; Bay < FTheseusLoadout::SlotCount; ++Bay)
    { if (Loadout.Slots[Bay]) { Circle(Player->Weapons[Bay]->GetComponentLocation(), 12.f, Bay); } }
    return Hit;
}

int32 ATheseusGameMode::PlayerBeamHit(FVector Center, float Width, float Length) const
{
    auto Overlaps = [&](FVector Position, float Radius)
    {
        const float X = FMath::Max(0.f, FMath::Abs(Position.X - Center.X) - Width * .5f);
        const float Y = FMath::Max(0.f, FMath::Abs(Position.Y - Center.Y) - Length * .5f);
        return X * X + Y * Y <= Radius * Radius;
    };
    if (Overlaps(Player->GetActorLocation(), 16)) { return INDEX_NONE; }
    for (int32 Bay = 0; Bay < FTheseusLoadout::SlotCount; ++Bay)
    { if (Loadout.Slots[Bay] && Overlaps(Player->Weapons[Bay]->GetComponentLocation(), 12)) { return Bay; } }
    return NoPlayerHit;
}
