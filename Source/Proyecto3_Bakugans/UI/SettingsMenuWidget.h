#pragma once

#include "CoreMinimal.h"
#include "UI/MenuWidgetBase.h"
#include "SettingsMenuWidget.generated.h"

class UBakuganUserSettings;
class UHorizontalBox;
class UVerticalBox;

/**
 * Settings screen, opened from OPTION in the main menu.
 * Options are buttons that cycle their value, so mouse, keyboard and gamepad work the same; volume is a slider.
 * Apply keeps the changes and Back drops them.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API USettingsMenuWidget : public UMenuWidgetBase
{
	GENERATED_BODY()

protected:
	virtual void BuildLayout(UCanvasPanel* Root) override;
	virtual void GoBack() override;

private:
	/** Adds a row with its label and returns it, ready for the value widget */
	UHorizontalBox* AddRow(UVerticalBox* Options, const FText& Label);

	/** Adds a row whose value is a cycling button, and returns the button's text */
	UTextBlock* AddOption(UVerticalBox* Options, const FText& Label, FName Handler);

	/** Writes the current values on the buttons */
	void Refresh();

	UFUNCTION()
	void CycleWindowMode();

	UFUNCTION()
	void CycleResolution();

	UFUNCTION()
	void CycleQuality();

	UFUNCTION()
	void ToggleVSync();

	UFUNCTION()
	void SetVolume(float Volume);

	UFUNCTION()
	void Apply();

	UPROPERTY()
	TObjectPtr<UBakuganUserSettings> Settings;

	UPROPERTY()
	TObjectPtr<UTextBlock> WindowModeValue;

	UPROPERTY()
	TObjectPtr<UTextBlock> ResolutionValue;

	UPROPERTY()
	TObjectPtr<UTextBlock> QualityValue;

	UPROPERTY()
	TObjectPtr<UTextBlock> VSyncValue;

	UPROPERTY()
	TObjectPtr<UTextBlock> VolumeValue;
};
