#include "UI/SettingsMenuWidget.h"

#include "UI/BakuganUserSettings.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/SizeBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Kismet/KismetSystemLibrary.h"

#define LOCTEXT_NAMESPACE "SettingsMenu"

namespace
{
	/** Left edge of the options column: a fraction of the screen width plus a fixed margin */
	constexpr float ColumnX = 0.18f;
	constexpr float ColumnMargin = 48.f;

	/** Width of the label column, so every value lines up */
	constexpr float LabelWidth = 420.f;

	/** Low, Medium, High and Epic */
	constexpr int32 NumQualityLevels = 4;

	FText AsPlainNumber(int32 Value)
	{
		return FText::AsNumber(Value, &FNumberFormattingOptions::DefaultNoGrouping());
	}
}

void USettingsMenuWidget::BuildLayout(UCanvasPanel* Root)
{
	Settings = UBakuganUserSettings::Get();
	// Snapshot of the current values, so Back can always go back to them
	Settings->SaveSettings();

	Place(Root, MakeText(LOCTEXT("Title", "Ajustes"), 48), FAnchors(ColumnX, 0.1f), FVector2D(ColumnMargin, 0.f));

	UVerticalBox* Options = WidgetTree->ConstructWidget<UVerticalBox>();
	Place(Root, Options, FAnchors(ColumnX, 0.25f), FVector2D(ColumnMargin, 0.f));
	WindowModeValue = AddOption(Options, LOCTEXT("WindowMode", "Modo de ventana"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, CycleWindowMode));
	ResolutionValue = AddOption(Options, LOCTEXT("Resolution", "Resolución"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, CycleResolution));
	QualityValue = AddOption(Options, LOCTEXT("Quality", "Calidad gráfica"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, CycleQuality));
	VSyncValue = AddOption(Options, LOCTEXT("VSync", "Sincronización vertical"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, ToggleVSync));

	// Volume is a slider rather than a cycling button
	UHorizontalBox* VolumeRow = AddRow(Options, LOCTEXT("Volume", "Volumen general"));
	USizeBox* SliderBox = WidgetTree->ConstructWidget<USizeBox>();
	SliderBox->SetWidthOverride(300.f);
	USlider* VolumeSlider = WidgetTree->ConstructWidget<USlider>();
	VolumeSlider->SetStepSize(0.05f);
	VolumeSlider->SetValue(Settings->GetMasterVolume());
	VolumeSlider->OnValueChanged.AddDynamic(this, &USettingsMenuWidget::SetVolume);
	SliderBox->AddChild(VolumeSlider);
	VolumeRow->AddChild(SliderBox);
	VolumeValue = MakeText(FText::GetEmpty());
	VolumeRow->AddChild(VolumeValue);

	UHorizontalBox* Actions = WidgetTree->ConstructWidget<UHorizontalBox>();
	Place(Root, Actions, FAnchors(1.f, 1.f), FVector2D(-64.f, -48.f), FVector2D(1.f, 1.f));
	AddButton(Actions, LOCTEXT("Back", "Volver"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, GoBack));
	AddButton(Actions, LOCTEXT("Apply", "Aplicar"), GET_FUNCTION_NAME_CHECKED(USettingsMenuWidget, Apply));

	Refresh();
}

UHorizontalBox* USettingsMenuWidget::AddRow(UVerticalBox* Options, const FText& Label)
{
	UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
	Options->AddChildToVerticalBox(Row)->SetPadding(FMargin(0.f, 0.f, 0.f, 12.f));

	USizeBox* LabelBox = WidgetTree->ConstructWidget<USizeBox>();
	LabelBox->SetWidthOverride(LabelWidth);
	LabelBox->AddChild(MakeText(Label));
	Row->AddChild(LabelBox);
	return Row;
}

UTextBlock* USettingsMenuWidget::AddOption(UVerticalBox* Options, const FText& Label, FName Handler)
{
	return Cast<UTextBlock>(AddButton(AddRow(Options, Label), FText::GetEmpty(), Handler)->GetContent());
}

void USettingsMenuWidget::Refresh()
{
	// Same order as EWindowMode, which indexes it
	const FText WindowModes[EWindowMode::NumWindowModes] = { LOCTEXT("Fullscreen", "Pantalla completa"), LOCTEXT("Borderless", "Ventana sin bordes"), LOCTEXT("Windowed", "Ventana") };
	const FText Qualities[NumQualityLevels] = { LOCTEXT("Low", "Baja"), LOCTEXT("Medium", "Media"), LOCTEXT("High", "Alta"), LOCTEXT("Epic", "Épica") };

	const FIntPoint Resolution = Settings->GetScreenResolution();
	const int32 Quality = Settings->GetOverallScalabilityLevel();

	WindowModeValue->SetText(WindowModes[Settings->GetFullscreenMode()]);
	ResolutionValue->SetText(FText::Format(LOCTEXT("ResolutionFormat", "{0} × {1}"), AsPlainNumber(Resolution.X), AsPlainNumber(Resolution.Y)));
	QualityValue->SetText(Quality >= 0 && Quality < NumQualityLevels ? Qualities[Quality] : LOCTEXT("Custom", "Personalizada"));
	VSyncValue->SetText(Settings->IsVSyncEnabled() ? LOCTEXT("On", "Sí") : LOCTEXT("Off", "No"));
	VolumeValue->SetText(FText::AsPercent(Settings->GetMasterVolume()));
}

void USettingsMenuWidget::CycleWindowMode()
{
	Settings->SetFullscreenMode(static_cast<EWindowMode::Type>((Settings->GetFullscreenMode() + 1) % EWindowMode::NumWindowModes));
	Refresh();
}

void USettingsMenuWidget::CycleResolution()
{
	TArray<FIntPoint> Resolutions;
	if (UKismetSystemLibrary::GetSupportedFullscreenResolutions(Resolutions) && !Resolutions.IsEmpty())
	{
		// An unknown current resolution (INDEX_NONE) starts again from the first one
		const int32 Current = Resolutions.Find(Settings->GetScreenResolution());
		Settings->SetScreenResolution(Resolutions[(Current + 1) % Resolutions.Num()]);
		Refresh();
	}
}

void USettingsMenuWidget::CycleQuality()
{
	// A custom level (-1) or Cinematic (4) goes back to Low
	const int32 Quality = Settings->GetOverallScalabilityLevel();
	Settings->SetOverallScalabilityLevel(Quality >= 0 && Quality < NumQualityLevels - 1 ? Quality + 1 : 0);
	Refresh();
}

void USettingsMenuWidget::ToggleVSync()
{
	Settings->SetVSyncEnabled(!Settings->IsVSyncEnabled());
	Refresh();
}

void USettingsMenuWidget::SetVolume(float Volume)
{
	Settings->SetMasterVolume(Volume);
	Refresh();
}

void USettingsMenuWidget::Apply()
{
	Settings->ApplySettings(false);
	Refresh();
}

void USettingsMenuWidget::GoBack()
{
	// Back to the saved values; the volume was already playing at the new level
	Settings->LoadSettings(true);
	Settings->ApplyVolume();
	Close();
}

#undef LOCTEXT_NAMESPACE
