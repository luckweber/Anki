// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RTSGameMode.generated.h"

class ARTSCameraManager;
class ARTSHUD;

/**
 * ARTSGameMode
 * 
 * Game mode for the RTS game. Configures:
 * - Player Controller class
 * - Default Pawn class (RTS Camera)
 * - Game State class
 * - Player State class
 * 
 * In RTS style, players control a camera pawn and issue commands to units,
 * rather than directly controlling a character.
 */
UCLASS()
class RTS_API ARTSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARTSGameMode();

	/** Called when a player joins the game */
	virtual void PostLogin(APlayerController* NewPlayer) override;

	/** Called when a player leaves the game */
	virtual void Logout(AController* Exiting) override;

protected:
	/** Spawn a camera pawn for the player */
	UFUNCTION(BlueprintCallable, Category = "RTS|GameMode")
	ARTSCameraManager* SpawnCameraForPlayer(APlayerController* PlayerController);

	/** Default location to spawn camera */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|GameMode")
	FVector DefaultCameraSpawnLocation = FVector(0.0f, 0.0f, 500.0f);

	/** Camera Manager class to spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|GameMode")
	TSubclassOf<ARTSCameraManager> CameraManagerClass;
};
