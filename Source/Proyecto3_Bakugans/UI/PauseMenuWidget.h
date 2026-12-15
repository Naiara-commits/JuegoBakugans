#pragma once

#include "CoreMinimal.h"
#include "UI/MenuWidgetBase.h"
#include "PauseMenuWidget.generated.h"

/**
 * Pause menu (design: Menu_Opciones): a notebook page in the middle of the screen with three buttons.
 * Closing it fires OnClosed, which the player controller uses to resume the game.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API UPauseMenuWidget : public UMenuWidgetBase
{
	GENERATED_BODY()

public:
	UPauseMenuWidget(const FObjectInitializer& ObjectInitializer);

	/** Keys that open the pause menu and close it again. Escape also stops Play In Editor, so use P there */
	static TConstArrayView<FKey> GetPauseKeys();

protected:
	virtual void BuildLayout(UCanvasPanel* Root) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	UFUNCTION()
	void OpenLevelSelect();

	UFUNCTION()
	void RestartLevel();
};
