
#include "SequenceNode.h"

EBehaviorTreeResult USequenceNode::ExecuteNode(FBehaviorTreeContext& Context)
{
	for (UBehaviorTreeNode* CurrentChild : Children)
	{
		if (!IsValid(CurrentChild)) return EBehaviorTreeResult::Failure;

		const EBehaviorTreeResult Result = CurrentChild->ExecuteNode(Context);
		
		if (Result == EBehaviorTreeResult::Failure) return EBehaviorTreeResult::Failure;
		
		if (Result == EBehaviorTreeResult::Running) return EBehaviorTreeResult::Running;
	}

	return EBehaviorTreeResult::Success;
}

void USequenceNode::ResetNode(FBehaviorTreeContext& Context)
{
	for (UBehaviorTreeNode* CurrentChild : Children)
	{
		if (IsValid(CurrentChild))
		{
			CurrentChild->ResetNode(Context);
		}
	}
}