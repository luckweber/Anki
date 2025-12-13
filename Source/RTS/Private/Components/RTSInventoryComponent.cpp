// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSInventoryComponent.h"
#include "Data/RTSItemDataAsset.h"
#include "Net/UnrealNetwork.h"

URTSInventoryComponent::URTSInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void URTSInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeSlots();
}

void URTSInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(URTSInventoryComponent, Slots);
}

void URTSInventoryComponent::InitializeSlots()
{
	Slots.SetNum(SlotCount);
	for (int32 i = 0; i < SlotCount; i++)
	{
		Slots[i].SlotIndex = i;
	}
}

// ============================================
// INVENTORY MANAGEMENT
// ============================================

bool URTSInventoryComponent::AddItem(const FRTSItemInstance& Item, int32& OutSlotIndex)
{
	if (!Item.IsValid())
	{
		return false;
	}

	// Check weight
	if (MaxWeight > 0.0f && Item.ItemData)
	{
		float ItemWeight = Item.ItemData->Weight * Item.StackCount;
		if (GetTotalWeight() + ItemWeight > MaxWeight)
		{
			OnInventoryFull.Broadcast();
			return false;
		}
	}

	// Try to stack with existing item
	if (Item.ItemData && Item.ItemData->bIsStackable)
	{
		int32 StackSlot = FindStackableSlot(Item);
		if (StackSlot != INDEX_NONE)
		{
			FRTSInventorySlot& Slot = Slots[StackSlot];
			int32 SpaceAvailable = Item.ItemData->MaxStackSize - Slot.Item.StackCount;
			int32 ToAdd = FMath::Min(Item.StackCount, SpaceAvailable);
			
			Slot.Item.StackCount += ToAdd;
			NotifySlotChanged(StackSlot);
			
			OutSlotIndex = StackSlot;
			OnItemAdded.Broadcast(Item);
			
			// If couldn't fit all, try to add remainder
			if (ToAdd < Item.StackCount)
			{
				FRTSItemInstance Remainder = Item;
				Remainder.StackCount = Item.StackCount - ToAdd;
				int32 RemainderSlot;
				return AddItem(Remainder, RemainderSlot);
			}
			
			return true;
		}
	}

	// Find empty slot
	int32 EmptySlot = FindEmptySlot();
	if (EmptySlot == INDEX_NONE)
	{
		OnInventoryFull.Broadcast();
		return false;
	}

	Slots[EmptySlot].Item = Item;
	NotifySlotChanged(EmptySlot);
	
	OutSlotIndex = EmptySlot;
	OnItemAdded.Broadcast(Item);
	
	return true;
}

bool URTSInventoryComponent::AddItemFromData(URTSItemDataAsset* ItemData, int32 Quantity, ERTSItemQuality Quality)
{
	if (!ItemData)
	{
		return false;
	}

	FRTSItemInstance Instance = ItemData->CreateInstance(Quality, Quantity);
	int32 SlotIndex;
	return AddItem(Instance, SlotIndex);
}

FRTSItemInstance URTSInventoryComponent::RemoveItem(int32 SlotIndex, int32 Quantity)
{
	if (!Slots.IsValidIndex(SlotIndex) || Slots[SlotIndex].IsEmpty())
	{
		return FRTSItemInstance();
	}

	FRTSInventorySlot& Slot = Slots[SlotIndex];
	FRTSItemInstance RemovedItem = Slot.Item;

	if (Quantity <= 0 || Quantity >= Slot.Item.StackCount)
	{
		// Remove entire stack
		Slot.Item = FRTSItemInstance();
	}
	else
	{
		// Remove partial stack
		RemovedItem.StackCount = Quantity;
		Slot.Item.StackCount -= Quantity;
	}

	NotifySlotChanged(SlotIndex);
	OnItemRemoved.Broadcast(RemovedItem);
	
	return RemovedItem;
}

