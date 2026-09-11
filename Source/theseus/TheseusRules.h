#pragma once
#include "CoreMinimal.h"

enum class ETheseusWeapon : uint8 { Blaster, Laser, Missile };
enum class ETheseusEnemy : uint8 { Scout, Hunter, Bomber, Boss };
enum class ETheseusPattern : uint8 { Aimed, Fan, Alternating };

// Small, engine-independent rules shared by gameplay and automation tests.
struct FTheseusLoadout
{
    static constexpr int32 SlotCount = 4;
    int32 Parts = 0;
    int32 LaserParts = 0;
    int32 MissileParts = 0;
    bool Slots[SlotCount] = {false, false, false, false};
    ETheseusWeapon Types[SlotCount] = {};
    static int32 Priority(ETheseusWeapon Kind)
    { return Kind == ETheseusWeapon::Laser ? 2 : Kind == ETheseusWeapon::Missile ? 1 : 0; }

    int32& PartsFor(ETheseusWeapon Kind)
    {
        if (Kind == ETheseusWeapon::Laser) { return LaserParts; }
        if (Kind == ETheseusWeapon::Missile) { return MissileParts; }
        return Parts;
    }

    int32 Count() const
    {
        int32 Result = 0;
        for (bool Slot : Slots) { Result += Slot ? 1 : 0; }
        return Result;
    }

    // Keep a maximum of one ready pair while full; install it when space opens.
    bool Collect(ETheseusWeapon Kind = ETheseusWeapon::Blaster)
    {
        int32& Reserve = PartsFor(Kind);
        Reserve = FMath::Min(Reserve + 1, 2);
        return Install(Kind);
    }

    bool Install(ETheseusWeapon Kind = ETheseusWeapon::Blaster)
    {
        int32& Reserve = PartsFor(Kind);
        if (Reserve < 2) { return false; }
        for (int32 Index = 0; Index < SlotCount; ++Index)
        {
            if (!Slots[Index]) { Slots[Index] = true; Types[Index] = Kind; Reserve -= 2; return true; }
        }
        int32 Replace = INDEX_NONE;
        for (int32 Index = 0; Index < SlotCount; ++Index)
        {
            if (Priority(Types[Index]) < Priority(Kind) &&
                (Replace == INDEX_NONE || Priority(Types[Index]) < Priority(Types[Replace]))) { Replace = Index; }
        }
        if (Replace != INDEX_NONE) { Types[Replace] = Kind; Reserve -= 2; return true; }
        return false;
    }

    bool LoseOuterWeapon()
    {
        for (int32 Index = SlotCount - 1; Index >= 0; --Index)
        {
            if (Slots[Index]) { Slots[Index] = false; return true; }
        }
        return false;
    }
};
