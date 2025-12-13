// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Items/RTSItemTypes.h"
#include "RTSInventoryComponent.generated.h"

class URTSItemDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInventoryChanged, int32, SlotIndex, const FRTSItemInstance&, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemAdded, const FRTSItemInstance&, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemRemoved, const FRTSItemInstance&, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryFull);

/**
 * URTSInventoryComponent
 * 
 * Component that provides inventory storage for characters and containers.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSInventoryComponent();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// INVENTORY MANAGEMENT
	// ============================================

	/** Add item to inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool AddItem(const FRTSItemInstance& Item, int32& OutSlotIndex);

	/** Add item from data asset */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool AddItemFromData(URTSItemDataAsset* ItemData, int32 Quantity = 1, ERTSItemQuality Quality = ERTSItemQuality::Standard);

	/** Remove item from slot */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	FRTSItemInstance RemoveItem(int32 SlotIndex, int32 Quantity = 1);

	/** Remove item by ID */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool RemoveItemByID(FName ItemID, int32 Quantity = 1);

	/** Move item between slots */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool MoveItem(int32 FromSlot, int32 ToSlot);

	/** Split stack */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool SplitStack(int32 SlotIndex, int32 SplitAmount);

	/** Merge stacks */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool MergeStacks(int32 FromSlot, int32 ToSlot);

	// ============================================
	// QUERIES
	// ============================================

	/** Get item at slot */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	FRTSItemInstance GetItemAtSlot(int32 SlotIndex) const;

	/** Get all items */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	TArray<FRTSInventorySlot> GetAllSlots() const { return Slots; }

	/** Get items of type */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	TArray<FRTSItemInstance> GetItemsOfType(ERTSItemType ItemType) const;

	/** Has item? */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	bool HasItem(FName ItemID, int32 Quantity = 1) const;

	/** Count items by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 CountItem(FName ItemID) const;

	/** Find item slot */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 FindItemSlot(FName ItemID) const;

	/** Find empty slot */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 FindEmptySlot() const;

	/** Is inventory full? */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	bool IsFull() const;

	/** Get used slot count */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 GetUsedSlotCount() const;

	/** Get total weight */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	float GetTotalWeight() const;

	/** Get total value */
	UFUNCTION(BlueprintPure, Category = "RTS|Inventory")
	int32 GetTotalValue() const;

	// ============================================
	// TRANSFER
	// ============================================

	/** Transfer item to another inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	bool TransferTo(URTSInventoryComponent* OtherInventory, int32 SlotIndex, int32 Quantity = -1);

	/** Transfer all items */
	UFUNCTION(BlueprintCallable, Category = "RTS|Inventory")
	void TransferAllTo(URTSInventoryComponent* OtherInventory);

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnItemAdded OnItemAdded;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnItemRemoved OnItemRemoved;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Inventory")
	FOnInventoryFull OnInventoryFull;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Number of inventory slots */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Inventory", meta = (ClampMin = "1", ClampMax = "100"))
	int32 SlotCount = 20;

	/** Max weight capacity (0 = unlimited) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Inventory", meta = (ClampMin = "0"))
	float MaxWeight = 0.0f;

protected:
	/** Initialize slots */
	void InitializeSlots();

	/** Notify slot changed */
	void NotifySlotChanged(int32 SlotIndex);

	/** Find stackable slot for item */
	int32 FindStackableSlot(const FRTSItemInstance& Item) const;

private:
	/** Inventory slots */
	UPROPERTY(ReplicatedUsing = OnRep_Slots)
	TArray<FRTSInventorySlot> Slots;

	UFUNCTION()
	void OnRep_Slots();
};

