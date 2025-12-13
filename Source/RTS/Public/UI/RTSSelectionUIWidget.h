// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/UniformGridPanel.h"
#include "RTSSelectionUIWidget.generated.h"

class ARTSCharacterBase;
class ARTSPlayerController;
class URTSUnitStatusWidget;

/**
 * URTSSelectionUIWidget
 * 
 * Widget for displaying selected units and their commands.
 * Shows unit info, status, and command buttons.
 */
UCLASS()
class RTS_API URTSSelectionUIWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSSelectionUIWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Update selection display */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void UpdateSelection(const TArray<ARTSCharacterBase*>& SelectedUnits);

	/** Clear selection display */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void ClearSelection();

	/** Show/hide selection panel */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void SetSelectionVisible(bool bVisible);

protected:
	/** Selected units */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Selection")
	TArray<ARTSCharacterBase*> SelectedUnits;

	/** Player controller reference */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Selection")
	ARTSPlayerController* PlayerController;

	// ============================================
	// UI ELEMENTS
	// ============================================

	/** Unit count text */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UTextBlock* UnitCountText;

	/** Unit name text (single selection) */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UTextBlock* UnitNameText;

	/** Unit portrait image */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UImage* UnitPortrait;

	/** Unit status widget */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	URTSUnitStatusWidget* UnitStatusWidget;

	/** Unit grid (for multiple selection) */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UUniformGridPanel* UnitGrid;

	// ============================================
	// COMMAND BUTTONS
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UButton* MoveButton;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UButton* AttackButton;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UButton* StopButton;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UButton* HoldPositionButton;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Selection")
	UButton* PatrolButton;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Max units to show in grid */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection", meta = (ClampMin = "1"))
	int32 MaxGridUnits = 12;

	/** Update interval in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection", meta = (ClampMin = "0.1"))
	float UpdateInterval = 0.2f;

	// ============================================
	// BUTTON HANDLERS
	// ============================================

	UFUNCTION()
	void OnMoveButtonClicked();

	UFUNCTION()
	void OnAttackButtonClicked();

	UFUNCTION()
	void OnStopButtonClicked();

	UFUNCTION()
	void OnHoldPositionButtonClicked();

	UFUNCTION()
	void OnPatrolButtonClicked();

private:
	float TimeSinceUpdate = 0.0f;

	void UpdateSingleSelection(ARTSCharacterBase* Unit);
	void UpdateMultipleSelection(const TArray<ARTSCharacterBase*>& Units);
	void UpdateCommandButtons();
};

