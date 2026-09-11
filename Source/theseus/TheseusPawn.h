#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TheseusPawn.generated.h"

class UStaticMeshComponent;
UCLASS()
class THESEUS_API ATheseusPawn : public APawn
{
    GENERATED_BODY()
public:
    ATheseusPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void RefreshWeapons();
    void MoveInArena(FVector2D Input, float DeltaSeconds);
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Ship;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus") float MoveSpeed = 360.f;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Weapons;
private:
    float ExhaustCountdown = 0.f;
};
