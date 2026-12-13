#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BreakableBlock.generated.h"

class UMaterialInterface;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBroken, AActor*, Causer);

/**
 * Block that breaks with one kind of damage (explosions by default).
 * For now breaking only marks it with another material; OnBroken is the place for pieces, sound...
 */
UCLASS()
class PROYECTO3_BAKUGANS_API ABreakableBlock : public AActor
{
	GENERATED_BODY()

public:
	ABreakableBlock();

	/** Breaks if it is the right kind of damage */
	virtual float TakeDamage(float Damage, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintPure, Category = "Breakable")
	bool IsBroken() const { return bBroken; }

	/** Called once, when it breaks */
	UPROPERTY(BlueprintAssignable, Category = "Breakable")
	FOnBroken OnBroken;

protected:
	/** Block (an engine cube by default) */
	UPROPERTY(VisibleAnywhere, Category = "Breakable")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Only this damage (or its children) breaks it */
	UPROPERTY(EditAnywhere, Category = "Breakable")
	TSubclassOf<UDamageType> BrokenBy;

	/** Material that marks it as broken */
	UPROPERTY(EditAnywhere, Category = "Breakable")
	TObjectPtr<UMaterialInterface> BrokenMaterial;

private:
	bool bBroken = false;
};
