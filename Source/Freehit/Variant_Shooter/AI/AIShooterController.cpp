// Fill out your copyright notice in the Description page of Project Settings.


#include "AIShooterController.h"
#include "AIShooterCharacter.h"
#include "CustomBehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionTypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "SelectorNode.h"
#include "SequenceNode.h"
#include "Tasks/GuardBehaviorNode.h"
#include "ShooterCharacter.h"
#include "GenericTeamAgentInterface.h"

AAIShooterController::AAIShooterController()
{
	PrimaryActorTick.bCanEverTick = true;

	ControlledCharacter = nullptr;
	BehaviorTree = nullptr;

	bIsMovingToTarget = false;
	bIsLastMovementRequestSuccessful = false;
	CurrentTargetGoalLocation = FVector::ZeroVector;

	// Initialize Perception Component and Sight Config
	PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->PeripheralVisionAngleDegrees = VisionAngleDegrees;
	SightConfig->SetMaxAge(SightMaxAge);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = false;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

	PerceptionComp->ConfigureSense(*SightConfig);
	PerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
	PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &AAIShooterController::HandleTargetPerceptionUpdated);
}

void AAIShooterController::BeginPlay()
{
	Super::BeginPlay();
}

void AAIShooterController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledCharacter = Cast<AAIShooterCharacter>(InPawn);
	BindToControlledAI();

	BuildBehaviorTree();

	if (BehaviorTree)
	{
		BehaviorTree->InitializeBehaviorTree(InPawn, nullptr);
	}
}

void AAIShooterController::OnUnPossess()
{
	UnbindFromControlledAI();
	ControlledCharacter = nullptr;

	Super::OnUnPossess();
}

void AAIShooterController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RunCustomBehaviorTree();
}

void AAIShooterController::BindToControlledAI()
{
	if (ControlledCharacter)
	{
		ControlledCharacter->OnDeathDelegate.AddDynamic(this, &AAIShooterController::HandleControlledAIDeath);
	}
}

void AAIShooterController::UnbindFromControlledAI()
{
	if (ControlledCharacter)
	{
		ControlledCharacter->OnDeathDelegate.RemoveDynamic(this, &AAIShooterController::HandleControlledAIDeath);
	}
}

void AAIShooterController::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!ControlledCharacter || ControlledCharacter->IsDead() || !Actor) return;

	AShooterCharacter* PlayerCharacter = Cast<AShooterCharacter>(Actor);
	if (!PlayerCharacter) return;

	//Log the team IDs for debugging
	UE_LOG(LogTemp, Warning, TEXT("Perception Update: Actor %s, TeamID: %d"), *Actor->GetName(), PlayerCharacter->GetGenericTeamId().GetId());
	UE_LOG(LogTemp, Warning, TEXT("Perception Update: Actor %s, TeamID: %d"), *this->GetName(), this->GetGenericTeamId().GetId());

	if (GetTeamAttitudeTowards(*Actor) != ETeamAttitude::Hostile)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		ControlledCharacter->SetCurrentTarget(PlayerCharacter);
		ControlledCharacter->SetCanSeeTarget(true);
		SetAmbusherActive(true);
	}
	else
	{
		if (ControlledCharacter->GetCurrentTarget() == PlayerCharacter)
		{
			ControlledCharacter->SetCanSeeTarget(false);
			StopOnPerceptionForgotten();
		}
	}
}

void AAIShooterController::HandleControlledAIDeath(AAIShooterCharacter* AIShooterCharacter)
{
	if (!AIShooterCharacter || AIShooterCharacter != ControlledCharacter) return;

	StopAIMovement();

	ControlledCharacter->ClearTarget();
}

void AAIShooterController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	
	bIsMovingToTarget = false;
	bIsLastMovementRequestSuccessful = (Result.Code == EPathFollowingResult::Success);

	if (!ControlledCharacter || ControlledCharacter->IsDead()) return;

	GuardStopOnMovementCompleted(Result);
}

void AAIShooterController::RunCustomBehaviorTree()
{
	if (!BehaviorTree || !ControlledCharacter || ControlledCharacter->IsDead()) return;

	BehaviorTree->ExecuteBehaviorTree();
}

