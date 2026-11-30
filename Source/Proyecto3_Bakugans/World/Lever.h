// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"
#include "Actionable/ActionableComponent.h"
#include "Lever.generated.h"

UCLASS()
class PROYECTO3_BAKUGANS_API ALever : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALever();
	/** IInteractable: pushes the box straight away from the side the interactor is on */
	void Interact(AActor* Interactor, const FHitResult& Hit);
	virtual void Interact_Implementation(AActor* Interactor, const FHitResult& Hit) override;
	UPROPERTY(EditAnywhere)
	int id;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
private:
	 TObjectPtr<UActionableComponent> actionable;
	
	
};
