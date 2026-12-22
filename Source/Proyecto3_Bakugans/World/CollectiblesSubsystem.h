#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CollectiblesSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCollectiblesChanged);

/**
 * Chocolate coins and notebook page fragments picked up in the current level.
 * Pickups call AddCoins / AddPage; the HUD listens to OnChanged.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API UCollectiblesSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Collectibles")
	void AddCoins(int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category = "Collectibles")
	void AddPage();

	UFUNCTION(BlueprintPure, Category = "Collectibles")
	int32 GetCoins() const { return Coins; }

	UFUNCTION(BlueprintPure, Category = "Collectibles")
	int32 GetPages() const { return Pages; }

	UPROPERTY(BlueprintAssignable, Category = "Collectibles")
	FOnCollectiblesChanged OnChanged;

protected:
	/** Only in the game, not in editor worlds */
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	int32 Coins = 0;
	int32 Pages = 0;
};
