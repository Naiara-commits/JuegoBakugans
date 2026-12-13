// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "State.h"
#include "Running.generated.h"

/**
 * 
 */
UCLASS()
class PROYECTO3_BAKUGANS_API URunning : public UObject, public IState
{
	GENERATED_BODY()
public:

	virtual void OnStart_Implementation() override;
	virtual void OnTick_Implementation() override;
	virtual void OnEnd_Implementation() override;
private:
	bool ShouldTransition();
	
};
