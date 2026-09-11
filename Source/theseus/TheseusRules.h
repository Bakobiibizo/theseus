#pragma once
#include "CoreMinimal.h"

// Small, engine-independent rules shared by gameplay and automation tests.
struct FTheseusLoadout
{
    static constexpr int32 SlotCount = 4;
    int32 Parts = 0;
    bool Slots[SlotCount] = {false, false, false, false};

    int32 Count() const
    {
        int32 Result = 0;
        for (bool Slot : Slots) { Result += Slot ? 1 : 0; }
        return Result;
    }

    // Keep a maximum of one ready pair while full; install it when space opens.
    bool Collect()
    {
        Parts = FMath::Min(Parts + 1, 2);
        return Install();
    }

    bool Install()
    {
        if (Parts < 2) { return false; }
        for (bool& Slot : Slots)
        {
            if (!Slot) { Slot = true; Parts -= 2; return true; }
        }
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
