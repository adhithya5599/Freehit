// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DimensionManager.generated.h"

UENUM(BlueprintType)
enum class EDimensionState : uint8
{
	Normal UMETA(DisplayName = "Normal"),
	Alternate UMETA(DisplayName = "Alternate")
};

class UDimensionDefinition;
class AGeneratedLevelBuilder;
class APostProcessVolume;

UCLASS()
class FREEHIT_API ADimensionManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADimensionManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Dimension")
	void SwitchDimension();

	UFUNCTION(BlueprintCallable, Category = "Dimension")
	void SetDimensionState(EDimensionState NewState);

	UFUNCTION(BlueprintCallable, Category = "Dimension")
	EDimensionState GetDimensionState() const { return CurrentDimensionState; }

	int32 ResolveSeedForActor(const UDimensionDefinition* DimensionDefinition);

private:

	void ApplyDimensionState();

	void SetTaggedActorsActive(FName Tag, bool bIsActive);
	void SetActorsActive(const TArray<AActor*>& Actors, bool bIsActive);

private:

	UPROPERTY(EditAnywhere, Category = "Dimension")
	EDimensionState CurrentDimensionState = EDimensionState::Normal;

	UPROPERTY(EditAnywhere, Category = "Dimension")
	TObjectPtr<UDimensionDefinition> NormalDimensionDefinition;

	UPROPERTY(EditAnywhere, Category = "Dimension")
	TObjectPtr<UDimensionDefinition> AlternateDimensionDefinition;

	UPROPERTY(EditAnywhere, Category = "Dimension")
	TObjectPtr<UDimensionDefinition> CurrentDimensionDefinition = nullptr;

	UPROPERTY()
	TMap<FName, int32> PersistentSeeds;

	UPROPERTY(EditInstanceOnly, Category = "Dimension")
	TObjectPtr<AGeneratedLevelBuilder> AlternateDimensionBuilder = nullptr;

	UPROPERTY(EditInstanceOnly, Category = "Dimension")
	bool bRegenerateAlternateDimensionOnSwitch = true;

	UPROPERTY(EditAnywhere, Category = "Dimension")
	FName NormalDimensionTag = TEXT("NormalDimension");

	UPROPERTY(EditInstanceOnly, Category = "Dimension|Effects")
	TObjectPtr<APostProcessVolume> AlternateDimensionPostProcessVolume = nullptr;

	UPROPERTY(EditAnywhere, Category = "Dimension|Effects")
	float PostProcessBlendInterpSpeed = 3.f;
	
	float TargetProcessBlendWeight = 0.f;
};
