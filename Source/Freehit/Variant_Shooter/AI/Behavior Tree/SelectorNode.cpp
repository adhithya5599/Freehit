#include "SelectorNode.h"

EBehaviorTreeResult USelectorNode::ExecuteNode(FBehaviorTreeContext& Context)
{
	for (UBehaviorTreeNode* CurrentChild : Children)
	{
		if (!IsValid(CurrentChild)) continue;

		const EBehaviorTreeResult Result = CurrentChild->ExecuteNode(Context);
		if (Result == EBehaviorTreeResult::Success || Result == EBehaviorTreeResult::Running) 
			return Result;
	}

	return EBehaviorTreeResult::Failure;
}

void USelectorNode::ResetNode(FBehaviorTreeContext& Context)
{
	for (UBehaviorTreeNode* CurrentChild : Children)
	{
		if (IsValid(CurrentChild))
		{
			CurrentChild->ResetNode(Context);
		}
	}
}