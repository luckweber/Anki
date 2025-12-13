// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RTSPlayerController.generated.h"

class UNiagaraSystem;
class UInputMappingContext;
class UInputAction;
class ARTSCharacterBase;
class ARTSCameraManager;
class ARTSHUD;

DECLARE_LOG_CATEGORY_EXTERN(LogRTSController, Log, All);

/**
 * ARTSPlayerController
 * 
 * Player controller for RTS-style gameplay.
 * Handles:
 * - Camera control input
 * - Unit selection
 * - Command issuing (move, attack)
 * - UI interaction
 * 
 * In multiplayer, this controller exists on both server and client.
 */
UCLASS()
class RTS_API ARTSPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ARTSPlayerController();

	// ============================================
	// INPUT CONFIGURATION
	// ============================================

	/** Input Mapping Context */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS|Input")
	UInputMappingContext* DefaultMappingContext;

	/** Click/Select action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS|Input")
	UInputAction* SelectAction;

	/** Right-click/Command action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS|Input")
	UInputAction* CommandAction;

	/** FX for click feedback */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS|Input")
	UNiagaraSystem* ClickFX;

	// ============================================
	// SELECTION
	// ============================================

	/** Currently selected units */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Selection")
	TArray<ARTSCharacterBase*> SelectedUnits;

	/** Select a single unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void SelectUnit(ARTSCharacterBase* Unit);

	/** Add unit to selection */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void AddUnitToSelection(ARTSCharacterBase* Unit);

	/** Deselect all units */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void ClearSelection();

	/** Check if a unit is selected */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool IsUnitSelected(ARTSCharacterBase* Unit) const;

	// ============================================
	// COMMANDS
	// ============================================

	/** Issue move command to selected units */
	UFUNCTION(BlueprintCallable, Category = "RTS|Commands")
	void CommandMoveToLocation(FVector Location, bool bQueue = false);

	/** Issue attack command to selected units */
	UFUNCTION(BlueprintCallable, Category = "RTS|Commands")
	void CommandAttackTarget(AActor* Target, bool bQueue = false);

	/** Issue stop command to selected units */
	UFUNCTION(BlueprintCallable, Category = "RTS|Commands")
	void CommandStop();

	// ============================================
	// CAMERA
	// ============================================

	/** Get the RTS camera manager */
	UFUNCTION(BlueprintPure, Category = "RTS|Camera")
	ARTSCameraManager* GetCameraManager() const;

	/** Move camera to focus on selected units */
	UFUNCTION(BlueprintCallable, Category = "RTS|Camera")
	void FocusCameraOnSelection();

	// ============================================
	// HUD
	// ============================================

	/** Get the RTS HUD */
	UFUNCTION(BlueprintPure, Category = "RTS|HUD")
	ARTSHUD* GetRTSHUD() const;

	/** Toggle inventory UI */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void ToggleInventoryUI(ARTSCharacterBase* InCharacter);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;

	// Input handlers
	void OnSelectPressed();
	void OnSelectReleased();
	void OnCommandPressed();

	/** Get hit result under cursor */
	bool GetHitResultAtCursor(FHitResult& OutHit) const;

	/** Server RPC: Move units to location (Kenshi-style: bQueue for Shift+Click) */
	UFUNCTION(Server, Reliable)
	void ServerMoveUnitsToLocation(const TArray<ARTSCharacterBase*>& Units, FVector Location, bool bQueue = false);

	/** Server RPC: Attack target (Kenshi-style: bQueue for Shift+Click) */
	UFUNCTION(Server, Reliable)
	void ServerAttackTarget(const TArray<ARTSCharacterBase*>& Units, AActor* Target, bool bQueue = false);

private:
	/** Time when select was pressed (for drag selection) */
	float SelectPressTime;

	/** Location where select was pressed */
	FVector2D SelectPressLocation;

	/** Is select currently held */
	bool bIsSelectHeld;

	/** Time when last command was issued (to prevent spam) */
	float LastCommandTime;

	/** Minimum time between commands (seconds) */
	static constexpr float MinCommandInterval = 0.1f;

	/** Last command location (to prevent duplicate commands) */
	FVector LastCommandLocation;

	/** Minimum distance for new command (to prevent spam) */
	static constexpr float MinCommandDistance = 50.0f;
};
