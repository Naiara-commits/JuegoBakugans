#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DamageType.h"
#include "World/Throwable.h"
#include "Bomb.generated.h"

/** Damage of an explosion, so things can react only to bombs */
UCLASS()
class PROYECTO3_BAKUGANS_API UBombDamage : public UDamageType
{
	GENERATED_BODY()
};

/**
 * Throwable that lights up when thrown and explodes when it hits something or when the fuse ends.
 * It damages everything around except whoever threw it.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API ABomb : public AThrowable
{
	GENERATED_BODY()

public:
	/** A lit bomb can't be grabbed again */
	virtual void Interact_Implementation(AActor* Interactor, const FHitResult& Hit) override;

	/** Lights the fuse */
	virtual void Throw(const FVector& Velocity) override;

	/** Damages what is around and disappears */
	UFUNCTION(BlueprintCallable, Category = "Bomb")
	void Explode();

protected:
	/** Listens for hits */
	virtual void BeginPlay() override;

	/** Explodes on the first thing it hits after the throw. Off: it bounces until the fuse ends */
	UPROPERTY(EditAnywhere, Category = "Bomb")
	bool bExplodeOnHit = true;

	/** Seconds from the throw to the explosion if it hasn't exploded before */
	UPROPERTY(EditAnywhere, Category = "Bomb", meta = (ClampMin = "0.1", Units = "s"))
	float FuseTime = 3.f;

	/** How far the explosion reaches. Solid things in between protect from it */
	UPROPERTY(EditAnywhere, Category = "Bomb", meta = (ClampMin = "0", Units = "cm"))
	float Radius = 180.f;

private:
	/** Bound to Mesh->OnComponentHit */
	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);

	FTimerHandle Fuse;
	bool bLit = false;
};
