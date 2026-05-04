// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AIShooterController.generated.h"

/**
 * 
 */

class AAIShooterCharacter;
class UCustomBehaviorTree;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
struct FAIStimulus;
struct FPathFollowingResult;

UCLASS()
class FREEHIT_API AAIShooterController : public AAIController
{
	GENERATED_BODY()

public:

	AAIShooterController();

	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void Tick(float DeltaTime) override;

public:

	//AI Behavior Methods
	UFUNCTION(BlueprintCallable, Category = "AI|Behavior")
	AAIShooterCharacter* GetControlledAIShooterCharacter() const { return ControlledCharacter; }

	UFUNCTION(BlueprintCallable, Category = "AI|Behavior")
	void RunCustomBehaviorTree();

	//AI Movement Methods
	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	bool MoveToWorldLocation(const FVector& TargetLocation, float AcceptanceRadius = 100.f);

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	bool MoveToTargetActor(AActor* TargetActor, float AcceptanceRadius = 100.f);

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	void StopAIMovement();

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	void ClearCurrentMovementRequest();

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	bool IsMovingToTarget() const { return bIsMovingToTarget; }

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	bool IsLastMovementRequestSuccessful() const { return bIsLastMovementRequestSuccessful; }

	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	bool HasReachedTargetLocation(const FVector& TargetLocation, float AcceptanceRadius = 100.f) const;

	virtual void SetAmbusherActive(bool bActive) {};
	
	virtual FGenericTeamId GetGenericTeamId() const override;


protected:

	//AI Perception
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Perception")
	UAIPerceptionComponent* PerceptionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Perception")
	UAISenseConfig_Sight* SightConfig;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	float SightRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	float LoseSightRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	float SightMaxAge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Perception")
	float VisionAngleDegrees;

	//AI Movement
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Movement")
	FVector CurrentTargetGoalLocation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Movement")
	bool bIsMovingToTarget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Movement")
	bool bIsLastMovementRequestSuccessful;

	//AI Behavior
	UPROPERTY(Transient)
	UCustomBehaviorTree* BehaviorTree;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Behavior")
	AAIShooterCharacter* ControlledCharacter;

protected:

	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UFUNCTION()
	void HandleControlledAIDeath(AAIShooterCharacter* AIShooterCharacter);

	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	void BindToControlledAI();
	void UnbindFromControlledAI();

	virtual void BuildBehaviorTree() { BuildGuardBehaviorTree(); };

	void BuildGuardBehaviorTree();

	virtual void StopOnPerceptionForgotten();
	virtual void GuardStopOnMovementCompleted(const FPathFollowingResult& Result);
};
