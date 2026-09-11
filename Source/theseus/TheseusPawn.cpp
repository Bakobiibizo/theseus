#include "TheseusPawn.h"
#include "TheseusGameMode.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ATheseusPawn::ATheseusPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    Ship = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ship"));
    RootComponent = Ship;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
    Ship->SetStaticMesh(Plane.Object);
    Ship->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Ship->SetCastShadow(false);
    Ship->SetRelativeScale3D(FVector(.56f, .56f, 1.f));
    for (int32 Index = 0; Index < 4; ++Index)
    {
        auto* Weapon = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Weapon%d"), Index + 1));
        Weapon->SetupAttachment(Ship);
        Weapon->SetStaticMesh(Plane.Object);
        Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Weapon->SetCastShadow(false);
        Weapons.Add(Weapon);
    }
}

void ATheseusPawn::BeginPlay()
{
    Super::BeginPlay();
    auto* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Theseus/Art/M_Sprite.M_Sprite"));
    if (auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>())
    {
        auto* Instance = UMaterialInstanceDynamic::Create(Material, this);
        if (Instance)
        {
            Instance->SetTextureParameterValue(TEXT("Sprite"), Mode->PlayerTexture);
            Instance->SetVectorParameterValue(TEXT("Tint"), FLinearColor::White);
            Ship->SetMaterial(0, Instance);
        }
        for (int32 Index = 0; Index < Weapons.Num(); ++Index)
        {
            auto* WeaponMaterial = UMaterialInstanceDynamic::Create(Material, this);
            if (WeaponMaterial)
            {
                WeaponMaterial->SetTextureParameterValue(TEXT("Sprite"), Mode->PartTexture);
                WeaponMaterial->SetVectorParameterValue(TEXT("Tint"), FLinearColor(.4f, 1.f, .9f));
                Weapons[Index]->SetMaterial(0, WeaponMaterial);
            }
            Weapons[Index]->SetRelativeLocation(FVector(ATheseusGameMode::WeaponOffset(Index) / .56f, 0, 2));
            Weapons[Index]->SetRelativeRotation(FRotator(0, 180, 0));
            Weapons[Index]->SetRelativeScale3D(FVector(.8f, .8f, 1.f));
        }
    }
    RefreshWeapons();
}

void ATheseusPawn::RefreshWeapons()
{
    if (auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>())
    {
        for (int32 Index = 0; Index < Weapons.Num(); ++Index)
        {
            Weapons[Index]->SetVisibility(Mode->Loadout.Slots[Index]);
            if (auto* Material = Cast<UMaterialInstanceDynamic>(Weapons[Index]->GetMaterial(0)))
            {
                Material->SetTextureParameterValue(TEXT("Sprite"), Mode->MountTextureFor(Mode->Loadout.Types[Index], ATheseusGameMode::WeaponOffset(Index) > 0));
                Material->SetVectorParameterValue(TEXT("Tint"), FLinearColor::White);
            }
        }
    }
    UpdateDamageFlash();
}

void ATheseusPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>();
    auto* PC = Cast<APlayerController>(Controller);
    if (!Mode || !PC || !Mode->IsPlaying() || Mode->bSmokeTest) { return; }
    FVector Direction(
        (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right) ? 1.f : 0.f) - (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left) ? 1.f : 0.f),
        (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up) ? 1.f : 0.f) - (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down) ? 1.f : 0.f), 0);
    MoveInArena(FVector2D(Direction.X, Direction.Y), DeltaSeconds);
    UpdateExhaust();
    if (PC->IsInputKeyDown(EKeys::SpaceBar) || PC->IsInputKeyDown(EKeys::LeftMouseButton)) { Mode->Fire(); }
    UpdateDamageFlash();
}

void ATheseusPawn::UpdateDamageFlash()
{
    auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>();
    if (!Mode) { return; }
    const bool bVisible = Mode->Invulnerability <= 0.f || FMath::Fmod(Mode->Invulnerability, .16f) < .08f;
    Ship->SetVisibility(bVisible);
    for (int32 Index = 0; Index < Weapons.Num(); ++Index)
    {
        Weapons[Index]->SetVisibility(bVisible && Mode->Loadout.Slots[Index]);
    }
}

void ATheseusPawn::MoveInArena(FVector2D Input, float DeltaSeconds)
{
    // Camera looks down +Z with screen-right along -X and screen-up along +Y.
    const FVector Direction(-Input.X, Input.Y, 0);
    FVector Position = GetActorLocation() + Direction.GetSafeNormal() * MoveSpeed * FMath::Max(0.f, DeltaSeconds);
    Position.X = FMath::Clamp(Position.X, -550.f, 550.f);
    Position.Y = FMath::Clamp(Position.Y, -275.f, 235.f);
    SetActorLocation(Position);
}

void ATheseusPawn::UpdateExhaust()
{
    auto* Mode = GetWorld()->GetAuthGameMode<ATheseusGameMode>();
    if (!Mode || !Mode->PlayerExhaustAnimation) { return; }
    if (!IsValid(Exhaust) || Exhaust->IsActorBeingDestroyed())
    {
        Exhaust = Mode->SpawnEntity(ETheseusEntity::Effect, GetActorLocation());
        Exhaust->PlayAnimation(Mode->PlayerExhaustAnimation, 10, 20, FVector2D(18, 18), true);
        Exhaust->SetActorRotation(FRotator(0, 180, 0));
        Exhaust->Velocity = FVector::ZeroVector;
        Exhaust->Lifetime = 3600.f;
    }
    Exhaust->SetActorLocation(GetActorLocation() + FVector(0, -29, 5));
}

void ATheseusPawn::StopExhaust()
{
    if (IsValid(Exhaust)) { Exhaust->Destroy(); }
}
