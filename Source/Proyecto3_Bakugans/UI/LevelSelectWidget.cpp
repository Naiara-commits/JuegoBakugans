#include "UI/LevelSelectWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	/** Where each level sits on the path painted in the art, as a fraction of it */
	const FVector2D LevelSpots[] = { FVector2D(0.16f, 0.54f), FVector2D(0.48f, 0.35f), FVector2D(0.80f, 0.69f) };
}

ULevelSelectWidget::ULevelSelectWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Background = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(TEXT("/Game/UI/Art/T_UI_LevelSelect.T_UI_LevelSelect")));
	ArtButtonSize = FVector2D(220.f, 260.f);

	// The GDD has three levels; only the first one exists for now
	Levels.SetNum(UE_ARRAY_COUNT(LevelSpots));
	Levels[0] = TSoftObjectPtr<UWorld>(FSoftObjectPath(TEXT("/Game/Maps/Nivel1/Level1.Level1")));
}

void ULevelSelectWidget::BuildLayout(UCanvasPanel* Root)
{
	const FName Handlers[] = {
		GET_FUNCTION_NAME_CHECKED(ULevelSelectWidget, PlayLevel1),
		GET_FUNCTION_NAME_CHECKED(ULevelSelectWidget, PlayLevel2),
		GET_FUNCTION_NAME_CHECKED(ULevelSelectWidget, PlayLevel3) };
	static_assert(UE_ARRAY_COUNT(Handlers) == UE_ARRAY_COUNT(LevelSpots), "One handler per level spot");

	for (int32 Index = 0; Index < UE_ARRAY_COUNT(LevelSpots); ++Index)
	{
		UButton* Button = PlaceButton(Root, FText::AsNumber(Index + 1), Handlers[Index], LevelSpots[Index]);
		Button->SetIsEnabled(Levels.IsValidIndex(Index) && !Levels[Index].IsNull());
	}
}

void ULevelSelectWidget::PlayLevel(int32 Index)
{
	if (Levels.IsValidIndex(Index) && !Levels[Index].IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, Levels[Index]);
	}
}

void ULevelSelectWidget::PlayLevel1() { PlayLevel(0); }
void ULevelSelectWidget::PlayLevel2() { PlayLevel(1); }
void ULevelSelectWidget::PlayLevel3() { PlayLevel(2); }
