#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.h"
#include "CustomBehaviorTree.generated.h"

UCLASS(Blueprintable)
class FREEHIT_API UCustomBehaviorTree : public UObject
{
	GENERATED_BODY()

public:

	UCustomBehaviorTree();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category = "Behavior Tree")
	UBehaviorTreeNode* RootNode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Behavior Tree")
	FBehaviorTreeContext Context;

	UFUNCTION(BlueprintCallable, Category = "Behavior Tree")
	void InitializeBehaviorTree(APawn* InPawn, AActor* InTarget = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Behavior Tree")
	EBehaviorTreeResult ExecuteBehaviorTree();

	UFUNCTION(BlueprintCallable, Category = "Behavior Tree")
	void ResetBehaviorTree();
};