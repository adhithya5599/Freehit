
#include "CustomBehaviorTree.h"

UCustomBehaviorTree::UCustomBehaviorTree()
{
	RootNode = nullptr;
}

void UCustomBehaviorTree::InitializeBehaviorTree(APawn* InPawn, AActor* InTarget)
{
	Context.ControllerPawn = InPawn;
	Context.TargetActor = InTarget;
	Context.TargetLocation = FVector::ZeroVector;
	Context.PatrolLocation = FVector::ZeroVector;
	Context.CurrentState = EAIState::Idle;
	Context.PatrolIndex = 0;
}

EBehaviorTreeResult UCustomBehaviorTree::ExecuteBehaviorTree()
{
	if (!IsValid(this)) return EBehaviorTreeResult::Failure;

	if (!IsValid(RootNode)) return EBehaviorTreeResult::Failure;

	if (!IsValid(Context.ControllerPawn)) return EBehaviorTreeResult::Failure;

	return RootNode->ExecuteNode(Context);
}

void UCustomBehaviorTree::ResetBehaviorTree()
{
	if (IsValid(RootNode))
	{
		RootNode->ResetNode(Context);
	}
}