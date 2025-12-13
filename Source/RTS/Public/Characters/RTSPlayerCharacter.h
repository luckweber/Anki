// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/RTSCharacterBase.h"
#include "RTSPlayerCharacter.generated.h"

/**
 * ARTSPlayerCharacter
 * 
 * Player-controlled character (squad member).
 * In Kenshi, players control a squad of characters.
 * This class represents one of those controllable units.
 */
UCLASS()
class RTS_API ARTSPlayerCharacter : public ARTSCharacterBase
{
	GENERATED_BODY()

public:
	ARTSPlayerCharacter();

	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	/** Is this character currently selected by the player? */
	UFUNCTION(BlueprintPure, Category = "RTS|Player")
	bool IsPlayerSelected() const;

	/** Can this character be controlled by the player? */
	UFUNCTION(BlueprintPure, Category = "RTS|Player")
	bool IsPlayerControllable() const { return bIsPlayerControllable; }

	/** Set if this character can be controlled by player */
	UFUNCTION(BlueprintCallable, Category = "RTS|Player")
	void SetPlayerControllable(bool bControllable);

	/** Get the player that owns this character */
	UFUNCTION(BlueprintPure, Category = "RTS|Player")
	class ARTSPlayerState* GetOwningPlayerState() const;

protected:
	/** Can this character be controlled by the player? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Player")
	bool bIsPlayerControllable = true;

	/** Should use PlayerState's ASC instead of character's own? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Player")
	bool bUsePlayerStateASC = true;
};

