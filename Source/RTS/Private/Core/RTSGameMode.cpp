// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSGameMode.h"
#include "Core/RTSGameState.h"
#include "Core/RTSPlayerState.h"
#include "Player/RTSPlayerController.h"
#include "Player/RTSCameraManager.h"
#include "UI/RTSHUD.h"
#include "UObject/ConstructorHelpers.h"

ARTSGameMode::ARTSGameMode()
{
	// Set default classes for multiplayer RTS
	PlayerControllerClass = ARTSPlayerController::StaticClass();
	GameStateClass = ARTSGameState::StaticClass();
	PlayerStateClass = ARTSPlayerState::StaticClass();
	HUDClass = ARTSHUD::StaticClass();
	
	// Use the camera manager as the default pawn
	DefaultPawnClass = ARTSCameraManager::StaticClass();
	
	// Store reference to camera class for spawning
	CameraManagerClass = ARTSCameraManager::StaticClass();

	// Allow seamless travel for multiplayer
	bUseSeamlessTravel = true;
}

void ARTSGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	// Additional setup when player joins
	if (ARTSPlayerController* RTSController = Cast<ARTSPlayerController>(NewPlayer))
	{
		// The pawn (camera) should already be spawned by the base class
		// Additional initialization can be done here
		
		UE_LOG(LogTemp, Log, TEXT("RTS Player logged in: %s"), *NewPlayer->GetName());
	}
}

void ARTSGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	UE_LOG(LogTemp, Log, TEXT("RTS Player logged out: %s"), *Exiting->GetName());
}

ARTSCameraManager* ARTSGameMode::SpawnCameraForPlayer(APlayerController* PlayerController)
{
	if (!PlayerController || !CameraManagerClass)
	{
		return nullptr;
	}

	// Spawn camera at default location
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = PlayerController;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ARTSCameraManager* Camera = GetWorld()->SpawnActor<ARTSCameraManager>(
		CameraManagerClass,
		DefaultCameraSpawnLocation,
		FRotator::ZeroRotator,
		SpawnParams
	);

	if (Camera)
	{
		PlayerController->Possess(Camera);
	}

	return Camera;
}
