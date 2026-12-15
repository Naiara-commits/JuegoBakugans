// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/EnemigoDos.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"

// Sets default values
AEnemigoDos::AEnemigoDos()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::Disabled;
}

// Called when the game starts or when spawned
void AEnemigoDos::BeginPlay()
{
	Super::BeginPlay();
	
	puntoSpawn = GetActorLocation();
	direccionPatrolNormalized = dirPatrulla.IsNearlyZero() ? FVector::ForwardVector : dirPatrulla.GetSafeNormal();
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->SetMovementMode(MOVE_Flying);
		MoveComp->MaxFlySpeed = velPatrulla;
	}
}

// Called every frame
void AEnemigoDos::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bEstaBajando)
	{
		ManejoLerpBajada(DeltaTime);
	}
	else if (bEstaSubiendo)
	{
		ManejoLerpSubida(DeltaTime);
	}
	else
	{
		ManejoPatrol(DeltaTime);

		FVector posJugadorDetectada;
		if (ComprobarSiJugador(posJugadorDetectada))
		{
			posComienzoBajada = GetActorLocation();
			posFinalBajada = posJugadorDetectada;
			tiempoLerp = 0.0f;
			bEstaBajando = true;
		}
	}
}

void AEnemigoDos::ManejoPatrol(float DeltaTime)
{
	const FVector sigPosicion = GetActorLocation() + (direccionPatrolNormalized * signoPatrol * velPatrulla * DeltaTime);
	SetActorLocation(sigPosicion, true);

	const float desvioDeCentro = FVector::DotProduct(GetActorLocation() - puntoSpawn, direccionPatrolNormalized);
	if (desvioDeCentro >= distPatrulla)
	{
		signoPatrol = -1.0f;
	}
	else if (desvioDeCentro <= -distPatrulla)
	{
		signoPatrol = 1.0f;
	}
}

bool AEnemigoDos::ComprobarSiJugador(FVector& OutDetectedLocation) const
{
	const FVector start = GetActorLocation();
	const FVector end = start - FVector(0.0f, 0.0f, longRaycast);

	FHitResult resultadoChoque;
	FCollisionQueryParams queryParams;
	queryParams.AddIgnoredActor(this);

	const bool bHit = GetWorld()->LineTraceSingleByChannel(resultadoChoque, start, end, ECC_Pawn, queryParams);
	if (bDibujarRaycast)
	{
		const FColor colorRayo = bHit ? FColor::Red : FColor::Green;
		DrawDebugLine(GetWorld(), start, end, colorRayo, false, 0.0f, 0, 2.0f);
	}

	if (bHit && resultadoChoque.GetActor())
	{
		ACharacter* pjDetectado = Cast<ACharacter>(resultadoChoque.GetActor());
		if (pjDetectado && pjDetectado->IsPlayerControlled())
		{
			const float HalfHeight = pjDetectado->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			OutDetectedLocation = pjDetectado->GetActorLocation() - FVector(0.0f, 0.0f, HalfHeight);
			return true;
		}
	}

	return false;
}

void AEnemigoDos::ManejoLerpBajada(float DeltaTime)
{
	tiempoLerp += DeltaTime;
	const float Alfa = FMath::Clamp(tiempoLerp / FMath::Max(duracionBajada, 0.01f), 0.0f, 1.0f);

	const FVector nuevaPos = FMath::Lerp(posComienzoBajada, posFinalBajada, Alfa);

	FHitResult SweepHit;
	SetActorLocation(nuevaPos, true, &SweepHit);

	if (Alfa >= 1.0f || SweepHit.bBlockingHit)
	{
		posFinalBajada = GetActorLocation();
		tiempoLerp = 0.0f;
		bEstaBajando = false;
		bEstaSubiendo = true;
	}
}

void AEnemigoDos::ManejoLerpSubida(float DeltaTime)
{
	tiempoLerp += DeltaTime;
	const float Alfa = FMath::Clamp(tiempoLerp / FMath::Max(duracionVuelta, 0.01f), 0.0f, 1.0f);

	const FVector nuevaPos = FMath::Lerp(posFinalBajada, posComienzoBajada, Alfa);
	SetActorLocation(nuevaPos, true);

	if (Alfa >= 1.0f)
	{
		bEstaSubiendo = false;
	}
}
//// Called to bind functionality to input
//void AEnemigoDos::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
//{
//	Super::SetupPlayerInputComponent(PlayerInputComponent);
//
//}

