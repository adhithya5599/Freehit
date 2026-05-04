// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ShooterCharacter.h"
#include "TimerManager.h"
#include "AIShooterCharacter.generated.h"
/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAIHandleDeath, AAIShooterCharacter*, DeadCharacter);

class UCustomBehaviorTree;
class AChaosTriggerPoint;
class AShooterWeapon;

UCLASS()
class FREEHIT_API AAIShooterCharacter : public AShooterCharacter
{
	GENERATED_BODY()

public:

	AAIShooterCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:

	//AI Targeting functions
	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	void SetCurrentTarget(AActor* NewTarget);

	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	void ClearTarget();

	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	AActor* GetCurrentTarget() const { return CurrentTarget; }

	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	FVector GetLastKnownTargetLocation() const { return LastKnownTargetLocation; };

	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	void SetCanSeeTarget(bool bCanSee);

	UFUNCTION(BlueprintCallable, Category = "AI|Targeting")
	bool IsTargetVisible() const { return bIsTargetVisible; }

	//AI Combat functions
	UFUNCTION(BlueprintCallable, Category = "AI|Combat")
	void AttackTarget();

	UFUNCTION(BlueprintCallable, Category = "AI|Combat")
	bool IsTargetInRange() const;

	UFUNCTION(BlueprintCallable, Category = "AI|Combat")
	bool CanAttackTarget() const;

	UFUNCTION(BlueprintCallable, Category = "AI|Combat")
	void StopAttacking();

	//AI Patrol functions
	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	void MoveToNextPatrolPoint();

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	bool HasPatrolPoints() const { return PatrolPoints.Num() > 0; }

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	FVector GetCurrentPatrolPointLocation() const;

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	int32 GetCurrentPatrolIndex() const { return CurrentPatrolIndex; }

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	void SetPatrolSpeed();

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	void SetChaseSpeed();

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	void FaceTarget();

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	void StartPatrolWaitTimer();

	UFUNCTION(BlueprintCallable, Category = "AI|Patrol")
	bool IsWaitingAtPatrolPoint() const { return bIsWaitingAtPatrolPoint; }

	//AI State Functions
	UFUNCTION(BlueprintCallable, Category = "AI|State")
	bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable, Category = "AI|State")
	void OnDeath();

	//Chaos Trigger Functions
	UFUNCTION(BlueprintCallable, Category = "AI|Chaos")
	AChaosTriggerPoint* GetAssignedChaosTriggerPoint() const { return AssignedChaosTriggerPoint; }

	//Weapon Functions
	virtual FVector GetWeaponTargetLocation() override;

	//Explosion Functions
	UFUNCTION(BlueprintCallable, Category = "AI|Explosion")
	void Explode();

	UPROPERTY(BlueprintAssignable, Category = "AI|State")
	FAIHandleDeath OnDeathDelegate;

protected:

	//AI Targeting properties
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Targeting")
	AActor* CurrentTarget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Targeting")
	bool bIsTargetVisible;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Targeting")
	FVector LastKnownTargetLocation;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Targeting")
	bool bIsDead;

	//AI Patrol properties
	TArray<FVector> PatrolPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	AActor* PatrolTargetActor;

	int32 CurrentPatrolIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float PatrolWaitTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float PatrolWalkSpeed = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float ChaseRunSpeed = 400.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Patrol")
	bool bIsWaitingAtPatrolPoint = false;

	FTimerHandle PatrolWaitTimerHandle;

	//AI Combat Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Combat")
	float AttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Combat")
	float AttackCooldown;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Combat")
	bool bCanAttack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Combat")
	float SightRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Combat")
	float LoseSightRange;

	//Chaos Trigger Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Chaos")
	AChaosTriggerPoint* AssignedChaosTriggerPoint = nullptr;

	//Weapon Properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Weapon")
	TSubclassOf<AShooterWeapon> WeaponClass;

	//Explode Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Explosion")
	float ExplosionRadius = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Explosion")
	float ExplosionDamage = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Explosion")
	UParticleSystem* ExplosionEffect;

	FTimerHandle AttackCooldownHandle;

protected:

	UFUNCTION()
    void ResetAttackCoolDown();

};
