#include "World/BreakableBlock.h"

#include "Core/Debug.h"
#include "World/Bomb.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ABreakableBlock::ABreakableBlock()
{
	PrimaryActorTick.bCanEverTick = false;
	BrokenBy = UBombDamage::StaticClass();

	// Dynamic, because explosions only look for dynamic objects
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	// Blocks don't protect each other from the explosion
	Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	SetRootComponent(Mesh);

	// Engine cube by default; Blueprints can swap it
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Mesh->SetStaticMesh(Cube.Object);
	}
}

float ABreakableBlock::TakeDamage(float Damage, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float Taken = Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	const UClass* DamageType = DamageEvent.DamageTypeClass;
	if (bBroken || Taken <= 0.f || !DamageType || !DamageType->IsChildOf(BrokenBy))
	{
		return Taken;
	}

	bBroken = true;
	if (BrokenMaterial)
	{
		Mesh->SetMaterial(0, BrokenMaterial);
	}
	OnBroken.Broadcast(DamageCauser);

	// Debug: box around the block that just broke
	if (GameDebug::IsOn(CVarDebugCombat))
	{
		const FBox Box = Mesh->Bounds.GetBox();
		DrawDebugBox(GetWorld(), Box.GetCenter(), Box.GetExtent(), FColor::Orange, false, GameDebug::DrawTime, 0, 3.f);
		GameDebug::Print(GetFName(), FString::Printf(TEXT("%s: destruido"), *GetActorNameOrLabel()), FColor::Orange);
	}
	return Taken;
}
