
#include "DimensionLayoutGenerator.h"


FGeneratedLevelData DimensionLayoutGenerator::GenerateLayoutFromDefinition(const UDimensionDefinition* DimensionDefinition)
{
	const int32 Width = FMath::Max(DimensionDefinition->GridWidth, 10);
	const int32 Height = FMath::Max(DimensionDefinition->GridHeight, 10);

	FGeneratedLevelData Result;
	Result.Width = Width;
	Result.Height = Height;
	Result.Cells.Reserve(Width * Height);

	const int32 Seed = DimensionDefinition->FixedSeed;

	FRandomStream RandomSeed(Seed);

	for (int32 Y = 0; Y < Height; Y++)
	{
		for (int32 X = 0; X < Width; X++)
		{
			const bool bIsBorder = (X == 0 || X == Width - 1 || Y == 0 || Y == Height - 1);
			EGenCellType CellType = bIsBorder ? EGenCellType::Wall : EGenCellType::Floor;
			if (!bIsBorder)
			{
				const float Roll = RandomSeed.FRand();
				if(Roll < (DimensionDefinition->ObstacleChance * 0.2f) && !IsNearCover(Result, X, Y, 1, 1))
				{
					CellType = EGenCellType::Obstacle;
				}
				else if (DimensionDefinition->HazardChance > 0.f)
				{
					const float HazardRoll = RandomSeed.FRand();
					if (HazardRoll < (DimensionDefinition->HazardChance * 0.2f))
					{
						CellType = EGenCellType::Obstacle;
					}
				}
			}
			
			Result.Cells.Add(CreateCell(X, Y, CellType));
		}
	}

	PlaceSpecialCells(Result, RandomSeed, DimensionDefinition->EnemySpawnCount, 
		DimensionDefinition->CollectibleSpawnCount, DimensionDefinition->MinEnemySpawnDistanceFromPlayer);

	return Result;
}

FGenCell DimensionLayoutGenerator::CreateCell(int32 X, int32 Y, EGenCellType CellType) const
{
	FGenCell Cell;
	Cell.X = X;
	Cell.Y = Y;
	Cell.CellType = CellType;
	return Cell;
}

int32 DimensionLayoutGenerator::GetCellIndex(int32 X, int32 Y, int32 Width) const
{
	return Y * Width + X;
}

bool DimensionLayoutGenerator::IsInteriorCoordinate(int32 X, int32 Y, int32 Width, int32 Height) const
{
	return X > 0 && X < Width - 1 && Y > 0 && Y < Height - 1;
}

void DimensionLayoutGenerator::PlaceSpecialCells(FGeneratedLevelData& LevelData, FRandomStream& RandomStream,
	int32 NumEnemySpawn, int32 NumCollectibles, int32 MinEnemySpawnDistanceFromPlayer)
{
	const int32 CenterX = LevelData.Width / 2;
	const int32 CenterY = LevelData.Height / 2;

	bool bPlayerStartPlaced = false;

	for (int32 Radius = 0; Radius < FMath::Max(LevelData.Width, LevelData.Height); Radius++)
	{
		for (int32 Y = CenterY - Radius; Y <= CenterY + Radius; Y++)
		{
			for (int32 X = CenterX - Radius; X <= CenterX + Radius; X++)
			{
				if (!IsInteriorCoordinate(X, Y, LevelData.Width, LevelData.Height)) continue;

				const int32 CellIndex = GetCellIndex(X, Y, LevelData.Width);
				if (LevelData.Cells.IsValidIndex(CellIndex) &&
					LevelData.Cells[CellIndex].CellType == EGenCellType::Floor)
				{
					LevelData.Cells[CellIndex].CellType = EGenCellType::PlayerStart;
					bPlayerStartPlaced = true;
					break;
				}
			}
			if (bPlayerStartPlaced) break;
		}

		if (bPlayerStartPlaced) break;
	}

	for (int32 i = 0; i < NumEnemySpawn; i++)
	{
		if (!TryPlaceEnemySpawnFromPlayer(LevelData, RandomStream, MinEnemySpawnDistanceFromPlayer)) break;
	}

	for (int32 i = 0; i < NumCollectibles; i++)
	{
		if(!TryPlaceCell(LevelData, RandomStream, EGenCellType::Collectible)) break;
	}
}

bool DimensionLayoutGenerator::TryPlaceCell(FGeneratedLevelData& Data, FRandomStream& RandomStream, EGenCellType CellType)
{
	TArray<int32> ValidIndices;
	ValidIndices.Reserve(Data.Cells.Num());

	for (int32 i = 0; i < Data.Cells.Num(); i++)
	{
		const FGenCell& Cell = Data.Cells[i];

		if (!IsInteriorCoordinate(Cell.X, Cell.Y, Data.Width, Data.Height)) continue;

		if (Cell.CellType == EGenCellType::Floor)
		{
			ValidIndices.Add(i);
		}
	}

	if (ValidIndices.Num() == 0) return false;

	const int32 RandomIndex = RandomStream.RandRange(0, ValidIndices.Num() - 1);
	const int32 CellIndex = ValidIndices[RandomIndex];

	Data.Cells[CellIndex].CellType = CellType;
	return true;
}

bool DimensionLayoutGenerator::TryPlaceEnemySpawnFromPlayer(FGeneratedLevelData& Data, FRandomStream& RandomStream, int32 MinDistanceFromPlayerStart) const
{
	TArray<int32> ValidIndices;
	ValidIndices.Reserve(Data.Cells.Num());

	for (int32 i = 0; i < Data.Cells.Num(); i++)
	{
		const FGenCell& Cell = Data.Cells[i];

		if (!IsInteriorCoordinate(Cell.X, Cell.Y, Data.Width, Data.Height)) continue;

		if (Cell.CellType != EGenCellType::Floor) continue;

		if(IsFarFromPlayerStart(Data, Cell.X, Cell.Y, MinDistanceFromPlayerStart))
		{
			ValidIndices.Add(i);
		}
	}

	if (ValidIndices.Num() == 0) return false;

	const int32 RandomIndex = RandomStream.RandRange(0, ValidIndices.Num() - 1);
	const int32 CellIndex = ValidIndices[RandomIndex];

	Data.Cells[CellIndex].CellType = EGenCellType::EnemySpawn;
	return true;
}

bool DimensionLayoutGenerator::IsFarFromPlayerStart(const FGeneratedLevelData& Data, int32 X, int32 Y, 
	int32 MinDistanceFromPlayerStart) const
{
	for (const FGenCell& Cell : Data.Cells)
	{
		if (Cell.CellType != EGenCellType::PlayerStart) continue;
		
		const int32 Distance = FMath::Abs(Cell.X - X) + FMath::Abs(Cell.Y - Y);
		return Distance >= MinDistanceFromPlayerStart;
	}
	
	return true;
}

bool DimensionLayoutGenerator::IsNearCover(const FGeneratedLevelData& Data, int32 X, int32 Y, int32 Radius, 
	int32 MaxNearCover) const
{
	int32 NearCoverCount = 0;
	for (const FGenCell& Cell : Data.Cells)
	{
		if (Cell.CellType != EGenCellType::Obstacle) continue;

		const bool bWithinX = FMath::Abs(Cell.X - X) <= Radius;
		const bool bWithinY = FMath::Abs(Cell.Y - Y) <= Radius;

		if(bWithinX && bWithinY)
		{
			NearCoverCount++;
			if (NearCoverCount > MaxNearCover) return true;
		}
	}
	
	return false;
}