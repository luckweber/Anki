// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RTSHUD.generated.h"

class URTSSelectionUIWidget;
class URTSMinimapWidget;
class URTSInventoryUIWidget;
class URTSHealthBarWidget;
class ARTSCharacterBase;
class ARTSPlayerController;

/**
 * ARTSHUD
 * 
 * Main HUD class for RTS game.
 * Manages all UI widgets and their lifecycle.
 */
UCLASS()
class RTS_API ARTSHUD : public AHUD
{
	GENERATED_BODY()

public:
	ARTSHUD();

	virtual void BeginPlay() override;
	virtual void DrawHUD() override;

	// ============================================
	// WIDGET MANAGEMENT
	// ============================================

	/** Initialize all UI widgets */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void InitializeWidgets();

	/** Show/hide selection UI */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void SetSelectionUIVisible(bool bVisible);

	/** Show/hide minimap */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void SetMinimapVisible(bool bVisible);

	/** Show/hide inventory UI */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void ToggleInventoryUI(ARTSCharacterBase* Character);

	/** Update selection display */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void UpdateSelection(const TArray<ARTSCharacterBase*>& SelectedUnits);

	// ============================================
	// HEALTH BARS
	// ============================================

	/** Create health bar for unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	URTSHealthBarWidget* CreateHealthBar(ARTSCharacterBase* Unit);

	/** Remove health bar for unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void RemoveHealthBar(ARTSCharacterBase* Unit);

	/** Update all health bars */
	UFUNCTION(BlueprintCallable, Category = "RTS|HUD")
	void UpdateHealthBars();

	// ============================================
	// GETTERS
	// ============================================

	/** Get selection UI widget */
	UFUNCTION(BlueprintPure, Category = "RTS|HUD")
	URTSSelectionUIWidget* GetSelectionUI() const { return SelectionUIWidget; }

	/** Get minimap widget */
	UFUNCTION(BlueprintPure, Category = "RTS|HUD")
	URTSMinimapWidget* GetMinimap() const { return MinimapWidget; }

	/** Get inventory UI widget */
	UFUNCTION(BlueprintPure, Category = "RTS|HUD")
	URTSInventoryUIWidget* GetInventoryUI() const { return InventoryUIWidget; }

protected:
	// ============================================
	// WIDGET CLASSES
	// ============================================

	/** Selection UI widget class */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|HUD|Widgets")
	TSubclassOf<URTSSelectionUIWidget> SelectionUIClass;

	/** Minimap widget class */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|HUD|Widgets")
	TSubclassOf<URTSMinimapWidget> MinimapWidgetClass;

	/** Inventory UI widget class */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|HUD|Widgets")
	TSubclassOf<URTSInventoryUIWidget> InventoryUIClass;

	/** Health bar widget class */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|HUD|Widgets")
	TSubclassOf<URTSHealthBarWidget> HealthBarWidgetClass;

	// ============================================
	// WIDGET INSTANCES
	// ============================================

	UPROPERTY(BlueprintReadOnly, Category = "RTS|HUD")
	URTSSelectionUIWidget* SelectionUIWidget;

	UPROPERTY(BlueprintReadOnly, Category = "RTS|HUD")
	URTSMinimapWidget* MinimapWidget;

	UPROPERTY(BlueprintReadOnly, Category = "RTS|HUD")
	URTSInventoryUIWidget* InventoryUIWidget;

	// ============================================
	// HEALTH BARS
	// ============================================

	/** Active health bars */
	UPROPERTY()
	TMap<ARTSCharacterBase*, URTSHealthBarWidget*> HealthBars;

	/** Update interval for health bars */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HUD", meta = (ClampMin = "0.1"))
	float HealthBarUpdateInterval = 0.1f;

private:
	float TimeSinceHealthBarUpdate = 0.0f;
};

