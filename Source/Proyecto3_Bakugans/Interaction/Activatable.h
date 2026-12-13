#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Activatable.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UActivatable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Anything that can be turned on and off from somewhere else: doors, platforms, traps...
 * Whoever turns it on (a lever, a button, an enemy dying...) doesn't need to know what it is.
 */
class PROYECTO3_BAKUGANS_API IActivatable
{
	GENERATED_BODY()

public:
	/** Source is who turns it on or off, so the same thing can listen to several sources at once */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Activation")
	void SetActive(AActor* Source, bool bActive);
};
