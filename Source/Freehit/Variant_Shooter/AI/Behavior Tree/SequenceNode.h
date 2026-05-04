#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.h"
#include "SequenceNode.generated.h"

UCLASS()
class FREEHIT_API USequenceNode : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category = "Behavior Tree")
	TArray<UBehaviorTreeNode*> Children;

	virtual EBehaviorTreeResult ExecuteNode(FBehaviorTreeContext& Context) override;
	virtual void ResetNode(FBehaviorTreeContext& Context) override;
};