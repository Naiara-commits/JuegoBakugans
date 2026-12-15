#include "UI/GameHUDWidget.h"

#include "UI/HeartsWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"

namespace
{
	/** Space between the HUD and the screen edges */
	constexpr float ScreenMargin = 32.f;

	/** Pins a widget to a corner: (0, 0) top-left, (1, 0) top-right, (0, 1) bottom-left, (1, 1) bottom-right */
	void PlaceInCorner(UCanvasPanel* Root, UWidget* Widget, const FVector2D& Corner)
	{
		UCanvasPanelSlot* CornerSlot = Root->AddChildToCanvas(Widget);
		CornerSlot->SetAnchors(FAnchors(Corner.X, Corner.Y));
		CornerSlot->SetAlignment(Corner);
		// 1 - 2 * Corner is +1 on a 0 edge and -1 on a 1 edge, so the margin always points inwards
		CornerSlot->SetPosition((FVector2D(1.f, 1.f) - 2.f * Corner) * ScreenMargin);
		CornerSlot->SetAutoSize(true);
	}
}

void UGameHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// The HUD never takes clicks
	SetVisibility(ESlateVisibility::HitTestInvisible);

	Root = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Root;
}

UHeartsWidget* UGameHUDWidget::AddHearts(TSubclassOf<UHeartsWidget> HeartsClass)
{
	// No class set (e.g. a controller without WBP_Hearts): no hearts, and no CreateWidget error
	if (!HeartsClass)
	{
		return nullptr;
	}

	UHeartsWidget* Hearts = CreateWidget<UHeartsWidget>(this, HeartsClass);
	if (Hearts)
	{
		PlaceInCorner(Root, Hearts, FVector2D(0.f, 0.f));
	}
	return Hearts;
}
