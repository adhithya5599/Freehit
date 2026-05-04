#pragma once

#include "CoreMinimal.h"
#include "DataAsset/GeneratedLevelData.h"
#include "DataAsset/DimensionDefinition.h"

class DimensionLayoutGenerator
{

public:

	FGeneratedLevelData GenerateLayoutFromDefinition(const UDimensionDefinition* DimensionDefinition);

private:

	FGenCell CreateCell(int32 X, int32 Y, EGenCellType CellType) const;

	int32 GetCellIndex(int32 X, int32 Y, int32 Width) const;
	bool IsInteriorCoordinate(int32 X, int32 Y, int32 Width, int32 Height) const;

	void PlaceSpecialCells(FGeneratedLevelData& LevelData, FRandomStream& RandomStream,
		int32 NumEnemySpawn, int32 NumCollectibles, int32 MinEnemySpawnDistanceFromPlayer);

	bool TryPlaceCell(FGeneratedLevelData& Data, FRandomStream& RandomStream, EGenCellType CellType);

	bool TryPlaceEnemySpawnFromPlayer(FGeneratedLevelData& Data, FRandomStream& RandomStream, 
		int32 MinDistanceFromPlayerStart) const;

	bool IsFarFromPlayerStart(const FGeneratedLevelData& Data, int32 X, int32 Y, int32 MinDistanceFromPlayerStart) const;

	bool IsNearCover(const FGeneratedLevelData& Data, int32 X, int32 Y, int32 Radius, int32 MaxNearCover) const;
};