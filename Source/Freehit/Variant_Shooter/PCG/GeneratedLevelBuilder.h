// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DataAsset/GeneratedLevelData.h"
#include "GeneratedLevelBuilder.generated.h"

class APlayerStart;
class UInstancedStaticMeshComponent;
class UStaticMesh;
class UDimensionDefinition;
class UBoxComponent;

UCLASS()
class FREEHIT_API AGeneratedLevelBuilder : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGeneratedLevelBuilder();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	UPROPERTY(EditAnywhere, Category = "Generation")
	float CellSize = 200.f;

	UPROPERTY(EditAnywhere, Category = "Generation")
	bool bGenerateOnBeginPlay = true;

	UPROPERTY(EditAnywhere, Category = "Meshes")
	TObjectPtr<UStaticMesh> WallMesh;

	UPROPERTY(EditAnywhere, Category = "Meshes")
	TObjectPtr<UStaticMesh> ObstacleMesh;

	UPROPERTY(EditAnywhere, Category = "Spawn Classes")
	TSubclassOf<AActor> EnemyClass;

	UPROPERTY(EditAnywhere, Category = "Spawn Classes")
	TSubclassOf<AActor> PickupClass;

	UPROPERTY(EditAnywhere, Category = "Spawn Classes")
	TSubclassOf<APlayerStart> PlayerStartClass;

	UPROPERTY(EditAnywhere, Category = "Generation")
	TObjectPtr<UDimensionDefinition> AlternateDimensionDefinition;

	UFUNCTION(BlueprintCallable, Category = "Generation")
	void GenerateAndLevel();

	UFUNCTION(BlueprintCallable, Category = "Generation")
	void ClearLevel();

	UFUNCTION(BlueprintCallable, Category = "Generation")
	void GenerateAndBuildFromSeed(int32 NewSeed);

	UFUNCTION(BlueprintCallable, Category = "Generation")
	void SetGeneratedActorActive(bool bIsActive);

private:

	void BuildFromData(const FGeneratedLevelData& LevelData);
	void SpawnCellActor(TSubclassOf<AActor> ActorClass, const FVector& Location);
	FVector GetCellWorldLocation(int32 X, int32 Y) const;
	void ClearMeshInstances();

private:

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UInstancedStaticMeshComponent> WallMeshComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UInstancedStaticMeshComponent> ObstacleMeshComponent;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UBoxComponent> GenerationBounds;

	UPROPERTY()
	TArray<AActor*> SpawnedActors;
};
