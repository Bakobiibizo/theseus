#include "TheseusEntity.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

void ATheseusEntity::PlayAnimation(UTexture2D* Texture, int32 Frames, float FramesPerSecond, FVector2D Size, bool Loop, int32 Columns)
{
    const bool SoftAlpha = Texture && Texture->GetName().StartsWith(TEXT("T_Shield"));
    auto* Material = LoadObject<UMaterialInterface>(nullptr, SoftAlpha ?
        TEXT("/Game/Theseus/Art/M_AnimatedEffect.M_AnimatedEffect") : TEXT("/Game/Theseus/Art/M_AnimatedSprite.M_AnimatedSprite"));
    AnimationMaterial = UMaterialInstanceDynamic::Create(Material, this);
    AnimationFrames = FMath::Max(1, Frames); AnimationRate = FramesPerSecond;
    AnimationColumns = Columns > 0 ? Columns : AnimationFrames;
    AnimationRows = FMath::DivideAndRoundUp(AnimationFrames, AnimationColumns);
    AnimationTime = 0; AnimationFrame = 0; bAnimationLoop = Loop;
    const bool SpacedBlasterAtlas = Texture && Texture->GetName() == TEXT("T_Shot");
    AnimationStride = SpacedBlasterAtlas ? 6.f / 34.f : 1.f / AnimationColumns;
    if (AnimationMaterial)
    {
        AnimationMaterial->SetTextureParameterValue(TEXT("Sprite"), Texture);
        AnimationMaterial->SetScalarParameterValue(TEXT("USpan"), SpacedBlasterAtlas ? 4.f / 34.f : 1.f / AnimationColumns);
        AnimationMaterial->SetScalarParameterValue(TEXT("UOffset"), 0);
        AnimationMaterial->SetScalarParameterValue(TEXT("VSpan"), 1.f / AnimationRows);
        AnimationMaterial->SetScalarParameterValue(TEXT("VOffset"), 0);
        Visual->SetMaterial(0, AnimationMaterial);
    }
    Visual->SetWorldScale3D(FVector(Size.X / 100.f, Size.Y / 100.f, 1));
}

void ATheseusEntity::UpdateAnimation(float DeltaSeconds)
{
    if (!AnimationMaterial) { return; }
    AnimationTime += FMath::Max(0.f, DeltaSeconds);
    const int32 Frame = FMath::FloorToInt(AnimationTime * AnimationRate);
    SetAnimationFrame(bAnimationLoop ? Frame % AnimationFrames : FMath::Min(Frame, AnimationFrames - 1));
}

void ATheseusEntity::SetAnimationFrame(int32 Frame)
{
    AnimationFrame = FMath::Clamp(Frame, 0, AnimationFrames - 1);
    if (AnimationMaterial)
    {
        AnimationMaterial->SetScalarParameterValue(TEXT("UOffset"), (AnimationFrame % AnimationColumns) * AnimationStride);
        AnimationMaterial->SetScalarParameterValue(TEXT("VOffset"), float(AnimationFrame / AnimationColumns) / AnimationRows);
    }
}

void ATheseusEntity::BeginLaserCharge(FLinearColor Tint)
{
    ChargeTint = Tint;
    auto* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Theseus/Art/M_LaserCharge.M_LaserCharge"));
    ChargeMaterial = UMaterialInstanceDynamic::Create(Material, this);
    Visual->SetMaterial(0, ChargeMaterial);
    Visual->SetRelativeLocation(FVector(0, BeamLength * .5f, 12));
    UpdateLaserCharge();
}

void ATheseusEntity::UpdateLaserCharge()
{
    if (!ChargeMaterial) { return; }
    const float Charge = FMath::Clamp(Age / FMath::Max(.01f, BeamDelay), 0.f, 1.f);
    const float Size = 14.f + 10.f * Charge;
    Visual->SetWorldScale3D(FVector(Size / 100.f, Size / 100.f, 1));
    ChargeMaterial->SetVectorParameterValue(TEXT("Tint"), ChargeTint * (1.f + 5.f * Charge));
}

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
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    Visual->SetupAttachment(RootComponent);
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

void ATheseusEntity::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (IsValid(Exhaust)) { Exhaust->Destroy(); }
    Super::EndPlay(EndPlayReason);
}
