#include "Player/GrabComponent.h"

#include "Core/Debug.h"
#include "World/Throwable.h"
#include "GameFramework/Pawn.h"

UGrabComponent::UGrabComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UGrabComponent::IsHolding() const
{
	return IsValid(Held);
}

void UGrabComponent::Grab(AThrowable* Object)
{
	APawn* Owner = GetOwner<APawn>();
	if (!Owner || !Object || IsHolding())
	{
		return;
	}
	Held = Object;
	Held->Hold(Owner, HoldOffset);

	if (GameDebug::IsOn(CVarDebugInteraction))
	{
		GameDebug::Print("Grab", FString::Printf(TEXT("Coge %s"), *Held->GetActorNameOrLabel()), FColor::Cyan);
	}
}

void UGrabComponent::Throw()
{
	if (!IsHolding())
	{
		return;
	}

	// Hands are free before the throw, so whatever the object does next can't find itself still held
	AThrowable* Object = Held;
	Held = nullptr;
	Object->Throw(GetOwner()->GetActorForwardVector() * ThrowSpeed + FVector::UpVector * ThrowLift);

	if (GameDebug::IsOn(CVarDebugInteraction))
	{
		GameDebug::Print("Grab", FString::Printf(TEXT("Lanza %s"), *Object->GetActorNameOrLabel()), FColor::Cyan);
	}
}
