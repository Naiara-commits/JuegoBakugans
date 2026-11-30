// Fill out your copyright notice in the Description page of Project Settings.


#include "World/Lever.h"


// Sets default values
ALever::ALever()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	actionable = CreateDefaultSubobject<UActionableComponent>(TEXT("ActionableComponent_Lever"));
	
}

void ALever::Interact(AActor* Interactor, const FHitResult& Hit)
{
	actionable->Action(id);
}

void ALever::Interact_Implementation(AActor* Interactor, const FHitResult& Hit)
{
	Interact(Interactor, Hit);
}

// Called when the game starts or when spawned
void ALever::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALever::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

