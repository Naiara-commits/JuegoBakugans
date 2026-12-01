#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "Throwable.generated.h"

class UStaticMeshComponent;

/**
 * Physics object that can be grabbed with the interact button, carried and thrown.
 * Children decide what happens after the throw (a bomb lights up, a block does nothing...).
 */
UCLASS()
class PROYECTO3_BAKUGANS_API AThrowable : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AThrowable();

	/** IInteractable: goes to the hands of the interactor, if it has any */
	virtual void Interact_Implementation(AActor* Interactor, const FHitResult& Hit) override;

	/** Stops being a physics object and stays at Offset from the holder */
	void Hold(APawn* Holder, const FVector& Offset);

	/** Back to physics, leaving at Velocity */
	virtual void Throw(const FVector& Velocity);

protected:
	/** What you see and what collides */
	UPROPERTY(VisibleAnywhere, Category = "Throwable")
	TObjectPtr<UStaticMeshComponent> Mesh;
};
