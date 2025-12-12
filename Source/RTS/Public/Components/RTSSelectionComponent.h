// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RTSSelectionComponent.generated.h"

class UDecalComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSelectionChanged, bool, bIsSelected);

/**
 * URTSSelectionComponent
 * 
 * Component that handles selection state and visual feedback for selectable units.
 * Add this to any actor that should be selectable by the player.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSSelectionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSSelectionComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ============================================
	// SELECTION STATE
	// ============================================

	/** Select this unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void Select();

	/** Deselect this unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void Deselect();

	/** Toggle selection state */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void ToggleSelection();

	/** Is this unit currently selected? */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool IsSelected() const { return bIsSelected; }

	/** Set whether this unit can be selected */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void SetSelectable(bool bNewSelectable);

	/** Can this unit be selected? */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool IsSelectable() const { return bIsSelectable; }

	// ============================================
	// OWNERSHIP
	// ============================================

	/** Set the owning player */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void SetOwningPlayer(int32 PlayerID);

	/** Get the owning player ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	int32 GetOwningPlayerID() const { return OwningPlayerID; }

	/** Check if this unit belongs to a specific player */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool BelongsToPlayer(int32 PlayerID) const { return OwningPlayerID == PlayerID; }

	// ============================================
	// EVENTS
	// ============================================

	/** Called when selection state changes */
	UPROPERTY(BlueprintAssignable, Category = "RTS|Selection")
	FOnSelectionChanged OnSelectionChanged;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Material for selection decal */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection|Visual")
	UMaterialInterface* SelectionDecalMaterial;

	/** Size of the selection decal */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection|Visual")
	float SelectionDecalSize = 100.0f;

	/** Color when selected by local player */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection|Visual")
	FLinearColor SelectedColor = FLinearColor::Green;

	/** Color when hovered */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection|Visual")
	FLinearColor HoveredColor = FLinearColor::Yellow;

	// ============================================
	// HOVER
	// ============================================

	/** Set hover state (when mouse is over unit) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void SetHovered(bool bNewHovered);

	/** Is this unit currently hovered? */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool IsHovered() const { return bIsHovered; }

protected:
	/** Create the selection decal */
	virtual void CreateSelectionDecal();

	/** Update the visual state of selection indicators */
	virtual void UpdateSelectionVisuals();

private:
	/** Is this unit selected? */
	bool bIsSelected = false;

	/** Can this unit be selected? */
	bool bIsSelectable = true;

	/** Is mouse hovering over this unit? */
	bool bIsHovered = false;

	/** ID of the player that owns this unit */
	UPROPERTY(Replicated)
	int32 OwningPlayerID = 0;

	/** Selection decal component */
	UPROPERTY()
	UDecalComponent* SelectionDecal;
};

