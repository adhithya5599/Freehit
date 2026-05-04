#pragma once

#include "CoreMinimal.h"
#include "BehaviorTreeNode.h"
#include "AmbusherBehaviorNode.generated.h"

class AAIShooterCharacter;
class AAIAmbusherController;

UENUM(BlueprintType)
enum class EAmbusherBehavior : uint8
{
	RunAway UMETA(DisplayName = "Run Away"),
	TriggerChaos UMETA(DisplayName = "Trigger Chaos"),
	Relocate UMETA(DisplayName = "Relocate")
};

UCLASS()
class FREEHIT_API UAmbusherBehaviorNode : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mode")
	EAmbusherBehavior AmbusherBehavior = EAmbusherBehavior::Relocate;

	virtual EBehaviorTreeResult ExecuteNode(FBehaviorTreeContext& Context) override;
	virtual void ResetNode(FBehaviorTreeContext& Context) override;

protected:

	EBehaviorTreeResult TryRunAway(FBehaviorTreeContext& Context);
	EBehaviorTreeResult TryTriggerChaos(FBehaviorTreeContext& Context);
	EBehaviorTreeResult TryRelocate(FBehaviorTreeContext& Context);

	UPROPERTY(Transient)
	AAIShooterCharacter* ControlledCharacter = nullptr;

	UPROPERTY(Transient)
	AAIAmbusherController* ShooterController = nullptr;

private:

	bool bHasRelocateTarget = false;
	bool bShouldExplodeAfterChaos = false;
	bool bHasPostChaosDecision = false;
	FVector CachedRelocateTarget = FVector::ZeroVector;
};