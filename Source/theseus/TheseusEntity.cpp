#include "TheseusEntity.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

void ATheseusEntity::SetBeam(float Width, float Length, FLinearColor Tint)
{
    auto* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Theseus/Art/M_Glow.M_Glow"));
    auto* Instance = UMaterialInstanceDynamic::Create(Material, this);
    if (Instance) { Instance->SetVectorParameterValue(TEXT("Tint"), Tint); Visual->SetMaterial(0, Instance); }
    Visual->SetWorldScale3D(FVector(Width / 100.f, Length / 100.f, 1));
}

ATheseusEntity::ATheseusEntity()
{
    Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sprite"));
    RootComponent = Visual;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
    Visual->SetStaticMesh(Plane.Object);
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Visual->SetCastShadow(false);
}

void ATheseusEntity::SetVisual(UTexture2D* Texture, float Size, FLinearColor Tint)
{
    auto* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Theseus/Art/M_Sprite.M_Sprite"));
    auto* Instance = UMaterialInstanceDynamic::Create(Material, this);
    if (Instance)
    {
        Instance->SetTextureParameterValue(TEXT("Sprite"), Texture);
        // First 4x7 frame from the unchanged 34x7 Unity projectile atlas.
        Instance->SetScalarParameterValue(TEXT("USpan"), Texture && Texture->GetName() == TEXT("T_Shot") ? 4.f / 34.f : 1.f);
        Instance->SetVectorParameterValue(TEXT("Tint"), Tint);
        Visual->SetMaterial(0, Instance);
    }
    Visual->SetRelativeScale3D(FVector(Size / 100.f, Size / 100.f, 1.f));
    if (Texture && Texture->GetName() == TEXT("T_Shot"))
    { Visual->SetRelativeScale3D(FVector(Size * 4.f / 7.f / 100.f, Size / 100.f, 1.f)); }
}
