#pragma once

#include "CoreMinimal.h"
#include "AIShooterController.h"
#include "AIAmbusherController.generated.h"

UCLASS()
class FREEHIT_API AAIAmbusherController : public AAIShooterController
{
	GENERATED_BODY()

public:

	bool IsAmbusherActive() const { return bIsAmbusherActive; }
	virtual void SetAmbusherActive(bool bActive) override { bIsAmbusherActive = bActive; }

protected:

	bool bIsAmbusherActive = false;

	virtual void BuildBehaviorTree() override { BuildAmbusherBehaviorTree(); };

	void BuildAmbusherBehaviorTree();

	virtual void StopOnPerceptionForgotten() override {};
	virtual void GuardStopOnMovementCompleted(const FPathFollowingResult& Result) override {};
};