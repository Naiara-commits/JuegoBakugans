#pragma once

#include "CoreMinimal.h"
#include "UI/MenuWidgetBase.h"
#include "LevelSelectWidget.generated.h"

/**
 * Level selector (design: Selector_Niveles). One button per level, placed along the path of the
 * design. Opened from Start in the main menu and from the pause menu.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API ULevelSelectWidget : public UMenuWidgetBase
{
	GENERATED_BODY()

public:
	ULevelSelectWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BuildLayout(UCanvasPanel* Root) override;

	/** One map per button, in order. A level not set yet shows its button disabled */
	UPROPERTY(EditDefaultsOnly, EditFixedSize, Category = "Menu")
	TArray<TSoftObjectPtr<UWorld>> Levels;

private:
	void PlayLevel(int32 Index);

	UFUNCTION()
	void PlayLevel1();

	UFUNCTION()
	void PlayLevel2();

	UFUNCTION()
	void PlayLevel3();
};