bool URTSInventoryComponent::RemoveItemByID(FName ItemID, int32 Quantity)
{
	int32 RemainingToRemove = Quantity;

	for (int32 i = 0; i < Slots.Num() && RemainingToRemove > 0; i++)
	{
		if (Slots[i].HasItem() && Slots[i].Item.ItemID == ItemID)
		{
			int32 ToRemove = FMath::Min(Slots[i].Item.StackCount, RemainingToRemove);
			RemoveItem(i, ToRemove);
			RemainingToRemove -= ToRemove;
		}
	}

	return RemainingToRemove == 0;
}

bool URTSInventoryComponent::MoveItem(int32 FromSlot, int32 ToSlot)
{
	if (!Slots.IsValidIndex(FromSlot) || !Slots.IsValidIndex(ToSlot))
	{
		return false;
	}

	if (FromSlot == ToSlot)
	{
		return true;
	}

	if (Slots[ToSlot].bIsLocked)
	{
		return false;
	}

	// Swap items
	FRTSItemInstance Temp = Slots[ToSlot].Item;
	Slots[ToSlot].Item = Slots[FromSlot].Item;
	Slots[FromSlot].Item = Temp;

	NotifySlotChanged(FromSlot);
	NotifySlotChanged(ToSlot);

	return true;
}

bool URTSInventoryComponent::SplitStack(int32 SlotIndex, int32 SplitAmount)
{
	if (!Slots.IsValidIndex(SlotIndex) || Slots[SlotIndex].IsEmpty())
	{
		return false;
	}

	FRTSItemInstance& Item = Slots[SlotIndex].Item;
	if (Item.StackCount <= SplitAmount || SplitAmount <= 0)
	{
		return false;
	}

	int32 EmptySlot = FindEmptySlot();
	if (EmptySlot == INDEX_NONE)
	{
		return false;
	}

	// Create split stack
	FRTSItemInstance SplitItem = Item;
	SplitItem.StackCount = SplitAmount;
	Item.StackCount -= SplitAmount;

	Slots[EmptySlot].Item = SplitItem;

	NotifySlotChanged(SlotIndex);
	NotifySlotChanged(EmptySlot);

	return true;
}

bool URTSInventoryComponent::MergeStacks(int32 FromSlot, int32 ToSlot)
{
	if (!Slots.IsValidIndex(FromSlot) || !Slots.IsValidIndex(ToSlot))
	{
		return false;
	}

	if (Slots[FromSlot].IsEmpty() || Slots[ToSlot].IsEmpty())
	{
		return false;
	}

	FRTSItemInstance& FromItem = Slots[FromSlot].Item;
	FRTSItemInstance& ToItem = Slots[ToSlot].Item;

	// Must be same item type
	if (FromItem.ItemID != ToItem.ItemID || FromItem.Quality != ToItem.Quality)
	{
		return false;
	}

	// Must be stackable
	if (!FromItem.ItemData || !FromItem.ItemData->bIsStackable)
	{
		return false;
	}

	int32 SpaceAvailable = FromItem.ItemData->MaxStackSize - ToItem.StackCount;
	int32 ToTransfer = FMath::Min(FromItem.StackCount, SpaceAvailable);

	if (ToTransfer <= 0)
	{
		return false;
	}

	ToItem.StackCount += ToTransfer;
	FromItem.StackCount -= ToTransfer;

	if (FromItem.StackCount <= 0)
	{
		Slots[FromSlot].Item = FRTSItemInstance();
	}

	NotifySlotChanged(FromSlot);
	NotifySlotChanged(ToSlot);

	return true;
}

// ============================================
// QUERIES
// ============================================

FRTSItemInstance URTSInventoryComponent::GetItemAtSlot(int32 SlotIndex) const
{
	if (Slots.IsValidIndex(SlotIndex))
	{
		return Slots[SlotIndex].Item;
	}
	return FRTSItemInstance();
}

TArray<FRTSItemInstance> URTSInventoryComponent::GetItemsOfType(ERTSItemType ItemType) const
{
	TArray<FRTSItemInstance> Result;
	for (const FRTSInventorySlot& Slot : Slots)
	{
		if (Slot.HasItem() && Slot.Item.ItemData && Slot.Item.ItemData->ItemType == ItemType)
		{
			Result.Add(Slot.Item);
		}
	}
	return Result;
}

bool URTSInventoryComponent::HasItem(FName ItemID, int32 Quantity) const
{
	return CountItem(ItemID) >= Quantity;
}

