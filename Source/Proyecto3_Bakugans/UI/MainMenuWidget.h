#pragma once

#include "CoreMinimal.h"
#include "UI/MenuWidgetBase.h"
#include "MainMenuWidget.generated.h"

/** Title screen (design: Pantalla_Inicio): START, OPTION and EXIT */
UCLASS()
class PROYECTO3_BAKUGANS_API UMainMenuWidget : public UMenuWidgetBase
{
	GENERATED_BODY()

public:
	UMainMenuWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BuildLayout(UCanvasPanel* Root) override;

	/** Nothing to go back to: quitting is its own option */
	virtual void GoBack() override {}

private:
	UFUNCTION()
	void OpenLevelSelect();

	UFUNCTION()
	void OpenSettings();

	UFUNCTION()
	void QuitGame();
};
