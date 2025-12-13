// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Items/RTSItemTypes.h"
#include "RTSInventoryUIWidget.generated.h"

class ARTSCharacterBase;
class URTSInventoryComponent;
class URTSInventorySlotWidget;

/**
 * URTSInventorySlotWidget
 * 
 * Widget for a single inventory slot.
 */
UCLASS()
class RTS_API URTSInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSInventorySlotWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	/** Set slot data */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void SetSlotData(int32 SlotIndex, const FRTSItemInstance& Item);

	/** Clear slot */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void ClearSlot();

	/** Get slot index */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 GetSlotIndex() const { return SlotIndex; }

	/** On slot clicked */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSlotClicked, int32, SlotIndex);
	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnSlotClicked OnSlotClicked;

	/** On slot right clicked */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSlotRightClicked, int32, SlotIndex);
	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnSlotRightClicked OnSlotRightClicked;

protected:
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	class UButton* SlotButton;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	class UImage* ItemIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	class UTextBlock* StackCountText;

	UPROPERTY(BlueprintReadOnly, Category = "RTS|Inventory")
	int32 SlotIndex = -1;

	UPROPERTY(BlueprintReadOnly, Category = "RTS|Inventory")
	FRTSItemInstance Item;

	UFUNCTION()
	void OnSlotButtonClicked();

	UFUNCTION()
	void OnSlotButtonRightClicked();
};

/**
 * URTSInventoryUIWidget
 * 
 * Widget for displaying and managing character inventory.
 */
UCLASS()
class RTS_API URTSInventoryUIWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSInventoryUIWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Set the character whose inventory to display */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void SetCharacter(ARTSCharacterBase* InCharacter);

	/** Update inventory display */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void UpdateInventory();

	/** Show/hide inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void SetInventoryVisible(bool bVisible);

	/** Get selected slot index */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 GetSelectedSlot() const { return SelectedSlotIndex; }

protected:
	/** Character this inventory belongs to */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Inventory")
	ARTSCharacterBase* Character;

	/** Inventory component reference */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Inventory")
	URTSInventoryComponent* InventoryComponent;

	/** Inventory grid */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	UUniformGridPanel* InventoryGrid;

	/** Weight text */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	UTextBlock* WeightText;

	/** Value text */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	UTextBlock* ValueText;

	/** Close button */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Inventory")
	UButton* CloseButton;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Slots per row */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Inventory", meta = (ClampMin = "1"))
	int32 SlotsPerRow = 5;

	/** Slot widget class */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Inventory")
	TSubclassOf<URTSInventorySlotWidget> SlotWidgetClass;

	/** Update interval in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Inventory", meta = (ClampMin = "0.1"))
	float UpdateInterval = 0.5f;

	// ============================================
	// EVENTS
	// ============================================

	/** On slot clicked */
	UFUNCTION()
	void OnSlotClicked(int32 SlotIndex);

	/** On slot right clicked */
	UFUNCTION()
	void OnSlotRightClicked(int32 SlotIndex);

	/** On close button clicked */
	UFUNCTION()
	void OnCloseButtonClicked();

private:
	/** Slot widgets */
	UPROPERTY()
	TArray<URTSInventorySlotWidget*> SlotWidgets;

	/** Selected slot index */
	int32 SelectedSlotIndex = -1;

	/** Time since last update */
	float TimeSinceUpdate = 0.0f;

	/** Create slot widgets */
	void CreateSlotWidgets();

	/** Update slot widget */
	void UpdateSlotWidget(int32 SlotIndex);
};

