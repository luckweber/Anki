// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "RTSGameState.generated.h"

/**
 * ARTSGameState
 * 
 * Holds game state that needs to be replicated to all clients.
 * Used for global game data like match time, scores, etc.
 */
UCLASS()
class RTS_API ARTSGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ARTSGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// GAME STATE DATA
	// ============================================

	/** Current game time (seconds since match started) */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|GameState")
	float MatchTime;

	/** Is the game paused? */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|GameState")
	bool bIsGamePaused;

	/** Maximum number of players allowed */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|GameState")
	int32 MaxPlayers = 4;

	// ============================================
	// FUNCTIONS
	// ============================================

	/** Get the current match time */
	UFUNCTION(BlueprintCallable, Category = "RTS|GameState")
	float GetMatchTime() const { return MatchTime; }

	/** Set game pause state (Server only) */
	UFUNCTION(BlueprintCallable, Category = "RTS|GameState", BlueprintAuthorityOnly)
	void SetGamePaused(bool bPaused);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
};


