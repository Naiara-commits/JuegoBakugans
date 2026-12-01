#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "PushableBox.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

/**
 * Physics box that slides straight along one of its four sides when the player interacts with it.
 * Heavier boxes (MassKg) move less with the same push.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API APushableBox : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	APushableBox();

	/** IInteractable: pushes the box straight away from the side the interactor is on */
	virtual void Interact_Implementation(AActor* Interactor, const FHitResult& Hit) override;

protected:
	/** Applies MassKg to the physics body */
	virtual void BeginPlay() override;

	/** Physics body: slides and collides */
	UPROPERTY(VisibleAnywhere, Category = "Push")
	TObjectPtr<UBoxComponent> Body;

	/** What you see (an engine cube by default) */
	UPROPERTY(VisibleAnywhere, Category = "Push")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Mass of the box. With the same push, more mass means less movement */
	UPROPERTY(EditAnywhere, Category = "Push", meta = (ClampMin = "1", Units = "kg"))
	float MassKg = 50.f;

	/** Push impulse (kg·cm/s): 25000 sends a 50 kg box off at 500 cm/s */
	UPROPERTY(EditAnywhere, Category = "Push", meta = (ClampMin = "0"))
	float PushStrength = 25000.f;

private:
	/** Local axis (±X or ±Y) of the box side opposite to the interactor */
	FVector GetPushAxis(const AActor* Interactor) const;
};
