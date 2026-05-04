#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.h"
#include "GuardBehaviorNode.generated.h"

class AAIShooterController;
class AAIShooterCharacter;

UENUM(BlueprintType)
enum class EGuardBehavior : uint8
{
	Attack UMETA(DisplayName = "Attack"),
	Chase UMETA(DisplayName = "Chase"),
	Patrol UMETA(DisplayName = "Patrol")
};

UCLASS(Blueprintable)
class FREEHIT_API UGuardBehaviorNode : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Guard Behavior")
	EGuardBehavior GuardBehavior = EGuardBehavior::Patrol;

	virtual EBehaviorTreeResult ExecuteNode(FBehaviorTreeContext& Context) override;
	virtual void ResetNode(FBehaviorTreeContext& Context) override;	

protected:

	EBehaviorTreeResult TryAttack(FBehaviorTreeContext& Context);
	EBehaviorTreeResult TryChase(FBehaviorTreeContext& Context);
	EBehaviorTreeResult TryPatrol(FBehaviorTreeContext& Context);

	UPROPERTY(Transient)
	AAIShooterCharacter* ControlledCharacter = nullptr;
	
	UPROPERTY(Transient)
	AAIShooterController* ShooterController = nullptr;
};