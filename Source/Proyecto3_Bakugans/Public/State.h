// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "State.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UState : public UInterface
{
	GENERATED_BODY()


};

/**
 * 
 */
class PROYECTO3_BAKUGANS_API IState
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "State")
	void OnStart();
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "State")
	void OnTick();
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "State")
	void OnEnd();
};
