// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemigoDos.generated.h"

UCLASS()
class PROYECTO3_BAKUGANS_API AEnemigoDos : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemigoDos();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Patrol")
	FVector dirPatrulla = FVector(1.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Patrol")
	float distPatrulla = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Patrol")
	float velPatrulla = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Attack")
	float longRaycast = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Attack")
	float duracionBajada = 0.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Attack")
	float duracionVuelta = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemigoDos|Attack")
	bool bDibujarRaycast = true;

private:	
	
	bool bEstaBajando = false;
	bool bEstaSubiendo = false;

	FVector puntoSpawn = FVector::ZeroVector;
	FVector direccionPatrolNormalized = FVector::ForwardVector;
	float signoPatrol = 1.0f;

	FVector posComienzoBajada = FVector::ZeroVector;
	FVector posFinalBajada = FVector::ZeroVector;
	float tiempoLerp = 0.0f;

	void ManejoPatrol(float DeltaTime);
	bool ComprobarSiJugador(FVector& OutDetectedLocation) const;
	void ManejoLerpBajada(float DeltaTime);
	void ManejoLerpSubida(float DeltaTime);
	

	// Called to bind functionality to input
	/*virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;*/	
};
