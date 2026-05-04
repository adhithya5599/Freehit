// Fill out your copyright notice in the Description page of Project Settings.


#include "DimensionManager.h"
#include "Engine/Engine.h"
#include "DataAsset/DimensionDefinition.h"
#include "GeneratedLevelBuilder.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "AIController.h"
#include "Engine/PostProcessVolume.h"

// Sets default values
ADimensionManager::ADimensionManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADimensionManager::BeginPlay()
{
	Super::BeginPlay();

	CurrentDimensionDefinition = NormalDimensionDefinition;	
	ApplyDimensionState();

	if(CurrentDimensionDefinition)
	{
		const int32 Seed = ResolveSeedForActor(CurrentDimensionDefinition);
	}

	if (AlternateDimensionPostProcessVolume)
	{
		AlternateDimensionPostProcessVolume->bEnabled = true;
		AlternateDimensionPostProcessVolume->BlendWeight = 0.f;
	}

	TargetProcessBlendWeight = 0.f;
}

// Called every frame
void ADimensionManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (AlternateDimensionPostProcessVolume)
	{
		const float CurrentWeight = AlternateDimensionPostProcessVolume->BlendWeight;
		const float NewWeight = FMath::FInterpTo(CurrentWeight, TargetProcessBlendWeight,
			DeltaTime, PostProcessBlendInterpSpeed);
		AlternateDimensionPostProcessVolume->BlendWeight = NewWeight;
	}
}

void ADimensionManager::SetDimensionState(EDimensionState NewState)
{
	if (CurrentDimensionState == NewState) return;

	CurrentDimensionState = NewState;
	CurrentDimensionDefinition = (CurrentDimensionState == EDimensionState::Normal) ? 
		NormalDimensionDefinition : AlternateDimensionDefinition;

	ApplyDimensionState();
	if (CurrentDimensionState == EDimensionState::Alternate && CurrentDimensionDefinition)
	{
		const int32 Seed = ResolveSeedForActor(CurrentDimensionDefinition);
		CurrentDimensionDefinition->FixedSeed = Seed;
		if (AlternateDimensionBuilder)
		{
			if(AlternateDimensionPostProcessVolume)
			{
				TargetProcessBlendWeight = 1.f;
			}

			SetTaggedActorsActive(NormalDimensionTag, false);
			AlternateDimensionBuilder->SetGeneratedActorActive(true);

			if(bRegenerateAlternateDimensionOnSwitch)
			{
				AlternateDimensionBuilder->GenerateAndBuildFromSeed(Seed);
				AlternateDimensionBuilder->SetGeneratedActorActive(true);
			}
		}
	}
	else
	{
		SetTaggedActorsActive(NormalDimensionTag, true);

		if (AlternateDimensionPostProcessVolume)
		{
			TargetProcessBlendWeight = 0.f;
		}

		if (AlternateDimensionBuilder)
		{
			AlternateDimensionBuilder->SetGeneratedActorActive(false);
		}
	}
}

void ADimensionManager::ApplyDimensionState()
{
	const bool bIsNormalDimension = (CurrentDimensionState == EDimensionState::Normal);
}

void ADimensionManager::SetActorsActive(const TArray<AActor*>& Actors, bool bIsActive)
{
	for (AActor* Actor : Actors)
	{
		if (!Actor) continue;

		Actor->SetActorHiddenInGame(!bIsActive);
		Actor->SetActorEnableCollision(bIsActive);
		Actor->SetActorTickEnabled(bIsActive);
	}
}

void ADimensionManager::SwitchDimension()
{
	EDimensionState NewState = (CurrentDimensionState == EDimensionState::Normal) ? 
		EDimensionState::Alternate : EDimensionState::Normal;
	SetDimensionState(NewState);
}

int32 ADimensionManager::ResolveSeedForActor(const UDimensionDefinition* DimensionDefinition)
{
	if (!DimensionDefinition) return 0;

	switch (DimensionDefinition->SeedMode)
	{
		case EDimensionSeedMode::Fixed:
			return DimensionDefinition->FixedSeed;

		case EDimensionSeedMode::Random:
			return FMath::Rand();

		case EDimensionSeedMode::PersistentRun:
		{
			if (const int32* ExistingSeed = PersistentSeeds.Find(DimensionDefinition->DimensionId))
				return *ExistingSeed;

			const int32 NewSeed = FMath::Rand();
			PersistentSeeds.Add(DimensionDefinition->DimensionId, NewSeed);
			return NewSeed;
		}

		default:
			return DimensionDefinition->FixedSeed;
	}
}

void ADimensionManager::SetTaggedActorsActive(FName Tag, bool bIsActive)
{
	TArray<AActor*> TaggedActors;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), Tag, TaggedActors);
	
	SetActorsActive(TaggedActors, bIsActive);
}