bool AAIShooterController::MoveToWorldLocation(const FVector& TargetLocation, float AcceptanceRadius)
{
	if (!ControlledCharacter || ControlledCharacter->IsDead()) return false;

	CurrentTargetGoalLocation = TargetLocation;
	bIsMovingToTarget = true;
	bIsLastMovementRequestSuccessful = false;

	EPathFollowingRequestResult::Type MoveResult = MoveToLocation(TargetLocation, AcceptanceRadius, true, true, false,
		true, nullptr, true);

	if (MoveResult == EPathFollowingRequestResult::Failed)
	{
		bIsMovingToTarget = false;
		return false;
	}
	return true;
}

bool AAIShooterController::MoveToTargetActor(AActor* TargetActor, float AcceptanceRadius)
{
	if (!ControlledCharacter || ControlledCharacter->IsDead() || !TargetActor) return false;

	CurrentTargetGoalLocation = TargetActor->GetActorLocation();
	bIsMovingToTarget = true;
	bIsLastMovementRequestSuccessful = false;

	EPathFollowingRequestResult::Type MoveResult = MoveToActor(TargetActor, AcceptanceRadius, true, true, false,
		nullptr, true);
	if (MoveResult == EPathFollowingRequestResult::Failed)
	{
		bIsMovingToTarget = false;
		return false;
	}
	return true;
}

void AAIShooterController::StopAIMovement()
{
	StopMovement();
	bIsMovingToTarget = false;
}

void AAIShooterController::ClearCurrentMovementRequest()
{
	bIsMovingToTarget = false;
	bIsLastMovementRequestSuccessful = false;
}

bool AAIShooterController::HasReachedTargetLocation(const FVector& TargetLocation, float AcceptanceRadius) const
{
	if (!ControlledCharacter) return false;

	float DistanceToTarget = FVector::Dist2D(ControlledCharacter->GetActorLocation(), TargetLocation);
	return DistanceToTarget <= AcceptanceRadius;
}

FGenericTeamId AAIShooterController::GetGenericTeamId() const
{
	const AShooterCharacter* ShooterChar = Cast<AShooterCharacter>(GetPawn());
	if (ShooterChar) return ShooterChar->GetGenericTeamId();

	return FGenericTeamId::NoTeam;
}

void AAIShooterController::BuildGuardBehaviorTree()
{
	BehaviorTree = NewObject<UCustomBehaviorTree>(this);
	if (!IsValid(BehaviorTree)) return;

	// Root Selector
	USelectorNode* RootSelector = NewObject<USelectorNode>(BehaviorTree);
	if (!IsValid(RootSelector)) return;

	UGuardBehaviorNode* AttackNode = NewObject<UGuardBehaviorNode>(RootSelector);
	if (!IsValid(AttackNode)) return;
	AttackNode->GuardBehavior = EGuardBehavior::Attack;
	AttackNode->NodeName = TEXT("TryAttack");

	UGuardBehaviorNode* ChaseNode = NewObject<UGuardBehaviorNode>(RootSelector);
	if (!IsValid(ChaseNode)) return;
	ChaseNode->GuardBehavior = EGuardBehavior::Chase;
	ChaseNode->NodeName = TEXT("TryChase");

	UGuardBehaviorNode* PatrolNode = NewObject<UGuardBehaviorNode>(RootSelector);
	if (!IsValid(PatrolNode)) return;
	PatrolNode->GuardBehavior = EGuardBehavior::Patrol;
	PatrolNode->NodeName = TEXT("TryPatrol");

	RootSelector->Children.Add(AttackNode);
	RootSelector->Children.Add(ChaseNode);
	RootSelector->Children.Add(PatrolNode);

	BehaviorTree->RootNode = RootSelector;
}

void AAIShooterController::StopOnPerceptionForgotten()
{
	StopAIMovement();
	ClearCurrentMovementRequest();
}

void AAIShooterController::GuardStopOnMovementCompleted(const FPathFollowingResult& Result)
{
	if (ControlledCharacter->GetCurrentTarget() && !ControlledCharacter->IsTargetVisible())
	{
		ControlledCharacter->ClearTarget();
		return;
	}

	if (!ControlledCharacter->GetCurrentTarget())
	{
		if (Result.Code == EPathFollowingResult::Success && ControlledCharacter->HasPatrolPoints())
		{
			ControlledCharacter->StartPatrolWaitTimer();
		}
	}
}
