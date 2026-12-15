#include "UI/MainMenuPlayerController.h"

#include "UI/MainMenuWidget.h"

AMainMenuPlayerController::AMainMenuPlayerController()
{
	MainMenuClass = UMainMenuWidget::StaticClass();
}

void AMainMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalPlayerController())
	{
		return;
	}

	if (UMainMenuWidget* MainMenu = CreateWidget<UMainMenuWidget>(this, MainMenuClass))
	{
		MainMenu->AddToPlayerScreen();
		SetInputMode(FInputModeUIOnly());
		SetShowMouseCursor(true);
	}
}
