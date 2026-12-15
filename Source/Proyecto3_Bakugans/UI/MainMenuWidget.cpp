#include "UI/MainMenuWidget.h"

#include "UI/LevelSelectWidget.h"
#include "UI/SettingsMenuWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetSystemLibrary.h"

#define LOCTEXT_NAMESPACE "MainMenu"

UMainMenuWidget::UMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Background = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(TEXT("/Game/UI/Art/T_UI_MainMenu.T_UI_MainMenu")));
}

void UMainMenuWidget::BuildLayout(UCanvasPanel* Root)
{
	// The art has the title painted; without it, a placeholder until the game has a name
	if (!HasArt())
	{
		Place(Root, MakeText(LOCTEXT("Title", "Nombre del juego"), 72), FAnchors(0.5f, 0.24f), FVector2D::ZeroVector, FVector2D(0.5f, 0.5f));
	}

	PlaceButton(Root, LOCTEXT("Start", "START"), GET_FUNCTION_NAME_CHECKED(UMainMenuWidget, OpenLevelSelect), FVector2D(0.44f, 0.45f));
	PlaceButton(Root, LOCTEXT("Option", "OPTION"), GET_FUNCTION_NAME_CHECKED(UMainMenuWidget, OpenSettings), FVector2D(0.58f, 0.58f));
	PlaceButton(Root, LOCTEXT("Exit", "EXIT"), GET_FUNCTION_NAME_CHECKED(UMainMenuWidget, QuitGame), FVector2D(0.5f, 0.73f));
}

void UMainMenuWidget::OpenLevelSelect()
{
	OpenSubMenu(ULevelSelectWidget::StaticClass());
}

void UMainMenuWidget::OpenSettings()
{
	OpenSubMenu(USettingsMenuWidget::StaticClass());
}

void UMainMenuWidget::QuitGame()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

#undef LOCTEXT_NAMESPACE
