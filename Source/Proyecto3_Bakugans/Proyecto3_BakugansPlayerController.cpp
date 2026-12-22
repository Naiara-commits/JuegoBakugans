// Copyright Epic Games, Inc. All Rights Reserved.


#include "Proyecto3_BakugansPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Proyecto3_Bakugans.h"
#include "Widgets/Input/SVirtualJoystick.h"
#include "Combat/HealthComponent.h"
#include "UI/GameHUDWidget.h"
#include "UI/HeartsWidget.h"
#include "UI/PauseMenuWidget.h"
#include "World/CollectiblesSubsystem.h"
#include "EngineUtils.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"

AProyecto3_BakugansPlayerController::AProyecto3_BakugansPlayerController()
{
	HUDWidgetClass = UGameHUDWidget::StaticClass();
	PauseMenuClass = UPauseMenuWidget::StaticClass();
}

void AProyecto3_BakugansPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Coming from the main menu the viewport is still in UI mode
	if (IsLocalPlayerController())
	{
		SetInputMode(FInputModeGameOnly());
		SetShowMouseCursor(false);
	}

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogProyecto3_Bakugans, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AProyecto3_BakugansPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}

		// Pause keys: plain key bindings like the debug ones
		for (const FKey& Key : UPauseMenuWidget::GetPauseKeys())
		{
			InputComponent->BindKey(Key, IE_Pressed, this, &AProyecto3_BakugansPlayerController::OpenPauseMenu);
		}

#if !UE_BUILD_SHIPPING
		// Debug keys: plain key bindings, no input assets needed, gone in Shipping builds
		InputComponent->BindKey(EKeys::K, IE_Pressed, this, &AProyecto3_BakugansPlayerController::DebugDamagePlayer);
		InputComponent->BindKey(EKeys::J, IE_Pressed, this, &AProyecto3_BakugansPlayerController::DebugDamageOthers);
		InputComponent->BindKey(EKeys::H, IE_Pressed, this, &AProyecto3_BakugansPlayerController::DebugHealAll);
		InputComponent->BindKey(EKeys::One, IE_Pressed, this, &AProyecto3_BakugansPlayerController::DebugAddCoin);
		InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &AProyecto3_BakugansPlayerController::DebugAddPage);
#endif
	}
}

void AProyecto3_BakugansPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!IsLocalPlayerController())
	{
		return;
	}

	// One HUD for the whole session, its hearts pointed at whichever pawn we control
	if (!HUDWidget)
	{
		HUDWidget = CreateWidget<UGameHUDWidget>(this, HUDWidgetClass);
		if (!HUDWidget)
		{
			return;
		}
		HUDWidget->AddToPlayerScreen();
		HeartsWidget = HUDWidget->AddHearts(HeartsWidgetClass);
	}
	if (HeartsWidget)
	{
		HeartsWidget->BindToHealth(InPawn ? InPawn->FindComponentByClass<UHealthComponent>() : nullptr);
	}
}

void AProyecto3_BakugansPlayerController::OpenPauseMenu()
{
	if (IsPaused())
	{
		return;
	}

	if (UPauseMenuWidget* PauseMenu = CreateWidget<UPauseMenuWidget>(this, PauseMenuClass))
	{
		PauseMenu->OnClosed.AddDynamic(this, &AProyecto3_BakugansPlayerController::ResumeGame);
		PauseMenu->AddToPlayerScreen(100);
		SetPause(true);
		SetInputMode(FInputModeUIOnly());
		SetShowMouseCursor(true);
	}
}

void AProyecto3_BakugansPlayerController::ResumeGame()
{
	SetPause(false);
	SetInputMode(FInputModeGameOnly());
	SetShowMouseCursor(false);
}

bool AProyecto3_BakugansPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AProyecto3_BakugansPlayerController::DebugDamagePlayer()
{
	// Same path as a real hit: ApplyDamage -> the health component loses a heart
	if (GetPawn())
	{
		UGameplayStatics::ApplyDamage(GetPawn(), 1.f, this, this, UDamageType::StaticClass());
	}
}

void AProyecto3_BakugansPlayerController::DebugDamageOthers()
{
	// Every actor with health except our own pawn (test dummies now, real enemies later)
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (*It != GetPawn() && It->FindComponentByClass<UHealthComponent>())
		{
			UGameplayStatics::ApplyDamage(*It, 1.f, this, GetPawn(), UDamageType::StaticClass());
		}
	}
}

void AProyecto3_BakugansPlayerController::DebugHealAll()
{
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (UHealthComponent* Health = It->FindComponentByClass<UHealthComponent>())
		{
			Health->ResetHealth();
		}
	}
}

void AProyecto3_BakugansPlayerController::DebugAddCoin()
{
	if (UCollectiblesSubsystem* Collectibles = GetWorld()->GetSubsystem<UCollectiblesSubsystem>())
	{
		Collectibles->AddCoins();
	}
}

void AProyecto3_BakugansPlayerController::DebugAddPage()
{
	if (UCollectiblesSubsystem* Collectibles = GetWorld()->GetSubsystem<UCollectiblesSubsystem>())
	{
		Collectibles->AddPage();
	}
}
