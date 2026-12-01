#include "World/Throwable.h"

#include "Player/GrabComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AThrowable::AThrowable()
{
	PrimaryActorTick.bCanEverTick = false;

	// Overlaps the Interact channel, so the player's sweep sees it without stopping at it
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	Mesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	Mesh->SetSimulatePhysics(true);
	SetRootComponent(Mesh);

	// Engine sphere by default (60 cm); Blueprints can swap it
	Mesh->SetRelativeScale3D(FVector(0.6f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Sphere.Succeeded())
	{
		Mesh->SetStaticMesh(Sphere.Object);
	}
}

void AThrowable::Interact_Implementation(AActor* Interactor, const FHitResult& Hit)
{
	if (UGrabComponent* Hands = Interactor ? Interactor->FindComponentByClass<UGrabComponent>() : nullptr)
	{
		Hands->Grab(this);
	}
}

void AThrowable::Hold(APawn* Holder, const FVector& Offset)
{
	SetInstigator(Holder);
	Mesh->SetSimulatePhysics(false);
	SetActorEnableCollision(false);

	// Keeps its own size whatever the scale of the holder
	const FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, false);
	AttachToActor(Holder, Rules);
	SetActorRelativeLocation(Offset);
}

void AThrowable::Throw(const FVector& Velocity)
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorEnableCollision(true);
	Mesh->SetSimulatePhysics(true);
	Mesh->SetPhysicsLinearVelocity(Velocity);
}
