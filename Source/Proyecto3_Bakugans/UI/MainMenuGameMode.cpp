#include "UI/MainMenuGameMode.h"

#include "UI/MainMenuPlayerController.h"

AMainMenuGameMode::AMainMenuGameMode()
{
	// No pawn: players only look at the menu
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMainMenuPlayerController::StaticClass();
}
