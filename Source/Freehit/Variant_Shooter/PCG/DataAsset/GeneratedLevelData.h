#pragma once

#include "CoreMinimal.h"
#include "GeneratedLevelData.generated.h"

UENUM(BlueprintType)
enum class EGenCellType : uint8
{
	Empty UMETA(DisplayName = "Empty"),
	Floor UMETA(DisplayName = "Floor"),
	Wall UMETA(DisplayName = "Wall"),
	Obstacle UMETA(DisplayName = "Obstacle"),
	PlayerStart UMETA(DisplayName = "PlayerStart"),
	EnemySpawn UMETA(DisplayName = "EnemySpawn"),
	Collectible UMETA(DisplayName = "Collectible"),
};

USTRUCT(BlueprintType)
struct FGenCell
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 X = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Y = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EGenCellType CellType = EGenCellType::Empty;
};

USTRUCT(BlueprintType)
struct FGeneratedLevelData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Width = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Height = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGenCell> Cells;
};