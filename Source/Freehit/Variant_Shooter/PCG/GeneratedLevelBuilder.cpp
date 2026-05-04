// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratedLevelBuilder.h"
#include "DimensionLayoutGenerator.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Components/SceneComponent.h"
#include "DataAsset/DimensionDefinition.h"
#include "Components/BoxComponent.h"

// Sets default values
AGeneratedLevelBuilder::AGeneratedLevelBuilder()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	WallMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("WallMeshComponent"));
	WallMeshComponent->SetupAttachment(Root);
	WallMeshComponent->SetVisibility(true);
	WallMeshComponent->SetHiddenInGame(false);

	ObstacleMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("ObstacleMeshComponent"));
	ObstacleMeshComponent->SetupAttachment(Root);
	ObstacleMeshComponent->SetHiddenInGame(false);
	ObstacleMeshComponent->SetVisibility(true);

	GenerationBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("GenerationBounds"));
	GenerationBounds->SetupAttachment(Root);
	GenerationBounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GenerationBounds->SetHiddenInGame(false);

}

// Called when the game starts or when spawned
void AGeneratedLevelBuilder::BeginPlay()
{
	Super::BeginPlay();
	
	if (bGenerateOnBeginPlay)
	{
		GenerateAndLevel();
	}
}

void AGeneratedLevelBuilder::GenerateAndLevel()
{
	ClearLevel();
	ClearMeshInstances();

	if (WallMeshComponent)
	{
		WallMeshComponent->SetStaticMesh(WallMesh);
		WallMeshComponent->MarkRenderStateDirty();
	}

	if (ObstacleMeshComponent)
	{
		ObstacleMeshComponent->SetStaticMesh(ObstacleMesh);
		ObstacleMeshComponent->MarkRenderStateDirty();
	}

	DimensionLayoutGenerator Generator;
	FGeneratedLevelData LevelData;

	if (AlternateDimensionDefinition)
	{
		LevelData = Generator.GenerateLayoutFromDefinition(AlternateDimensionDefinition);
	}

	BuildFromData(LevelData);
}

void AGeneratedLevelBuilder::ClearLevel()
{
	for (AActor* Actor : SpawnedActors)
	{
		if(IsValid(Actor))
		{
			Actor->Destroy();
		}
	}

	SpawnedActors.Empty();
}

void AGeneratedLevelBuilder::BuildFromData(const FGeneratedLevelData& LevelData)
{
	for (const FGenCell& Cell : LevelData.Cells)
	{

		const FVector SpawnLocation = GetCellWorldLocation(Cell.X, Cell.Y);
		const FVector LocalLocation = Root->GetComponentTransform().InverseTransformPosition(SpawnLocation);

		const FVector BoundsExtent = GenerationBounds ? GenerationBounds->GetScaledBoxExtent() : 
			FVector(LevelData.Width * CellSize * 0.5f, LevelData.Height * CellSize * 0.5f, 100.f);
		const float CellWidth = (BoundsExtent.X * 2.f) / LevelData.Width;
		const float CellHeight = (BoundsExtent.Y * 2.f) / LevelData.Height;
		const FVector InstanceScale(CellWidth / 100.f, CellHeight / 100.f, 2.f);

		switch (Cell.CellType)
		{
			case EGenCellType::Wall:
				if (WallMeshComponent && WallMesh)
				{
					WallMeshComponent->AddInstance(FTransform(FRotator::ZeroRotator, LocalLocation, InstanceScale));
				}
				break;

			case EGenCellType::Obstacle:
				if(ObstacleMeshComponent && ObstacleMesh)
				{
					ObstacleMeshComponent->AddInstance(FTransform(FRotator::ZeroRotator, 
						LocalLocation));
				}
				break;

			case EGenCellType::EnemySpawn:
				SpawnCellActor(EnemyClass, SpawnLocation);
				break;

			case EGenCellType::Collectible:
				SpawnCellActor(PickupClass, SpawnLocation);
				break;

			case EGenCellType::PlayerStart:
				SpawnCellActor(PlayerStartClass, SpawnLocation);
				break;

			default:
				break;
		}
	}
}

void AGeneratedLevelBuilder::SpawnCellActor(TSubclassOf<AActor> ActorClass, const FVector& Location)
{
	if (!ActorClass || !GetWorld()) return;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;

	AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(ActorClass, Location,
		FRotator::ZeroRotator, SpawnParams);

	if(SpawnedActor)
	{
		SpawnedActors.Add(SpawnedActor);
	}
}

FVector AGeneratedLevelBuilder::GetCellWorldLocation(int32 X, int32 Y) const
{
	if (!GenerationBounds) return GetActorLocation() + FVector(X * CellSize, Y * CellSize, 0.f);

	const FVector BoundsCenter = GenerationBounds->GetComponentLocation();
	const FVector BoundsExtent = GenerationBounds->GetScaledBoxExtent();

	const float MinX = BoundsCenter.X - BoundsExtent.X;
	const float MinY = BoundsCenter.Y - BoundsExtent.Y;
	const float Z = BoundsCenter.Z;

	const float CellWidth = (BoundsExtent.X * 2.f) / AlternateDimensionDefinition->GridWidth;
	const float CellHeight = (BoundsExtent.Y * 2.f) / AlternateDimensionDefinition->GridHeight;

	return FVector(MinX + (X + 0.5f) * CellWidth, MinY + (Y + 0.5f) * CellHeight, Z);

}

void AGeneratedLevelBuilder::ClearMeshInstances()
{
	if (WallMeshComponent)
	{
		WallMeshComponent->ClearInstances();
	}

	if (ObstacleMeshComponent)
	{
		ObstacleMeshComponent->ClearInstances();
	}
}

void AGeneratedLevelBuilder::GenerateAndBuildFromSeed(int32 NewSeed)
{
	AlternateDimensionDefinition->FixedSeed = NewSeed;
	GenerateAndLevel();
	SetGeneratedActorActive(true);
}

void AGeneratedLevelBuilder::SetGeneratedActorActive(bool bIsActive)
{

	if (WallMeshComponent)
	{
		WallMeshComponent->SetVisibility(bIsActive, true);
		WallMeshComponent->SetHiddenInGame(!bIsActive, true);
		WallMeshComponent->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	}

	if (ObstacleMeshComponent)
	{
		ObstacleMeshComponent->SetVisibility(bIsActive, true);
		ObstacleMeshComponent->SetHiddenInGame(!bIsActive, true);
		ObstacleMeshComponent->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryAndPhysics : 
			ECollisionEnabled::NoCollision);
	}

	for (AActor* Actor : SpawnedActors)
	{
		if (!IsValid(Actor)) continue;

		Actor->SetActorHiddenInGame(!bIsActive);
		Actor->SetActorEnableCollision(bIsActive);
		Actor->SetActorTickEnabled(bIsActive);
	}
}
