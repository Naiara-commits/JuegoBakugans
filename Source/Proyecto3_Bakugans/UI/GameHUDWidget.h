#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameHUDWidget.generated.h"

class UCanvasPanel;
class UHeartsWidget;
class UTextBlock;
class UVerticalBox;

/**
 * In-game HUD: hearts in the top-left corner, coins and page fragments in the top-right one.
 * Everything is anchored to a corner, so it keeps its place and scales with any resolution.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API UGameHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Creates the hearts row in its corner and returns it */
	UHeartsWidget* AddHearts(TSubclassOf<UHeartsWidget> HeartsClass);

protected:
	virtual void NativeOnInitialized() override;

private:
	UTextBlock* AddCounter(UVerticalBox* Counters);

	/** Writes the current coins and pages */
	UFUNCTION()
	void Refresh();

	UPROPERTY()
	TObjectPtr<UCanvasPanel> Root;

	UPROPERTY()
	TObjectPtr<UTextBlock> CoinsText;

	UPROPERTY()
	TObjectPtr<UTextBlock> PagesText;
};
