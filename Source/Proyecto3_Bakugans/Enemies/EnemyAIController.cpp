#include "EnemyAIController.h"
#include "EnemyCharacter.h"
#include "NavigationSystem.h"
#include "Navigation/pathFollowingComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledEnemy = Cast<AEnemyCharacter>(InPawn);

	// Evaluar cada 0.5s es mas limpio y barato que hacerlo cada frame en Tick
	GetWorldTimerManager().SetTimer(DecisionTimerHandle, this, &AEnemyAIController::UpdateAIBehavior, 0.5f, true);
}

void AEnemyAIController::UpdateAIBehavior()
{
	if (!ControlledEnemy) return;

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		PatrolAroundSpawn();
		return;
	}

	const float DistanceToPlayer = FVector::Dist(ControlledEnemy->GetActorLocation(), PlayerPawn->GetActorLocation());

	if (DistanceToPlayer <= ControlledEnemy->DetectionRadius)
	{
		ChasePlayer(PlayerPawn);
	}
	else
	{
		PatrolAroundSpawn();
	}
}

void AEnemyAIController::ChasePlayer(APawn* PlayerPawn)
{
	if (!ControlledEnemy) return;

	ControlledEnemy->SetMovementSpeed(ControlledEnemy->ChaseSpeed);

	// AcceptanceRadius evita que el enemigo intente incrustarse dentro del jugador
	MoveToActor(PlayerPawn, 100.f, true, true, true, nullptr, true);
}

void AEnemyAIController::PatrolAroundSpawn()
{
	if (!ControlledEnemy) return;

	ControlledEnemy->SetMovementSpeed(ControlledEnemy->PatrolSpeed);

	// Evita pisar una patrulla en curso si aún está llegando al destino
	if (GetMoveStatus() == EPathFollowingStatus::Moving)
	{
		return;
	}

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys) return;

	FNavLocation RandomPoint;
	const bool bFoundPoint = NavSys->GetRandomPointInNavigableRadius(ControlledEnemy->SpawnLocation, ControlledEnemy->PatrolRadius, RandomPoint);

	if (bFoundPoint)
	{
		MoveToLocation(RandomPoint.Location, 50.f);
	}
}