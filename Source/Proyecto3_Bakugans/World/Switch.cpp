#include "World/Switch.h"

#include "Core/Debug.h"
#include "Interaction/Activatable.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ASwitch::ASwitch()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	// Overlaps the Interact channel, so the player's sweep sees it without stopping at it
	Base = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base"));
	Base->SetupAttachment(RootComponent);
	Base->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Base->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);

	Handle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Handle"));
	Handle->SetupAttachment(RootComponent);
	Handle->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Engine cubes by default; Blueprints can swap them
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Base->SetStaticMesh(Cube.Object);
		Handle->SetStaticMesh(Cube.Object);
	}
}

void ASwitch::BeginPlay()
{
	Super::BeginPlay();
	RestPose = Handle->GetRelativeTransform();
}

void ASwitch::Interact_Implementation(AActor* Interactor, const FHitResult& Hit)
{
	// A pressed button has to come back on its own before it can be pressed again
	if (bOn && ResetTime > 0.f)
	{
		return;
	}
	SetOn(!bOn);
}

void ASwitch::SetOn(bool bNewOn)
{
	if (bOn == bNewOn)
	{
		return;
	}
	bOn = bNewOn;

	// Handle: moved and turned when on, back to rest when off
	const FVector Offset = bOn ? OnOffset : FVector::ZeroVector;
	const FRotator Turn = bOn ? OnRotation : FRotator::ZeroRotator;
	Handle->SetRelativeLocationAndRotation(RestPose.GetLocation() + Offset, RestPose.Rotator() + Turn);

	const bool bDebug = GameDebug::IsOn(CVarDebugInteraction);
	const FColor Color = bOn ? FColor::Green : FColor::Red;
	for (AActor* Target : Targets)
	{
		if (!Target || !Target->Implements<UActivatable>())
		{
			continue;
		}
		IActivatable::Execute_SetActive(Target, this, bOn);

		// Debug: line to everything it turns on (green) or off (red)
		if (bDebug)
		{
			DrawDebugLine(GetWorld(), GetActorLocation(), Target->GetActorLocation(), Color, false, GameDebug::DrawTime, 0, 3.f);
		}
	}

	if (bDebug)
	{
		GameDebug::Print(GetFName(), FString::Printf(TEXT("%s: %s"), *GetActorNameOrLabel(), bOn ? TEXT("encendido") : TEXT("apagado")), Color);
	}

	// Button: comes back by itself
	if (bOn && ResetTime > 0.f)
	{
		const FTimerDelegate TurnOff = FTimerDelegate::CreateUObject(this, &ASwitch::SetOn, false);
		GetWorldTimerManager().SetTimer(ResetTimer, TurnOff, ResetTime, false);
	}
}
