#include "UI/GameHUDWidget.h"

#include "UI/HeartsWidget.h"
#include "World/CollectiblesSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

#define LOCTEXT_NAMESPACE "GameHUD"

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

	UVerticalBox* Counters = WidgetTree->ConstructWidget<UVerticalBox>();
	PlaceInCorner(Root, Counters, FVector2D(1.f, 0.f));
	CoinsText = AddCounter(Counters);
	PagesText = AddCounter(Counters);

	if (UCollectiblesSubsystem* Collectibles = GetWorld()->GetSubsystem<UCollectiblesSubsystem>())
	{
		Collectibles->OnChanged.AddDynamic(this, &UGameHUDWidget::Refresh);
	}
	Refresh();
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

UTextBlock* UGameHUDWidget::AddCounter(UVerticalBox* Counters)
{
	UTextBlock* Counter = WidgetTree->ConstructWidget<UTextBlock>();
	FSlateFontInfo Font = Counter->GetFont();
	Font.Size = 28;
	Counter->SetFont(Font);
	Counters->AddChildToVerticalBox(Counter)->SetHorizontalAlignment(HAlign_Right);
	return Counter;
}

void UGameHUDWidget::Refresh()
{
	const UCollectiblesSubsystem* Collectibles = GetWorld()->GetSubsystem<UCollectiblesSubsystem>();
	if (!Collectibles)
	{
		return;
	}
	CoinsText->SetText(FText::Format(LOCTEXT("Coins", "Monedas: {0}"), Collectibles->GetCoins()));
	PagesText->SetText(FText::Format(LOCTEXT("Pages", "Páginas: {0}"), Collectibles->GetPages()));
}

#undef LOCTEXT_NAMESPACE
