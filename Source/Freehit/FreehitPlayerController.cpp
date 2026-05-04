// Copyright Epic Games, Inc. All Rights Reserved.


#include "FreehitPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "FreehitCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "Freehit.h"

AFreehitPlayerController::AFreehitPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AFreehitCameraManager::StaticClass();
}

void AFreehitPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AFreehitPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
		}
	}
	
}
