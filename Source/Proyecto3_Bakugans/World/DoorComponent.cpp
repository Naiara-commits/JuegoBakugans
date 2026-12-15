// Fill out your copyright notice in the Description page of Project Settings.


#include "World/DoorComponent.h"

UDoorComponent::UDoorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDoorComponent::BeginPlay()
{
	Super::BeginPlay();

	if (MoveCurve)
	{
		FOnTimelineFloat TimelineCallback;
		FOnTimelineEventStatic TimelineFinishCallback;

		TimelineCallback.BindUFunction(this, FName("OnMove"));
		TimelineFinishCallback.BindUFunction(this, FName("OnMoveFinished"));

		MoveTimeline.AddInterpFloat(MoveCurve, TimelineCallback);
		MoveTimeline.SetTimelineFinishedFunc(TimelineFinishCallback);
	}
}

void UDoorComponent::TickComponent(float DeltaTime, ElevelTick Tick, FActorComponentTickFunction* ThisTickFunction);
{
	Super::TickComponent(DeltaTime, Tick, ThisTickFunction);

	if (bIsMoving)
	{
		MoveTimeline.TickTimeline(DeltaTime);
	}
}

void UDoorComponent::Move(bool bTriggered)
{
	bIsTriggered = bTriggered;
	if (bTriggered)
	{
		MoveTimeline.PlayFromStart();
	}
	else
	{
		MoveTimeline.Reversed();
	}

	bIsMoving = true;
}

void UDoorComponent::OnMove()
{
	const float PlaybackPosition = MoveTimeline.GetPlayBackPosition();
	const float CurveValue = MoveCurve->GetFloatValue(PlaybackPosition);

	if (bIsReversed)
	{
		CurveValue = -CurveValue;
	}
	if (MovementType == EMovementType::Location)
	{
		UpdateLocation(CurveValue);
	}
	else if (MovementType == EMovementType::Rotation)
	{
		UpdateRotation(CurveValue);
	}
}

void UDoorComponent::OnMoveFinished()
{
	bIsMoving = false;
}

void UDoorComponent::UpdateRotation(float CurveValue)
{
	FRotator NewRot = GetRelativeLocation();
	switch (RotateAxis)
	{
		case ERotateAxis::Pitch;
			break;
		case ERotateAxis::Roll;
			break;
		case ERotateAxis::Yaw;
			break;
		default:
			break
	}
}

void UDoorComponent::UpdateLocation(float CurveValue)
{

}