int32 URTSInventoryComponent::CountItem(FName ItemID) const
{
	int32 Count = 0;
	for (const FRTSInventorySlot& Slot : Slots)
	{
		if (Slot.HasItem() && Slot.Item.ItemID == ItemID)
		{
			Count += Slot.Item.StackCount;
		}
	}
	return Count;
}

int32 URTSInventoryComponent::FindItemSlot(FName ItemID) const
{
	for (int32 i = 0; i < Slots.Num(); i++)
	{
		if (Slots[i].HasItem() && Slots[i].Item.ItemID == ItemID)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

int32 URTSInventoryComponent::FindEmptySlot() const
{
	for (int32 i = 0; i < Slots.Num(); i++)
	{
		if (Slots[i].IsEmpty() && !Slots[i].bIsLocked)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

bool URTSInventoryComponent::IsFull() const
{
	return FindEmptySlot() == INDEX_NONE;
}

int32 URTSInventoryComponent::GetUsedSlotCount() const
{
	int32 Count = 0;
	for (const FRTSInventorySlot& Slot : Slots)
	{
		if (Slot.HasItem())
		{
			Count++;
		}
	}
	return Count;
}

float URTSInventoryComponent::GetTotalWeight() const
{
	float Total = 0.0f;
	for (const FRTSInventorySlot& Slot : Slots)
	{
		if (Slot.HasItem() && Slot.Item.ItemData)
		{
			Total += Slot.Item.ItemData->Weight * Slot.Item.StackCount;
		}
	}
	return Total;
}

int32 URTSInventoryComponent::GetTotalValue() const
{
	int32 Total = 0;
	for (const FRTSInventorySlot& Slot : Slots)
	{
		if (Slot.HasItem() && Slot.Item.ItemData)
		{
			Total += Slot.Item.ItemData->GetValueForInstance(Slot.Item);
		}
	}
	return Total;
}

// ============================================
// TRANSFER
// ============================================

bool URTSInventoryComponent::TransferTo(URTSInventoryComponent* OtherInventory, int32 SlotIndex, int32 Quantity)
{
	if (!OtherInventory || !Slots.IsValidIndex(SlotIndex) || Slots[SlotIndex].IsEmpty())
	{
		return false;
	}

	FRTSItemInstance Item = Slots[SlotIndex].Item;
	if (Quantity > 0 && Quantity < Item.StackCount)
	{
		Item.StackCount = Quantity;
	}

	int32 OutSlot;
	if (OtherInventory->AddItem(Item, OutSlot))
	{
		RemoveItem(SlotIndex, Item.StackCount);
		return true;
	}

	return false;
}

void URTSInventoryComponent::TransferAllTo(URTSInventoryComponent* OtherInventory)
{
	if (!OtherInventory)
	{
		return;
	}

	for (int32 i = 0; i < Slots.Num(); i++)
	{
		if (Slots[i].HasItem())
		{
			TransferTo(OtherInventory, i, -1);
		}
	}
}

// ============================================
// INTERNAL
// ============================================

void URTSInventoryComponent::NotifySlotChanged(int32 SlotIndex)
{
	if (Slots.IsValidIndex(SlotIndex))
	{
		OnInventoryChanged.Broadcast(SlotIndex, Slots[SlotIndex].Item);
	}
}

int32 URTSInventoryComponent::FindStackableSlot(const FRTSItemInstance& Item) const
{
	if (!Item.ItemData || !Item.ItemData->bIsStackable)
	{
		return INDEX_NONE;
	}

	for (int32 i = 0; i < Slots.Num(); i++)
	{
		const FRTSInventorySlot& Slot = Slots[i];
		if (Slot.HasItem() && 
			Slot.Item.ItemID == Item.ItemID && 
			Slot.Item.Quality == Item.Quality &&
			Slot.Item.StackCount < Item.ItemData->MaxStackSize)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void URTSInventoryComponent::OnRep_Slots()
{
	// Notify UI of changes
	for (int32 i = 0; i < Slots.Num(); i++)
	{
		OnInventoryChanged.Broadcast(i, Slots[i].Item);
	}
}

