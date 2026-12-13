#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Activatable.h"
#include "Door.generated.h"

class UStaticMeshComponent;

/**
 * Door that slides open while enough sources keep it active, and closes when they don't.
 * It stops instead of crushing whatever is in the way.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API ADoor : public AActor, public IActivatable
{
	GENERATED_BODY()

public:
	ADoor();

	/** IActivatable: counts who is keeping it active and decides if it opens or closes */
	virtual void SetActive_Implementation(AActor* Source, bool bActive) override;

	/** Only runs while the door is moving */
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Remembers where the panel is when closed */
	virtual void BeginPlay() override;

	/** Part that moves */
	UPROPERTY(VisibleAnywhere, Category = "Door")
	TObjectPtr<UStaticMeshComponent> Panel;

	/** How many sources have to be active at once. 1 = any of them opens it */
	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "1"))
	int32 SourcesNeeded = 1;

	/** Where the panel goes when it opens, from its closed place */
	UPROPERTY(EditAnywhere, Category = "Door")
	FVector OpenOffset = FVector(0.f, 0.f, 240.f);

	/** Seconds to open or close */
	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "0.05", Units = "s"))
	float OpenTime = 0.6f;

private:
	/** Who is keeping the door active right now */
	UPROPERTY(Transient)
	TSet<TObjectPtr<AActor>> ActiveSources;

	FVector ClosedLocation = FVector::ZeroVector;

	/** 0 = closed, 1 = open */
	float Openness = 0.f;

	bool bOpen = false;
};
