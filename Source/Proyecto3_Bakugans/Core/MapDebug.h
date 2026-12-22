#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Info.h"
#include "MapDebug.generated.h"

/**
 * Place one in a map to play it with the debug already on.
 * When the game ends the switches go back to how they were, so other maps aren't affected.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API AMapDebug : public AInfo
{
	GENERATED_BODY()

protected:
	/** Turns on the switches of this map */
	virtual void BeginPlay() override;

	/** Puts them back */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Console switches to turn on: game.Debug.All, or only the ones this map needs (see Core/Debug.h) */
	UPROPERTY(EditAnywhere, Category = "Debug")
	TArray<FString> Switches = { TEXT("game.Debug.All") };

private:
	/** Value each switch had before this map */
	TMap<FString, int32> OldValues;
};
