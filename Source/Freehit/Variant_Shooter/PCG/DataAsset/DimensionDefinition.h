// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DimensionDefinition.generated.h"

/**
 * 
 */

class UPCGGraphInterface;

UENUM(BlueprintType)
enum class EDimensionSeedMode : uint8
{
	Fixed UMETA(DisplayName = "Fixed"),
	Random UMETA(DisplayName = "Random"),
	PersistentRun UMETA(DisplayName = "PersistentRun")
};

UCLASS()
class FREEHIT_API UDimensionDefinition : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dimension")
	FName DimensionId = NAME_None;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dimension")
	EDimensionSeedMode SeedMode = EDimensionSeedMode::Fixed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dimension")
	int32 FixedSeed = 1337;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dimension")
	bool bCanRegeneratePCGOnEnter = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	int32 GridWidth = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	int32 GridHeight = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	float ObstacleChance = .12f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	float HazardChance = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	int32 EnemySpawnCount = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	int32 CollectibleSpawnCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation")
	int32 MinEnemySpawnDistanceFromPlayer = 4;

};
