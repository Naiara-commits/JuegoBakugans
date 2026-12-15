// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TimelineComponent.h"
#include "DoorComponent.generated.h"

UENUM(BlueprintType)
enum class ERotateAxis : uint8
{
	Yaw, Pitch, Roll
};

UENUM(BlueprintType)
enum class ELocateAxis : uint8
{
	X, Y, Z
};

UENUM(BlueprintType)
enum class EMovementType : uint8
{
	Location, Rotation
};
/**
 * 
 */

UCLASS()
class PROYECTO3_BAKUGANS_API UDoorComponent : public UStaticMeshComponent
{
	GENERATED_BODY()
	
public:

	UDoorComponent();

	virtual void TickComponent(float DeltaTime, ElevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void Move(bool bTriggered);

	UFUNCTION()
	void OnMove();

	UFUNCTION()
	void OnMoveFinished();

	bool IsMoving() const { return bIsMoving; }
	bool IsTriggered() const { return bIsTriggered; }
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	UCurveFloat* MoveCurve;

	UPROPERTY(EditDefaultsOnly, BlueprintRealOnly, Category = "Movement")
	EMovementType MovementType;

	UPROPERTY(EditDefaultsOnly, BlueprintRealOnly, Category = "Movement", meta = (EditCondition = "MovementType == EMovementType::Rotation"))
	ERotateAxis RotateAxis;

	UPROPERTY(EditDefaultsOnly, BlueprintRealOnly, Category = "Movement", meta = (EditCondition = "MovementType == EMovementType::Location"))
	ELocateAxis LocateAxis;

	UPROPERTY(EditDefaultsOnly, BlueprintRealOnly, Category = "Movement")
	bool bIsReversed;

private:
	void UpdateRotation(float CurveValue);
	void UpdateLocation(float CurveValue);

	bool bIsMoving;
	FTimeline MoveTimeline;

	bool bIsTriggered;
	float previousTimelineValue
};
