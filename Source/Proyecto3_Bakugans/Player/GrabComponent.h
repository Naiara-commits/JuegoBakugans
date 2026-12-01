#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GrabComponent.generated.h"

class AThrowable;

/**
 * Hands of its owner: carries one throwable at a time above the head and throws it forward in an arc.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROYECTO3_BAKUGANS_API UGrabComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGrabComponent();

	/** Takes the object, unless the hands are full */
	UFUNCTION(BlueprintCallable, Category = "Grab")
	void Grab(AThrowable* Object);

	/** Throws what it is holding, if anything */
	UFUNCTION(BlueprintCallable, Category = "Grab")
	void Throw();

	UFUNCTION(BlueprintPure, Category = "Grab")
	bool IsHolding() const;

protected:
	/** Where the object is carried, from the center of the owner */
	UPROPERTY(EditDefaultsOnly, Category = "Grab")
	FVector HoldOffset = FVector(0.f, 0.f, 140.f);

	/** Forward speed of the throw */
	UPROPERTY(EditDefaultsOnly, Category = "Grab", meta = (ClampMin = "0", Units = "cm/s"))
	float ThrowSpeed = 900.f;

	/** Upward speed of the throw: more lift, higher arc */
	UPROPERTY(EditDefaultsOnly, Category = "Grab", meta = (ClampMin = "0", Units = "cm/s"))
	float ThrowLift = 250.f;

private:
	UPROPERTY(Transient)
	TObjectPtr<AThrowable> Held;
};
