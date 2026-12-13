#include "World/Door.h"

#include "Core/Debug.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ADoor::ADoor()
{
	// Tick only while it moves (turned on in SetActive, off when it arrives)
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	// Blocks characters and boxes but not the level, so it never gets stuck on its own frame
	Panel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Panel"));
	Panel->SetupAttachment(RootComponent);
	Panel->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Panel->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Ignore);
	Panel->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Ignore);

	// Engine cube by default (200 x 250 cm); Blueprints can swap it
	Panel->SetRelativeScale3D(FVector(0.2f, 2.f, 2.5f));
	Panel->SetRelativeLocation(FVector(0.f, 0.f, 125.f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Panel->SetStaticMesh(Cube.Object);
	}
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();
	ClosedLocation = Panel->GetRelativeLocation();
}

void ADoor::SetActive_Implementation(AActor* Source, bool bActive)
{
	if (bActive)
	{
		ActiveSources.Add(Source);
	}
	else
	{
		ActiveSources.Remove(Source);
	}

	bOpen = ActiveSources.Num() >= SourcesNeeded;
	SetActorTickEnabled(true);

	// Debug: box around the panel, green if it opens and red if it closes
	if (GameDebug::IsOn(CVarDebugInteraction))
	{
		const FBox Box = Panel->Bounds.GetBox();
		DrawDebugBox(GetWorld(), Box.GetCenter(), Box.GetExtent(), bOpen ? FColor::Green : FColor::Red, false, GameDebug::DrawTime, 0, 3.f);
		GameDebug::Print(GetFName(), FString::Printf(TEXT("%s: %d/%d, %s"), *GetActorNameOrLabel(), ActiveSources.Num(), SourcesNeeded, bOpen ? TEXT("abierta") : TEXT("cerrada")), FColor::Cyan);
	}
}

void ADoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float Goal = bOpen ? 1.f : 0.f;
	const float Next = FMath::FInterpConstantTo(Openness, Goal, DeltaSeconds, 1.f / OpenTime);

	// Sweep, so something in the way stops it; it tries again every frame until the way is clear
	FHitResult Hit;
	Panel->SetRelativeLocation(ClosedLocation + OpenOffset * Next, true, &Hit);
	if (Hit.bBlockingHit)
	{
		return;
	}

	Openness = Next;
	if (Openness == Goal)
	{
		SetActorTickEnabled(false);
	}
}
