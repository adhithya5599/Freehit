#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.h"
#include "SelectorNode.generated.h"

UCLASS()
class FREEHIT_API USelectorNode : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Instanced, Category = "Behavior Tree")
	TArray<UBehaviorTreeNode*> Children;

	virtual EBehaviorTreeResult ExecuteNode(FBehaviorTreeContext& Context) override;
	virtual void ResetNode(FBehaviorTreeContext& Context) override;
};