#include "UI/MenuWidgetBase.h"

#include "Proyecto3_Bakugans.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/ScaleBox.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UMenuWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// Hit-testable and focusable, so a click on empty space keeps keyboard and gamepad focus
	SetVisibility(ESlateVisibility::Visible);
	SetIsFocusable(true);

	if (WidgetTree->RootWidget)
	{
		return;
	}

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>();
	WidgetTree->RootWidget = Root;

	// Dims whatever is behind, so the menu can be read on top of the game
	UImage* Dim = WidgetTree->ConstructWidget<UImage>();
	Dim->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.6f));
	Fill(Root, Dim);

	UTexture2D* Art = Background.LoadSynchronous();
	if (!Art)
	{
		// A missing texture falls back to plain buttons instead of a blank screen
		if (HasArt())
		{
			UE_LOG(LogProyecto3_Bakugans, Warning, TEXT("%s: art %s not found, using plain buttons"), *GetName(), *Background.ToString());
			Background.Reset();
		}
		BuildLayout(Root);
		return;
	}

	// Art and hit areas share one 1920x1080 canvas scaled as a whole (ScaleToFit), so the painted
	// buttons stay under the hit areas at any aspect ratio
	UScaleBox* Fit = WidgetTree->ConstructWidget<UScaleBox>();
	Fit->SetStretch(EStretch::ScaleToFit);
	Fill(Root, Fit);

	USizeBox* ArtSize = WidgetTree->ConstructWidget<USizeBox>();
	ArtSize->SetWidthOverride(1920.f);
	ArtSize->SetHeightOverride(1080.f);
	Fit->AddChild(ArtSize);

	UCanvasPanel* ArtCanvas = WidgetTree->ConstructWidget<UCanvasPanel>();
	ArtSize->AddChild(ArtCanvas);

	UImage* ArtImage = WidgetTree->ConstructWidget<UImage>();
	ArtImage->SetBrushFromTexture(Art);
	Fill(ArtCanvas, ArtImage);

	BuildLayout(ArtCanvas);
}

void UMenuWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	SetUserFocus(GetOwningPlayer());
}

FReply UMenuWidgetBase::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// Ignore key repeat, or holding the key that opened a menu would close it again
	const FKey Key = InKeyEvent.GetKey();
	if (!InKeyEvent.IsRepeat() && (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right))
	{
		GoBack();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UMenuWidgetBase::GoBack()
{
	Close();
}

void UMenuWidgetBase::Close()
{
	RemoveFromParent();
	OnClosed.Broadcast();
}

void UMenuWidgetBase::OpenSubMenu(TSubclassOf<UMenuWidgetBase> MenuClass)
{
	if (UMenuWidgetBase* SubMenu = CreateWidget<UMenuWidgetBase>(GetOwningPlayer(), MenuClass))
	{
		SubMenu->OnClosed.AddDynamic(this, &UMenuWidgetBase::HandleSubMenuClosed);
		SetVisibility(ESlateVisibility::Collapsed);
		SubMenu->AddToPlayerScreen(200);
	}
}

void UMenuWidgetBase::HandleSubMenuClosed()
{
	SetVisibility(ESlateVisibility::Visible);
	SetUserFocus(GetOwningPlayer());
}

UTextBlock* UMenuWidgetBase::MakeText(const FText& Text, int32 Size)
{
	UTextBlock* Block = WidgetTree->ConstructWidget<UTextBlock>();
	Block->SetText(Text);
	FSlateFontInfo Font = Block->GetFont();
	Font.Size = Size;
	Block->SetFont(Font);
	return Block;
}

UButton* UMenuWidgetBase::AddButton(UPanelWidget* Parent, const FText& Label, FName Handler)
{
	UButton* Button = WidgetTree->ConstructWidget<UButton>();
	UTextBlock* LabelText = MakeText(Label);
	// Dark text: the default button is light grey
	LabelText->SetColorAndOpacity(FLinearColor::Black);
	Button->AddChild(LabelText);

	// Over art the button is already painted: only a glow on hover and a shade when disabled
	if (HasArt())
	{
		LabelText->SetVisibility(ESlateVisibility::Hidden);
		FButtonStyle Style = Button->GetStyle();
		Style.Normal.TintColor = FSlateColor(FLinearColor::Transparent);
		Style.Hovered.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.25f));
		Style.Pressed.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.4f));
		Style.Disabled.TintColor = FSlateColor(FLinearColor(0.f, 0.f, 0.f, 0.45f));
		Button->SetStyle(Style);
	}

	FScriptDelegate OnClick;
	OnClick.BindUFunction(this, Handler);
	Button->OnClicked.Add(OnClick);

	// Space between buttons in a row
	if (UHorizontalBoxSlot* RowSlot = Cast<UHorizontalBoxSlot>(Parent->AddChild(Button)))
	{
		RowSlot->SetPadding(FMargin(16.f, 0.f, 0.f, 0.f));
	}

	if (!GetDesiredFocusWidget())
	{
		SetDesiredFocusWidget(Button);
	}
	return Button;
}

UButton* UMenuWidgetBase::PlaceButton(UCanvasPanel* Root, const FText& Label, FName Handler, const FVector2D& Point)
{
	USizeBox* Holder = WidgetTree->ConstructWidget<USizeBox>();
	if (HasArt())
	{
		Holder->SetWidthOverride(ArtButtonSize.X);
		Holder->SetHeightOverride(ArtButtonSize.Y);
	}
	Place(Root, Holder, FAnchors(Point.X, Point.Y), FVector2D::ZeroVector, FVector2D(0.5f, 0.5f));
	return AddButton(Holder, Label, Handler);
}

void UMenuWidgetBase::Place(UCanvasPanel* Root, UWidget* Widget, const FAnchors& Anchors, const FVector2D& Offset,
	const FVector2D& Alignment)
{
	UCanvasPanelSlot* CanvasSlot = Root->AddChildToCanvas(Widget);
	CanvasSlot->SetAnchors(Anchors);
	CanvasSlot->SetPosition(Offset);
	CanvasSlot->SetAlignment(Alignment);
	CanvasSlot->SetAutoSize(true);
}

void UMenuWidgetBase::Fill(UCanvasPanel* Root, UWidget* Widget, const FAnchors& Anchors)
{
	UCanvasPanelSlot* CanvasSlot = Root->AddChildToCanvas(Widget);
	CanvasSlot->SetAnchors(Anchors);
	CanvasSlot->SetOffsets(FMargin(0.f));
}
