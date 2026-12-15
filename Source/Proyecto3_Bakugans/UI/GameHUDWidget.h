#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameHUDWidget.generated.h"

class UCanvasPanel;
class UHeartsWidget;

/**
 * In-game HUD: for now the hearts, in the top-left corner.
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
	UPROPERTY()
	TObjectPtr<UCanvasPanel> Root;
};
