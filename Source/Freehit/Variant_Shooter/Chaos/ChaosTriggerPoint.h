#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChaosTriggerPoint.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class FREEHIT_API AChaosTriggerPoint : public AActor
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    AChaosTriggerPoint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
    USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	UBoxComponent* TriggerBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	UStaticMeshComponent* VisualMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	UPrimitiveComponent* PhysicsTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chaos Trigger")
	FVector ImpulseDirection = FVector(1.f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	float ChaosImpulseStrength = 2500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	bool bEnableSimulatePhysicsBeforeImpulse = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chaos Trigger")
	bool bTriggerOnlyOnce = true;

	UPROPERTY(BlueprintReadOnly, Category = "Chaos Trigger")
	bool bHasBeenTriggered = false;

public:

	UFUNCTION(BlueprintCallable, Category = "Chaos Trigger")
	bool TriggerChaos(AActor* InstigatorActor);

	UFUNCTION(BlueprintImplementableEvent, Category = "Chaos Trigger")
	void BP_OnChaosTriggered(AActor* InstigatorActor);

	UFUNCTION(BlueprintNativeEvent, Category = "Chaos Trigger")
	void OnChaosTriggeredNative(AActor* InstigatorActor);

	virtual void OnChaosTriggeredNative_Implementation(AActor* InstigatorActor);

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;
};