#include "World/Bomb.h"

#include "Core/Debug.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void ABomb::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetNotifyRigidBodyCollision(true);
	Mesh->OnComponentHit.AddDynamic(this, &ABomb::HandleHit);
}

void ABomb::Interact_Implementation(AActor* Interactor, const FHitResult& Hit)
{
	if (!bLit)
	{
		Super::Interact_Implementation(Interactor, Hit);
	}
}

void ABomb::Throw(const FVector& Velocity)
{
	Super::Throw(Velocity);
	bLit = true;
	GetWorldTimerManager().SetTimer(Fuse, this, &ABomb::Explode, FuseTime, false);

	if (GameDebug::IsOn(CVarDebugCombat))
	{
		GameDebug::Print(GetFName(), FString::Printf(TEXT("%s: encendida, explota %s%.1f s"), *GetActorNameOrLabel(), bExplodeOnHit ? TEXT("al chocar o en ") : TEXT("en "), FuseTime), FColor::Orange);
	}
}

void ABomb::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bLit && bExplodeOnHit && OtherActor != GetInstigator())
	{
		Explode();
	}
}

void ABomb::Explode()
{
	// Several hits can arrive in the same frame
	if (IsActorBeingDestroyed())
	{
		return;
	}

	// Full damage in the whole radius: any hit costs one heart anyway
	TArray<AActor*> Ignored = { this };
	if (GetInstigator())
	{
		Ignored.Add(GetInstigator());
	}
	UGameplayStatics::ApplyRadialDamage(this, 1.f, GetActorLocation(), Radius, UBombDamage::StaticClass(), Ignored, this, GetInstigatorController(), true);

	if (GameDebug::IsOn(CVarDebugCombat))
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), Radius, 16, FColor::Orange, false, GameDebug::DrawTime);
	}
	Destroy();
}
