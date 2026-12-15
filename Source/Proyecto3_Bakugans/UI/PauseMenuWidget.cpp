#include "UI/PauseMenuWidget.h"

#include "UI/LevelSelectWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"

#define LOCTEXT_NAMESPACE "PauseMenu"

UPauseMenuWidget::UPauseMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Background = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(TEXT("/Game/UI/Art/T_UI_PauseMenu.T_UI_PauseMenu")));
	ArtButtonSize = FVector2D(440.f, 130.f);
}

TConstArrayView<FKey> UPauseMenuWidget::GetPauseKeys()
{
	static const FKey PauseKeys[] = { EKeys::Escape, EKeys::P, EKeys::Gamepad_Special_Right };
	return PauseKeys;
}

void UPauseMenuWidget::BuildLayout(UCanvasPanel* Root)
{
	// Without art, a plain panel stands in for the page the buttons sit on
	if (!HasArt())
	{
		UImage* Page = WidgetTree->ConstructWidget<UImage>();
		Page->SetColorAndOpacity(FLinearColor(0.9f, 0.9f, 0.9f));
		Fill(Root, Page, FAnchors(0.11f, 0.06f, 0.9f, 0.9f));
	}

	PlaceButton(Root, LOCTEXT("Continue", "Continue"), GET_FUNCTION_NAME_CHECKED(UPauseMenuWidget, Close), FVector2D(0.52f, 0.26f));
	PlaceButton(Root, LOCTEXT("LevelSelect", "Select.NV"), GET_FUNCTION_NAME_CHECKED(UPauseMenuWidget, OpenLevelSelect), FVector2D(0.55f, 0.44f));
	PlaceButton(Root, LOCTEXT("Retry", "Retry"), GET_FUNCTION_NAME_CHECKED(UPauseMenuWidget, RestartLevel), FVector2D(0.47f, 0.6f));
}

FReply UPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// The key that paused the game also resumes it
	if (!InKeyEvent.IsRepeat() && GetPauseKeys().Contains(InKeyEvent.GetKey()))
	{
		Close();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UPauseMenuWidget::OpenLevelSelect()
{
	OpenSubMenu(ULevelSelectWidget::StaticClass());
}

void UPauseMenuWidget::RestartLevel()
{
	// Loading a level also clears the pause
	UGameplayStatics::OpenLevel(this, FName(UGameplayStatics::GetCurrentLevelName(this)));
}

#undef LOCTEXT_NAMESPACE
