// Fill out your copyright notice in the Description page of Project Settings.


#include "AIShooterCharacter.h"
#include "AIShooterController.h"
#include "Components/SplineComponent.h"
#include "ShooterWeapon.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"

AAIShooterCharacter::AAIShooterCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	CurrentTarget = nullptr;
	bIsTargetVisible = false;
	bIsDead = false;
	bCanAttack = true;
	LastKnownTargetLocation = FVector::ZeroVector;

	CurrentPatrolIndex = 0;
	PatrolWaitTime = 2.0f;

	AttackRange = 1000.0f;
	AttackCooldown = 1.0f;
	SightRange = 1500.0f;
	LoseSightRange = 2000.0f;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AAIShooterCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (WeaponClass)
	{
		AddWeaponClass(WeaponClass);
	}

	if (!PatrolTargetActor) return;

	USplineComponent* SplineComponent = PatrolTargetActor->FindComponentByClass<USplineComponent>();
	if (!SplineComponent) return;

	PatrolPoints.Empty();
	const int32 NumPoints = SplineComponent->GetNumberOfSplinePoints();
	for (int32 i = 0; i < NumPoints; ++i)
	{
		const FVector PointLocation = SplineComponent->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
		PatrolPoints.Add(PointLocation);
	}
	CurrentPatrolIndex = 0;
}

void AAIShooterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AAIShooterCharacter::ResetAttackCoolDown()
{
	bCanAttack = true;
}

void AAIShooterCharacter::ClearTarget()
{
	StopAttacking();
	CurrentTarget = nullptr;
	bIsTargetVisible = false;
	LastKnownTargetLocation = FVector::ZeroVector;
}

void AAIShooterCharacter::SetCurrentTarget(AActor* NewTarget)
{
	CurrentTarget = NewTarget;
	if(!CurrentTarget) return;

	LastKnownTargetLocation = CurrentTarget->GetActorLocation();
}

void AAIShooterCharacter::SetCanSeeTarget(bool bCanSee)
{
	bIsTargetVisible = bCanSee;
	if(bIsTargetVisible && CurrentTarget)
	{
		LastKnownTargetLocation = CurrentTarget->GetActorLocation();
	}
}

bool AAIShooterCharacter::IsTargetInRange() const
{
	if (!CurrentTarget || bIsDead) return false;

	const float DistanceToTarget = FVector::DistSquared(GetActorLocation(), CurrentTarget->GetActorLocation());
	return DistanceToTarget <= FMath::Square(AttackRange);
}

bool AAIShooterCharacter::CanAttackTarget() const
{
	return CurrentTarget != nullptr && bIsTargetVisible && bCanAttack
		&& IsTargetInRange() && !bIsDead;
}

void AAIShooterCharacter::AttackTarget()
{
	if (!CanAttackTarget()) return;

	FaceTarget();

	bCanAttack = false;

	DoStartFiring();
	
	GetWorldTimerManager().SetTimer(AttackCooldownHandle, this, &AAIShooterCharacter::ResetAttackCoolDown, 
		AttackCooldown, false);
}

void AAIShooterCharacter::StopAttacking()
{
	DoStopFiring();
}

FVector AAIShooterCharacter::GetCurrentPatrolPointLocation() const
{
	if (PatrolPoints.Num() == 0) return GetActorLocation();
	if (!PatrolPoints.IsValidIndex(CurrentPatrolIndex)) return GetActorLocation();

	const int32 SafeIndex = FMath::Clamp(CurrentPatrolIndex, 0, PatrolPoints.Num() - 1);
	return PatrolPoints[SafeIndex];
}

void AAIShooterCharacter::SetPatrolSpeed()
{
	if(UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = PatrolWalkSpeed;
	}
}

void AAIShooterCharacter::SetChaseSpeed()
{
	if(UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->MaxWalkSpeed = ChaseRunSpeed;
	}
}

void AAIShooterCharacter::FaceTarget()
{
	if (!CurrentTarget) return;

	FVector ToTarget = CurrentTarget->GetActorLocation() - GetActorLocation();
	ToTarget.Z = 0.f;

	if (ToTarget.IsNearlyZero()) return;

	const FRotator TargetRotation = ToTarget.Rotation();
	SetActorRotation(FRotator(0.f, TargetRotation.Yaw, 0.f));
}

void AAIShooterCharacter::StartPatrolWaitTimer()
{
	if (bIsDead) return;

	bIsWaitingAtPatrolPoint = true;

	GetWorldTimerManager().ClearTimer(PatrolWaitTimerHandle);
	GetWorldTimerManager().SetTimer(PatrolWaitTimerHandle, this, &AAIShooterCharacter::MoveToNextPatrolPoint,
		PatrolWaitTime, false);
}

void AAIShooterCharacter::MoveToNextPatrolPoint()
{
	if (PatrolPoints.Num() == 0)
	{
		CurrentPatrolIndex = 0;
		return;
	}
	
	CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
	bIsWaitingAtPatrolPoint = false;

	if (AAIShooterController* ShooterController = Cast<AAIShooterController>(GetController()))
	{
		SetPatrolSpeed();
		ShooterController->MoveToWorldLocation(GetCurrentPatrolPointLocation(), 150.f);
	}
}

void AAIShooterCharacter::OnDeath()
{
	if (bIsDead) return;

	bIsDead = true;
	bIsTargetVisible = false;
	bCanAttack = false;

	GetWorldTimerManager().ClearTimer(AttackCooldownHandle);
	OnDeathDelegate.Broadcast(this);
}

FVector AAIShooterCharacter::GetWeaponTargetLocation()
{
	if (CurrentTarget) return CurrentTarget->GetActorLocation() + FVector(0.f, 0.f, 50.f);

	return GetActorLocation() + GetActorForwardVector() * MaxAimDistance;
}

void AAIShooterCharacter::Explode()
{
	if (bIsDead) return;

	UGameplayStatics::ApplyRadialDamage(this, ExplosionDamage, GetActorLocation(), ExplosionRadius,
		UDamageType::StaticClass(), TArray<AActor*>(), this, GetController(), true);
	
	if (ExplosionEffect)
	{
		//Spawn Particle System at the character's location
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ExplosionEffect, 
			GetActorLocation(), FRotator::ZeroRotator, true);
	}

	OnDeath();
	Destroy();
}
