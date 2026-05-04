
#include "GuardBehaviorNode.h"
#include "AIShooterCharacter.h"
#include "AIShooterController.h"

EBehaviorTreeResult UGuardBehaviorNode::ExecuteNode(FBehaviorTreeContext& Context)
{
	if (!IsValid(Context.ControllerPawn)) return EBehaviorTreeResult::Failure;

	ControlledCharacter = Cast<AAIShooterCharacter>(Context.ControllerPawn);
	if (!IsValid(ControlledCharacter)) return EBehaviorTreeResult::Failure;

	ShooterController = Cast<AAIShooterController>(ControlledCharacter->GetController());
	if (!IsValid(ShooterController)) return EBehaviorTreeResult::Failure;

	// Check the current state and try the appropriate action
	switch (GuardBehavior)
	{
		case EGuardBehavior::Attack:
			return TryAttack(Context);
		
		case EGuardBehavior::Chase:
			return TryChase(Context);
		
		case EGuardBehavior::Patrol:
			return TryPatrol(Context);
		
		default:
			return EBehaviorTreeResult::Failure;
	}
}

void UGuardBehaviorNode::ResetNode(FBehaviorTreeContext& Context)
{
	Context.CurrentState = EAIState::Idle;
	Context.TargetActor = nullptr;
	Context.TargetLocation = FVector::ZeroVector;
}

EBehaviorTreeResult UGuardBehaviorNode::TryAttack(FBehaviorTreeContext& Context)
{
	AActor* Target = ControlledCharacter->GetCurrentTarget();
	if (!IsValid(Target)) return EBehaviorTreeResult::Failure;

	if (!ControlledCharacter->CanAttackTarget())
	{
		ControlledCharacter->StopAttacking();
		return EBehaviorTreeResult::Failure;
	}
	
	ShooterController->StopAIMovement();
	ShooterController->ClearCurrentMovementRequest();

	Context.CurrentState = EAIState::Attacking;
	Context.TargetActor = Target;
	Context.TargetLocation = Target->GetActorLocation();
	
	ControlledCharacter->FaceTarget();
	ControlledCharacter->AttackTarget();
	
	return EBehaviorTreeResult::Success;
}

EBehaviorTreeResult UGuardBehaviorNode::TryChase(FBehaviorTreeContext& Context)
{
	AActor* Target = ControlledCharacter->GetCurrentTarget();
	if (!IsValid(Target)) return EBehaviorTreeResult::Failure;

	if (ControlledCharacter->CanAttackTarget()) return EBehaviorTreeResult::Failure;

	Context.CurrentState = EAIState::Chasing;
	Context.TargetActor = Target;

	ControlledCharacter->SetChaseSpeed();
	ControlledCharacter->FaceTarget();

	if (ControlledCharacter->IsTargetVisible())
	{
		Context.TargetLocation = Target->GetActorLocation();
		if (!ShooterController->IsMovingToTarget())
		{
			if (!ShooterController->MoveToWorldLocation(Context.TargetLocation, 150.f)) return EBehaviorTreeResult::Failure;
		}

		return EBehaviorTreeResult::Running;
	}

	Context.TargetLocation = ControlledCharacter->GetLastKnownTargetLocation();
	if (!ShooterController->IsMovingToTarget())
	{
		UE_LOG(LogTemp, Warning, TEXT("CHASE LOST TARGET -> moving to last known location"));
		if (!ShooterController->MoveToWorldLocation(Context.TargetLocation, 150.f))
		{
			ControlledCharacter->ClearTarget();
			return EBehaviorTreeResult::Failure;
		}
	}

	return EBehaviorTreeResult::Running;
}

EBehaviorTreeResult UGuardBehaviorNode::TryPatrol(FBehaviorTreeContext& Context)
{
	if (!ControlledCharacter->HasPatrolPoints())
	{
		Context.CurrentState = EAIState::Idle;
		return EBehaviorTreeResult::Failure;
	}

	const FVector PatrolLocation = ControlledCharacter->GetCurrentPatrolPointLocation();

	Context.CurrentState = EAIState::Patrolling;
	Context.PatrolLocation = PatrolLocation;
	Context.TargetActor = nullptr;
	Context.TargetLocation = FVector::ZeroVector;
	Context.PatrolIndex = ControlledCharacter->GetCurrentPatrolIndex();

	ControlledCharacter->SetPatrolSpeed();
	if (ControlledCharacter->IsWaitingAtPatrolPoint()) return EBehaviorTreeResult::Running;

	if (!ShooterController->IsMovingToTarget())
	{
		if(!ShooterController->MoveToWorldLocation(PatrolLocation, 150.f))
		{
			return EBehaviorTreeResult::Failure;
		}
	}

	return EBehaviorTreeResult::Running;
}
