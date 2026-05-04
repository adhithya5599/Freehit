
#include "AmbusherBehaviorNode.h"
#include "AIShooterCharacter.h"
#include "AIAmbusherController.h"
#include "NavigationSystem.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavigationPath.h"
#include "Chaos/ChaosTriggerPoint.h"

EBehaviorTreeResult UAmbusherBehaviorNode::ExecuteNode(FBehaviorTreeContext& Context)
{
	if (!IsValid(Context.ControllerPawn)) return EBehaviorTreeResult::Failure;

	ControlledCharacter = Cast<AAIShooterCharacter>(Context.ControllerPawn);
	if (!IsValid(ControlledCharacter)) return EBehaviorTreeResult::Failure;

	ShooterController = Cast<AAIAmbusherController>(ControlledCharacter->GetController());
	if (!IsValid(ShooterController)) return EBehaviorTreeResult::Failure;

	switch (AmbusherBehavior)
	{
		case EAmbusherBehavior::RunAway:
			return TryRunAway(Context);

		case EAmbusherBehavior::TriggerChaos:
			return TryTriggerChaos(Context);

		case EAmbusherBehavior::Relocate:
			return TryRelocate(Context);

		default:
			return EBehaviorTreeResult::Failure;
	}
}

void UAmbusherBehaviorNode::ResetNode(FBehaviorTreeContext& Context)
{
	Context.CurrentState = EAIState::Idle;
	Context.TargetActor = nullptr;
	Context.TargetLocation = FVector::ZeroVector;
	Context.PatrolLocation = FVector::ZeroVector;
}

EBehaviorTreeResult UAmbusherBehaviorNode::TryRunAway(FBehaviorTreeContext& Context)
{
	AActor* Target = ControlledCharacter->GetCurrentTarget();
	if (!IsValid(Target)) return EBehaviorTreeResult::Failure;

	if (!ControlledCharacter->IsTargetVisible()) return EBehaviorTreeResult::Failure;

	const FVector EnemyLocation = ControlledCharacter->GetActorLocation();
	const FVector PlayerLocation = Target->GetActorLocation();

	const float CurrentDistance = FVector::Dist(EnemyLocation, PlayerLocation);
	const float SafeDistance = 700.f;
	const float RunStepDistance = 500.f;

	if (CurrentDistance >= SafeDistance)
	{
		ShooterController->StopAIMovement();
		ShooterController->ClearCurrentMovementRequest();

		Context.CurrentState = EAIState::Retreating;
		Context.TargetActor = Target;
		Context.TargetLocation = Target->GetActorLocation();

		return EBehaviorTreeResult::Failure;
	}

	FVector AwayDirection = EnemyLocation - PlayerLocation;
	AwayDirection.Z = 0.f;

	if (AwayDirection.IsNearlyZero()) return EBehaviorTreeResult::Failure;
	AwayDirection.Normalize();

	const FVector DesiredLocation = EnemyLocation + (AwayDirection * RunStepDistance);

	UNavigationSystemV1* NavSystem =
		FNavigationSystem::GetCurrent<UNavigationSystemV1>(ControlledCharacter->GetWorld());
	if (!IsValid(NavSystem)) return EBehaviorTreeResult::Failure;

	FNavLocation ProjectedLocation;
	if (!NavSystem->ProjectPointToNavigation(DesiredLocation, ProjectedLocation, FVector(600.f, 600.f, 400.f)))
		return EBehaviorTreeResult::Failure;

	const bool bNeedNewFleeMove = !ShooterController->IsMovingToTarget() ||
		!ShooterController->HasReachedTargetLocation(ProjectedLocation.Location, 200.f);
	if (bNeedNewFleeMove)
	{
		ShooterController->StopAIMovement();
		ShooterController->ClearCurrentMovementRequest();

		if (!ShooterController->MoveToWorldLocation(ProjectedLocation.Location, 125.f))
			return EBehaviorTreeResult::Failure;
	}

	return EBehaviorTreeResult::Running;
}

