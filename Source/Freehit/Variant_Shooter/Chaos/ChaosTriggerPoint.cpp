#include "ChaosTriggerPoint.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PrimitiveComponent.h"

AChaosTriggerPoint::AChaosTriggerPoint()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(Root);
	TriggerBox->SetBoxExtent(FVector(50.f, 50.f, 50.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
	VisualMesh->SetupAttachment(Root);
	VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	VisualMesh->SetGenerateOverlapEvents(false);

	PhysicsTarget = VisualMesh;
}

void AChaosTriggerPoint::BeginPlay()
{
	Super::BeginPlay();

	if (!PhysicsTarget && VisualMesh)
	{
		PhysicsTarget = VisualMesh;
	}
}

bool AChaosTriggerPoint::TriggerChaos(AActor* InstigatorActor)
{
	if (bTriggerOnlyOnce && bHasBeenTriggered) return false;

	if (PhysicsTarget)
	{
		if (bEnableSimulatePhysicsBeforeImpulse && !PhysicsTarget->IsSimulatingPhysics())
		{
			PhysicsTarget->SetSimulatePhysics(true);
		}

		const FVector WorldImpulseDirection = GetActorTransform().
			TransformVectorNoScale(ImpulseDirection).GetSafeNormal();
		PhysicsTarget->AddImpulse(WorldImpulseDirection * ChaosImpulseStrength, NAME_None, true);
	}

	bHasBeenTriggered = true;

	OnChaosTriggeredNative(InstigatorActor);
	BP_OnChaosTriggered(InstigatorActor);

	UE_LOG(LogTemp, Warning, TEXT("ChaosTriggerPoint triggered by %s"),
		InstigatorActor ? *InstigatorActor->GetName() : TEXT("None"));

	return true;
}

void AChaosTriggerPoint::OnChaosTriggeredNative_Implementation(AActor* InstigatorActor)
{
}
