#include "TheseusRules.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTheseusLoadoutTest, "Theseus.Rules.SalvageAndAttachmentLoss", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTheseusLoadoutTest::RunTest(const FString& Parameters)
{
    FTheseusLoadout Loadout;
    TestFalse(TEXT("One part cannot assemble a weapon"), Loadout.Collect());
    TestTrue(TEXT("Second part installs weapon"), Loadout.Collect());
    TestEqual(TEXT("Parts consumed"), Loadout.Parts, 0);
    TestEqual(TEXT("One attachment"), Loadout.Count(), 1);
    for (int32 Index = 0; Index < 20; ++Index) { Loadout.Collect(); }
    TestEqual(TEXT("Four slot capacity"), Loadout.Count(), 4);
    TestEqual(TEXT("Reserve is capped at one pair"), Loadout.Parts, 2);
    TestTrue(TEXT("Outer attachment can be lost"), Loadout.LoseOuterWeapon());
    TestFalse(TEXT("Last occupied slot removed"), Loadout.Slots[3]);
    TestTrue(TEXT("Reserve rebuilds empty slot"), Loadout.Install());
    TestEqual(TEXT("Reserve consumed on rebuild"), Loadout.Parts, 0);
    for (int32 Index = 0; Index < 4; ++Index) { TestTrue(TEXT("Attachment removed"), Loadout.LoseOuterWeapon()); }
    TestFalse(TEXT("Empty loadout cannot lose a weapon"), Loadout.LoseOuterWeapon());
    FTheseusLoadout Mixed;
    Mixed.Collect(ETheseusWeapon::Laser);
    Mixed.Collect(ETheseusWeapon::Missile);
    TestEqual(TEXT("Different part families do not combine"), Mixed.Count(), 0);
    TestTrue(TEXT("Matching laser pair assembles"), Mixed.Collect(ETheseusWeapon::Laser));
    TestTrue(TEXT("Matching missile pair assembles"), Mixed.Collect(ETheseusWeapon::Missile));
    TestTrue(TEXT("Slots preserve assembled weapon identity"), Mixed.Types[0] == ETheseusWeapon::Laser && Mixed.Types[1] == ETheseusWeapon::Missile);
    Mixed.LoseOuterWeapon();
    TestTrue(TEXT("Damage removes outer missile while preserving laser"), Mixed.Count() == 1 && Mixed.Types[0] == ETheseusWeapon::Laser);
    FTheseusLoadout Upgrade;
    for (int32 Index = 0; Index < 8; ++Index) { Upgrade.Collect(); }
    TestFalse(TEXT("One laser part cannot replace a full slot"), Upgrade.Collect(ETheseusWeapon::Laser));
    TestTrue(TEXT("Laser pair upgrades full blaster loadout"), Upgrade.Collect(ETheseusWeapon::Laser));
    Upgrade.Collect(ETheseusWeapon::Missile); Upgrade.Collect(ETheseusWeapon::Missile);
    TestTrue(TEXT("Missile replaces a blaster and preserves the laser"), Upgrade.Types[0] == ETheseusWeapon::Laser && Upgrade.Types[1] == ETheseusWeapon::Missile);
    for (int32 Index = 0; Index < 6; ++Index) { Upgrade.Collect(ETheseusWeapon::Laser); }
    TestTrue(TEXT("Lasers eventually replace both blasters and missiles"), Upgrade.Count() == 4 && Upgrade.Types[3] == ETheseusWeapon::Laser && Upgrade.Types[1] == ETheseusWeapon::Laser);
    Upgrade.Collect(); Upgrade.Collect(); Upgrade.Collect(ETheseusWeapon::Missile); Upgrade.Collect(ETheseusWeapon::Missile);
    TestTrue(TEXT("Lower-tier pickups never downgrade full lasers"), Upgrade.Types[0] == ETheseusWeapon::Laser && Upgrade.Types[3] == ETheseusWeapon::Laser);
    Upgrade.LoseOuterWeapon();
    TestEqual(TEXT("Stored lower-tier parts do not auto-repair damage"), Upgrade.Count(), 3);
    return true;
}
#endif