EBehaviorTreeResult UAmbusherBehaviorNode::TryTriggerChaos(FBehaviorTreeContext& Context)
{
	if (!ShooterController->IsAmbusherActive()) return EBehaviorTreeResult::Failure;

	AChaosTriggerPoint* ChaosPoint = ControlledCharacter->GetAssignedChaosTriggerPoint();
	if (!IsValid(ChaosPoint)) return EBehaviorTreeResult::Failure;
	
	const FVector RawChaosLocation = ChaosPoint->GetActorLocation();
	
	UNavigationSystemV1* NavSystem =
		FNavigationSystem::GetCurrent<UNavigationSystemV1>(ControlledCharacter->GetWorld());
	if (!IsValid(NavSystem)) return EBehaviorTreeResult::Failure;

	FNavLocation ProjectedLocation;
	if (!NavSystem->ProjectPointToNavigation(RawChaosLocation, ProjectedLocation, FVector(100.f, 100.f, 150.f)))
		return EBehaviorTreeResult::Failure;
	
	const FVector ChaosLocation = ProjectedLocation.Location;

	AActor* Target = ControlledCharacter->GetCurrentTarget();
	if (IsValid(Target) && ControlledCharacter->IsTargetVisible())
	{
		const float DistanceToTarget =
			FVector::Dist(ControlledCharacter->GetActorLocation(), Target->GetActorLocation());

		if (DistanceToTarget < 700.f) return EBehaviorTreeResult::Failure;
	}

	if (!ShooterController->HasReachedTargetLocation(ChaosLocation, 175.f))
	{
		if (!ShooterController->IsMovingToTarget())
		{
			const bool bMoveStarted = ShooterController->MoveToWorldLocation(ChaosLocation, 100.f);

			if(!bMoveStarted)
				return EBehaviorTreeResult::Failure;
		}

		return EBehaviorTreeResult::Running;
	}

	ShooterController->StopAIMovement();
	ShooterController->ClearCurrentMovementRequest();

	const bool bChaosTriggered = ChaosPoint->TriggerChaos(ControlledCharacter);
	if (!bChaosTriggered) return EBehaviorTreeResult::Failure;

	bHasRelocateTarget = false;
	CachedRelocateTarget = FVector::ZeroVector;

	bShouldExplodeAfterChaos = FMath::RandBool();
	bHasPostChaosDecision = true;

	return EBehaviorTreeResult::Success;
}

EBehaviorTreeResult UAmbusherBehaviorNode::TryRelocate(FBehaviorTreeContext& Context)
{
	if (!ShooterController->IsAmbusherActive()) return EBehaviorTreeResult::Failure;
	if (!bHasPostChaosDecision) return EBehaviorTreeResult::Failure;

	if (bShouldExplodeAfterChaos)
	{
		ShooterController->StopAIMovement();
		ShooterController->ClearCurrentMovementRequest();

		ControlledCharacter->Explode();

		bShouldExplodeAfterChaos = false;
		bHasPostChaosDecision = false;
		bHasRelocateTarget = false;
		CachedRelocateTarget = FVector::ZeroVector;

		return EBehaviorTreeResult::Success;
	}

	UNavigationSystemV1* NavSystem =
		FNavigationSystem::GetCurrent<UNavigationSystemV1>(ControlledCharacter->GetWorld());
	if (!IsValid(NavSystem)) return EBehaviorTreeResult::Failure;

	if (!bHasRelocateTarget)
	{
		FNavLocation RelocateTarget;
		if(!NavSystem->GetRandomReachablePointInRadius(ControlledCharacter->GetActorLocation(), 1200.f, RelocateTarget))
			return EBehaviorTreeResult::Failure;

		CachedRelocateTarget = RelocateTarget.Location;
		bHasRelocateTarget = true;
	}

	if(!ShooterController->HasReachedTargetLocation(CachedRelocateTarget, 100.f))
	{
		if (!ShooterController->IsMovingToTarget())
		{
			const bool bMoveStarted = ShooterController->MoveToWorldLocation(CachedRelocateTarget, 100.f);
			if(!bMoveStarted)
				return EBehaviorTreeResult::Failure;
		}
		
		return EBehaviorTreeResult::Running;
	}

	ShooterController->StopAIMovement();
	ShooterController->ClearCurrentMovementRequest();

	//ToDoExplode character

	bHasRelocateTarget = false;
	CachedRelocateTarget = FVector::ZeroVector;

	return EBehaviorTreeResult::Success;
}
