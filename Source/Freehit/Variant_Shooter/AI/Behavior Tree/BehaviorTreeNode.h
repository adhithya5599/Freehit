#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.generated.h"

UENUM(BlueprintType)
enum class EBehaviorTreeResult : uint8
{
	Success UMETA(DisplayName = "Success"),
	Failure UMETA(DisplayName = "Failure"),
	Running UMETA(DisplayName = "Running")
};

UENUM(BlueprintType)
enum class EAIState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Patrolling UMETA(DisplayName = "Patrolling"),
	Chasing UMETA(DisplayName = "Chasing"),
	Attacking UMETA(DisplayName = "Attacking"),
	Retreating UMETA(DisplayName = "Retreating"),
	Repositiong UMETA(DisplayName = "Repositioning"),
	Hiding UMETA(DisplayName = "Hiding")
};

USTRUCT(BlueprintType)
struct FBehaviorTreeContext
{
	GENERATED_BODY()

	UPROPERTY()
	APawn* ControllerPawn = nullptr;

	UPROPERTY()
	AActor* TargetActor = nullptr;

	UPROPERTY()
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY()
	FVector PatrolLocation = FVector::ZeroVector;

	UPROPERTY()
	EAIState CurrentState = EAIState::Idle;

	UPROPERTY()
	int32 PatrolIndex = 0;
};

//Class for behavior tree nodes
UCLASS(Abstract, Blueprintable, DefaultToInstanced)
class FREEHIT_API UBehaviorTreeNode : public UObject
{
	GENERATED_BODY()

public:

	virtual EBehaviorTreeResult ExecuteNode(FBehaviorTreeContext& Context) PURE_VIRTUAL(UCustomBehaviorTree::ExecuteNode, 
		return EBehaviorTreeResult::Failure;);

	virtual void ResetNode(FBehaviorTreeContext& Context) {}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Behavior Tree")
	FName NodeName;
};