#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/Layout/Anchors.h"
#include "MenuWidgetBase.generated.h"

class UButton;
class UCanvasPanel;
class UPanelWidget;
class UTextBlock;
class UTexture2D;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMenuClosed);

/**
 * Base for the menu screens, built in code without a widget Blueprint.
 * With Background art the buttons are invisible hit areas over the painted ones; without it they are plain default buttons.
 */
UCLASS(Abstract)
class PROYECTO3_BAKUGANS_API UMenuWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Fired when the screen closes itself */
	UPROPERTY(BlueprintAssignable, Category = "Menu")
	FOnMenuClosed OnClosed;

	/** Removes the screen and fires OnClosed */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void Close();

protected:
	/** Art of this screen, painted at 1920x1080. It is scaled to fit the screen without stretching */
	UPROPERTY(EditDefaultsOnly, Category = "Menu")
	TSoftObjectPtr<UTexture2D> Background;

	/** Size of the hit areas over the buttons painted in Background, in art pixels */
	UPROPERTY(EditDefaultsOnly, Category = "Menu")
	FVector2D ArtButtonSize = FVector2D(440.f, 120.f);

	bool HasArt() const { return !Background.IsNull(); }

	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Child classes add their widgets here. Root is the 1920x1080 art canvas when there is art, else the whole screen */
	virtual void BuildLayout(UCanvasPanel* Root) PURE_VIRTUAL(UMenuWidgetBase::BuildLayout, );

	/** Back button, Escape or gamepad B. Closes the screen by default */
	UFUNCTION()
	virtual void GoBack();

	/** Shows another screen on top and hides this one until it closes */
	void OpenSubMenu(TSubclassOf<UMenuWidgetBase> MenuClass);

	UTextBlock* MakeText(const FText& Text, int32 Size = 28);

	/** Adds a button to Parent that calls the UFUNCTION named Handler. The first button added gets the focus */
	UButton* AddButton(UPanelWidget* Parent, const FText& Label, FName Handler);

	/** Adds a button centred on Point, a fraction of Root. Over art it takes ArtButtonSize */
	UButton* PlaceButton(UCanvasPanel* Root, const FText& Label, FName Handler, const FVector2D& Point);

	/** Adds a widget to the canvas, sized to its content, at Anchors + Offset and pivoting on Alignment */
	void Place(UCanvasPanel* Root, UWidget* Widget, const FAnchors& Anchors, const FVector2D& Offset,
		const FVector2D& Alignment = FVector2D::ZeroVector);

	/** Adds a widget stretched over Anchors (the whole canvas by default) */
	void Fill(UCanvasPanel* Root, UWidget* Widget, const FAnchors& Anchors = FAnchors(0.f, 0.f, 1.f, 1.f));

private:
	UFUNCTION()
	void HandleSubMenuClosed();
};
