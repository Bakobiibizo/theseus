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
    void UpdateDamageFlash();
    void MoveInArena(FVector2D Input, float DeltaSeconds);
    void UpdateExhaust();
    void StopExhaust();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UStaticMeshComponent> Ship;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Theseus") float MoveSpeed = 360.f;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Weapons;
private:
    UPROPERTY() TObjectPtr<class ATheseusEntity> Exhaust;
};
