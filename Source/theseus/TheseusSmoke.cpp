#include "TheseusGameMode.h"
#include "TheseusPawn.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "UnrealClient.h"

// Executed only when explicitly launched with -TheseusSmokeTest.
void ATheseusGameMode::CheckSmoke(bool Condition, const TCHAR* Description)
{
    ++SmokeChecks;
    if (!Condition) { bSmokeFailed = true; }
    UE_LOG(LogTemp, Display, TEXT("THESEUS_CHECK %s: %s"), Condition ? TEXT("PASS") : TEXT("FAIL"), Description);
}

void ATheseusGameMode::TickSmoke(float DeltaSeconds)
{
    SmokeTime += DeltaSeconds;
    if (SmokeStage == 0)
    {
        CheckSmoke(PlayerTexture && EnemyTexture && PartTexture && ShotTexture && FireSound && HitSound && PickupSound && Music, TEXT("Imported assets load"));
        CheckSmoke(IsValid(Player) && Player->GetController(), TEXT("Player spawned and possessed"));
        const FVector Start = Player->GetActorLocation();
        Player->MoveInArena(FVector2D(1, 1), .1f);
        CheckSmoke(FMath::IsNearlyEqual(FVector::Dist2D(Start, Player->GetActorLocation()), Player->MoveSpeed * .1f, .01f), TEXT("Diagonal movement is normalized"));
        CheckSmoke(Player->GetActorLocation().X < Start.X && Player->GetActorLocation().Y > Start.Y, TEXT("Right and up use camera-aligned directions"));
        Player->MoveInArena(FVector2D(1, 1), 10.f);
        CheckSmoke(FMath::IsNearlyEqual(Player->GetActorLocation().X, -550.f) && FMath::IsNearlyEqual(Player->GetActorLocation().Y, 235.f), TEXT("Movement clamps to arena bounds"));
        Player->SetActorLocation(Start);
        auto* Target = SpawnEntity(ETheseusEntity::Enemy, FVector(0, -70, 5));
        Target->Velocity = FVector::ZeroVector;
        SmokeStage = 1;
    }
    if (SmokeStage == 1)
    {
        Fire();
        if (Kills > 0)
        {
            CheckSmoke(Kills == 1, TEXT("Real projectile collision destroys enemy"));
            for (auto Entity : Entities)
            {
                if (Entity->Kind == ETheseusEntity::Salvage) { Player->SetActorLocation(Entity->GetActorLocation()); break; }
            }
            SmokeStage = 2;
        }
    }
    else if (SmokeStage == 2 && Loadout.Parts == 1)
    {
        CheckSmoke(true, TEXT("Enemy drop collected through overlap"));
        SpawnEntity(ETheseusEntity::Salvage, Player->GetActorLocation());
        SmokeStage = 3;
    }
    else if (SmokeStage == 3 && Loadout.Count() == 1)
    {
        CheckSmoke(Loadout.Parts == 0, TEXT("Two parts assemble one weapon"));
        ShotCooldown = 0;
        const int32 Before = Entities.Num();
        Fire();
        CheckSmoke(Entities.Num() == Before + 2, TEXT("Installed weapon adds a projectile"));
        // Reproduce the reported case: multiple weapons and one spare part.
        CollectPart(); CollectPart(); CollectPart();
        SpawnEntity(ETheseusEntity::EnemyShot, Player->GetActorLocation());
        SmokeStage = 4;
    }
    else if (SmokeStage == 4 && Loadout.Count() == 1)
    {
        CheckSmoke(Hull == 3, TEXT("Attachment absorbs hit before hull"));
        const bool HasSalvage = Entities.ContainsByPredicate([](const auto& Entity)
        { return IsValid(Entity) && !Entity->IsActorBeingDestroyed() && Entity->Kind == ETheseusEntity::Salvage; });
        CheckSmoke(!HasSalvage, TEXT("Destroyed player weapon creates no collectible salvage"));
        CheckSmoke(Loadout.Parts == 1, TEXT("Weapon damage preserves existing spare parts"));
        DamagePlayer();
        CheckSmoke(Hull == 3, TEXT("Damage grace period prevents repeated hit"));
        SmokeStage = 7;
        SmokeTime = 0;
    }
    else if (SmokeStage == 7 && SmokeTime > 1.5f)
    {
        CheckSmoke(Loadout.Count() == 1 && Loadout.Parts == 1, TEXT("Lost weapon stays lost after the pickup and immunity windows"));
        for (int32 Part = 0; Part < 9; ++Part) { CollectPart(); }
        Invulnerability = 0;
        DamagePlayer();
        CheckSmoke(Loadout.Count() == 3 && Loadout.Parts == 2, TEXT("Stored reserve does not auto-repair weapon damage"));
        for (auto Entity : Entities) { if (IsValid(Entity)) { Entity->Destroy(); } }
        Entities.Empty();
        Loadout = FTheseusLoadout();
        Player->RefreshWeapons();
        for (int32 Hit = 0; Hit < 3; ++Hit) { Invulnerability = 0; DamagePlayer(); }
        CheckSmoke(bGameOver && Hull == 0, TEXT("Three hull hits end run"));
        RestartRun();
        CheckSmoke(!bGameOver && Hull == 3 && Kills == 0 && Loadout.Count() == 0 && Entities.IsEmpty(), TEXT("Restart clears run state"));
        // A stable rendered scene is left briefly for screenshot verification.
        CollectPart(); CollectPart(); CollectPart(); CollectPart();
        SpawnEntity(ETheseusEntity::Enemy, FVector(-180, 170, 5))->Velocity = FVector::ZeroVector;
        SpawnEntity(ETheseusEntity::Enemy, FVector(180, 100, 5))->Velocity = FVector::ZeroVector;
        SpawnEntity(ETheseusEntity::Salvage, FVector(80, -100, 5));
        SmokeStage = 5;
        SmokeTime = 0;
    }
    else if (SmokeStage == 5 && SmokeTime > 2)
    {
        if (auto* PC = GetWorld()->GetFirstPlayerController())
        {
            FVector ViewLocation; FRotator ViewRotation; FVector2D Screen;
            PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
            PC->ProjectWorldLocationToScreen(Player->GetActorLocation(), Screen);
            UE_LOG(LogTemp, Display, TEXT("THESEUS_VIEW target=%s location=%s rotation=%s player=%s screen=%s"), *GetNameSafe(PC->GetViewTarget()), *ViewLocation.ToString(), *ViewRotation.ToString(), *Player->GetActorLocation().ToString(), *Screen.ToString());
        }
        IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir() / TEXT("Automation")), true);
        FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Automation/Theseus.png"), false, false);
        SmokeStage = 6;
    }
    else if (SmokeStage == 6 && SmokeTime > 4) { FinishSmoke(); }
    if (SmokeStage < 5 && SmokeTime > 20) { CheckSmoke(false, TEXT("Gameplay smoke timed out")); FinishSmoke(); }
}

void ATheseusGameMode::FinishSmoke()
{
    IFileManager::Get().MakeDirectory(*(FPaths::ProjectSavedDir() / TEXT("Automation")), true);
    FFileHelper::SaveStringToFile(FString::Printf(TEXT("{\"passed\":%s,\"checks\":%d}"), bSmokeFailed ? TEXT("false") : TEXT("true"), SmokeChecks), *(FPaths::ProjectSavedDir() / TEXT("Automation/smoke.json")));
    UE_LOG(LogTemp, Display, TEXT("THESEUS_SMOKE %s"), bSmokeFailed ? TEXT("FAIL") : TEXT("PASS"));
    FPlatformMisc::RequestExitWithStatus(false, bSmokeFailed ? 1 : 0);
}
