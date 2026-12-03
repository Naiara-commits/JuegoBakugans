#include "World/PushableBox.h"

#include "Core/Debug.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

APushableBox::APushableBox()
{
	PrimaryActorTick.bCanEverTick = false;

	// Physics body: a 100 cm box that overlaps the Interact channel, so the sweep sees it without stopping at it
	Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));
	Body->SetBoxExtent(FVector(50.f));
	Body->SetCollisionProfileName(TEXT("PhysicsActor"));
	Body->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	Body->SetMobility(EComponentMobility::Movable);
	Body->SetSimulatePhysics(true);
	SetRootComponent(Body);

	// No rotation at all: it slides like a puzzle block and keeps its four sides aligned
	Body->BodyInstance.bLockXRotation = true;
	Body->BodyInstance.bLockYRotation = true;
	Body->BodyInstance.bLockZRotation = true;
	Body->BodyInstance.DOFMode = EDOFMode::SixDOF;

	// Visible mesh: engine cube by default (Blueprints can swap it), no collision of its own
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Body);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Mesh->SetStaticMesh(Cube.Object);
	}
}

void APushableBox::BeginPlay()
{
	Super::BeginPlay();
	Body->SetMassOverrideInKg(NAME_None, MassKg, true);

	// Older Blueprints had "Mesh" as the physics root and may still carry those settings: the mesh is visual only
	Mesh->SetSimulatePhysics(false);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APushableBox::Interact_Implementation(AActor* Interactor, const FHitResult& Hit)
{
	// Nothing to push if physics is off (for example, a box frozen in the level)
	if (!Interactor || !Body->IsSimulatingPhysics())
	{
		return;
	}

	// Straight along one of the box's own sides
	const FVector Direction = GetActorTransform().TransformVectorNoScale(GetPushAxis(Interactor));

	// Plain impulse (not a velocity change), so the mass is what makes heavy boxes slower
	Body->AddImpulse(Direction * PushStrength);

	// Debug: cyan arrow with the push direction and the speed it leaves at
	if (GameDebug::IsOn(CVarDebugInteraction))
	{
		const FVector Location = GetActorLocation();
		DrawDebugDirectionalArrow(GetWorld(), Location, Location + Direction * 150.f, 30.f, FColor::Cyan, false, GameDebug::DrawTime, 0, 3.f);
		GameDebug::Print(GetFName(), FString::Printf(TEXT("%s: %.0f kg, sale a %.0f cm/s"), *GetActorNameOrLabel(), MassKg, PushStrength / MassKg), FColor::Cyan);
	}
}

FVector APushableBox::GetPushAxis(const AActor* Interactor) const
{
	// Where the interactor is, seen from the box; the box moves the opposite way along the dominant axis
	const FVector FromInteractor = GetActorTransform().InverseTransformVectorNoScale(GetActorLocation() - Interactor->GetActorLocation());
	if (FMath::Abs(FromInteractor.X) >= FMath::Abs(FromInteractor.Y))
	{
		return FVector(FromInteractor.X >= 0.f ? 1.f : -1.f, 0.f, 0.f);
	}
	return FVector(0.f, FromInteractor.Y >= 0.f ? 1.f : -1.f, 0.f);
}
