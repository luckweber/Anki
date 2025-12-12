// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "RTSPlayerState.generated.h"

class URTSAbilitySystemComponent;
class URTSAttributeSet;

/**
 * ARTSPlayerState
 * 
 * Player state that persists across pawn deaths/respawns.
 * Contains the Ability System Component for player-controlled characters.
 * 
 * In multiplayer GAS setup, the ASC lives on PlayerState because:
 * - PlayerState persists when pawns are destroyed
 * - Allows attributes to survive death/respawn
 * - Better for replication ownership
 */
UCLASS()
class RTS_API ARTSPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ARTSPlayerState();

	// ============================================
	// IAbilitySystemInterface
	// ============================================

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/** Get our custom ASC */
	UFUNCTION(BlueprintCallable, Category = "RTS|Abilities")
	URTSAbilitySystemComponent* GetRTSAbilitySystemComponent() const { return AbilitySystemComponent; }

	/** Get our attribute set */
	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	URTSAttributeSet* GetAttributeSet() const { return AttributeSet; }

	// ============================================
	// PLAYER DATA
	// ============================================

	/** Player's faction/team ID */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|Player")
	int32 FactionID;

	/** Player's display name */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|Player")
	FString DisplayName;

	/** Player's color (for UI, unit tints, etc.) */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|Player")
	FLinearColor PlayerColor;

	/** Number of units this player controls */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "RTS|Player")
	int32 UnitCount;

	// ============================================
	// FUNCTIONS
	// ============================================

	/** Set the player's faction */
	UFUNCTION(BlueprintCallable, Category = "RTS|Player", BlueprintAuthorityOnly)
	void SetFactionID(int32 NewFactionID);

	/** Set the player's color */
	UFUNCTION(BlueprintCallable, Category = "RTS|Player", BlueprintAuthorityOnly)
	void SetPlayerColor(FLinearColor NewColor);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

	// ============================================
	// COMPONENTS
	// ============================================

	/** 
	 * Ability System Component
	 * Lives on PlayerState for proper multiplayer replication.
	 * The pawn's ASC will point to this one.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Abilities")
	URTSAbilitySystemComponent* AbilitySystemComponent;

	/** Attribute Set - persists across pawn deaths */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Attributes")
	URTSAttributeSet* AttributeSet;
};


