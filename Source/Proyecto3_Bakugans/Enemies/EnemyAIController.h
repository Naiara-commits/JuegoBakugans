#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

UCLASS()
class PROYECTO3_BAKUGANS_API AEnemyAIController : public AAIController
{
		GENERATED_BODY()
	
	protected:
		virtual void BeginPlay() override;
		virtual void OnPossess(APawn* AIPawn) override;
	
	private:
		FTimerHandle DecisionTimerHandle;
		
		UPROPERTY()
		class AEnemyCharacter* ControlledEnemy;
		
		void UpdateAIBehavior();
		void PatrolAroundSpawn();
		void ChasePlayer(APawn* PlayerPawn);
};