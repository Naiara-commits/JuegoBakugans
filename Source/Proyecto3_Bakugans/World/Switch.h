#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "Switch.generated.h"

class UStaticMeshComponent;

/**
 * Turns its targets on and off when the player interacts with it.
 * With ResetTime at 0 it is a lever (stays until it is used again);
 * above 0 it is a button (goes back on its own after that time).
 */
UCLASS()
class PROYECTO3_BAKUGANS_API ASwitch : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ASwitch();

	/** IInteractable: flips the lever or presses the button */
	virtual void Interact_Implementation(AActor* Interactor, const FHitResult& Hit) override;

	/** Moves the handle and tells every target. A button also starts its way back */
	UFUNCTION(BlueprintCallable, Category = "Switch")
	void SetOn(bool bNewOn);

protected:
	/** Remembers where the handle rests */
	virtual void BeginPlay() override;

	/** Fixed part */
	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<UStaticMeshComponent> Base;

	/** Part that moves when it is on */
	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<UStaticMeshComponent> Handle;

	/** What it turns on and off (anything that is IActivatable), picked in the level */
	UPROPERTY(EditInstanceOnly, Category = "Switch")
	TArray<TObjectPtr<AActor>> Targets;

	/** Seconds until it turns itself off. 0 = never (lever) */
	UPROPERTY(EditAnywhere, Category = "Switch", meta = (ClampMin = "0", Units = "s"))
	float ResetTime = 0.f;

	/** How far the handle moves when it is on */
	UPROPERTY(EditAnywhere, Category = "Switch")
	FVector OnOffset = FVector::ZeroVector;

	/** How much the handle turns when it is on */
	UPROPERTY(EditAnywhere, Category = "Switch")
	FRotator OnRotation = FRotator::ZeroRotator;

private:
	FTransform RestPose;
	FTimerHandle ResetTimer;
	bool bOn = false;
};
