// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSEquipmentComponent.h"
#include "Components/RTSInventoryComponent.h"
#include "Data/RTSItemDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "Components/SkeletalMeshComponent.h"

URTSEquipmentComponent::URTSEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void URTSEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();
	RecalculateStats();
}

void URTSEquipmentComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(URTSEquipmentComponent, MainHand);
	DOREPLIFETIME(URTSEquipmentComponent, OffHand);
	DOREPLIFETIME(URTSEquipmentComponent, Head);
	DOREPLIFETIME(URTSEquipmentComponent, Chest);
	DOREPLIFETIME(URTSEquipmentComponent, Legs);
	DOREPLIFETIME(URTSEquipmentComponent, Boots);
	DOREPLIFETIME(URTSEquipmentComponent, Gloves);
	DOREPLIFETIME(URTSEquipmentComponent, Backpack);
	DOREPLIFETIME(URTSEquipmentComponent, Accessory1);
	DOREPLIFETIME(URTSEquipmentComponent, Accessory2);
}

// ============================================
// EQUIPPING
// ============================================

bool URTSEquipmentComponent::EquipItem(URTSInventoryComponent* Inventory, int32 InventorySlot)
{
	if (!Inventory)
	{
		return false;
	}

	FRTSItemInstance Item = Inventory->GetItemAtSlot(InventorySlot);
	if (!Item.IsValid() || !CanEquipItem(Item))
	{
		return false;
	}

	ERTSEquipmentSlot TargetSlot = Item.ItemData->EquipmentSlot;
	
	// Get current equipment in slot
	FRTSItemInstance CurrentItem = GetEquippedItem(TargetSlot);
	
	// Remove from inventory
	Inventory->RemoveItem(InventorySlot, 1);
	
	// Equip new item
	EquipItemDirect(Item);
	
	// Put old item in inventory
	if (CurrentItem.IsValid())
	{
		int32 OutSlot;
		Inventory->AddItem(CurrentItem, OutSlot);
	}
	
	return true;
}

bool URTSEquipmentComponent::EquipItemDirect(const FRTSItemInstance& Item)
{
	if (!Item.IsValid() || !Item.ItemData || !Item.ItemData->bIsEquippable)
	{
		return false;
	}

	ERTSEquipmentSlot TargetSlot = Item.ItemData->EquipmentSlot;
	FRTSItemInstance* SlotPtr = GetSlotPtr(TargetSlot);
	
	if (!SlotPtr)
	{
		return false;
	}

	FRTSItemInstance OldItem = *SlotPtr;
	*SlotPtr = Item;
	
	NotifyEquipmentChanged(TargetSlot, OldItem);
	RecalculateStats();
	
	// Handle weapon
	if (TargetSlot == ERTSEquipmentSlot::MainHand && Item.ItemData->WeaponType != ERTSWeaponType::None)
	{
		OnWeaponEquipped.Broadcast(Item.ItemData->WeaponType, Item);
	}
	
	return true;
}

bool URTSEquipmentComponent::UnequipToInventory(ERTSEquipmentSlot Slot, URTSInventoryComponent* Inventory)
{
	if (!Inventory)
	{
		return false;
	}

	FRTSItemInstance Item = UnequipSlot(Slot);
	if (!Item.IsValid())
	{
		return false;
	}

	int32 OutSlot;
	return Inventory->AddItem(Item, OutSlot);
}

FRTSItemInstance URTSEquipmentComponent::UnequipSlot(ERTSEquipmentSlot Slot)
{
	FRTSItemInstance* SlotPtr = GetSlotPtr(Slot);
	if (!SlotPtr || !SlotPtr->IsValid())
	{
		return FRTSItemInstance();
	}

	FRTSItemInstance OldItem = *SlotPtr;
	*SlotPtr = FRTSItemInstance();
	
	NotifyEquipmentChanged(Slot, OldItem);
	RecalculateStats();
	
	return OldItem;
}

bool URTSEquipmentComponent::SwapEquipment(ERTSEquipmentSlot SlotA, ERTSEquipmentSlot SlotB)
{
	FRTSItemInstance* PtrA = GetSlotPtr(SlotA);
	FRTSItemInstance* PtrB = GetSlotPtr(SlotB);
	
	if (!PtrA || !PtrB)
	{
		return false;
	}

	FRTSItemInstance Temp = *PtrA;
	*PtrA = *PtrB;
	*PtrB = Temp;
	
	NotifyEquipmentChanged(SlotA, Temp);
	NotifyEquipmentChanged(SlotB, *PtrA);
	RecalculateStats();
	
	return true;
}

// ============================================
// QUERIES
// ============================================

FRTSItemInstance URTSEquipmentComponent::GetEquippedItem(ERTSEquipmentSlot Slot) const
{
	const FRTSItemInstance* SlotPtr = GetSlotPtr(Slot);
	return SlotPtr ? *SlotPtr : FRTSItemInstance();
}

bool URTSEquipmentComponent::IsSlotEmpty(ERTSEquipmentSlot Slot) const
{
	return !GetEquippedItem(Slot).IsValid();
}

bool URTSEquipmentComponent::HasWeaponEquipped() const
{
	return MainHand.IsValid() && MainHand.ItemData && MainHand.ItemData->WeaponType != ERTSWeaponType::None;
}

FRTSItemInstance URTSEquipmentComponent::GetEquippedWeapon() const
{
	return MainHand;
}

ERTSWeaponType URTSEquipmentComponent::GetEquippedWeaponType() const
{
	if (HasWeaponEquipped())
	{
		return MainHand.ItemData->WeaponType;
	}
	return ERTSWeaponType::MartialArts; // Default to unarmed
}

bool URTSEquipmentComponent::CanEquipItem(const FRTSItemInstance& Item) const
{
	if (!Item.IsValid() || !Item.ItemData)
	{
		return false;
	}

	if (!Item.ItemData->bIsEquippable)
	{
		return false;
	}

	// Check if item is broken
	if (Item.IsBroken())
	{
		return false;
	}

	return true;
}

// ============================================
// STATS
// ============================================

FRTSItemStats URTSEquipmentComponent::GetTotalEquipmentStats() const
{
	return CachedTotalStats;
}

float URTSEquipmentComponent::GetTotalCutDamage() const
{
	return CachedTotalStats.CutDamage;
}

float URTSEquipmentComponent::GetTotalBluntDamage() const
{
	return CachedTotalStats.BluntDamage;
}

float URTSEquipmentComponent::GetTotalCutResistance() const
{
	return CachedTotalStats.CutResistance;
}

float URTSEquipmentComponent::GetTotalBluntResistance() const
{
	return CachedTotalStats.BluntResistance;
}

float URTSEquipmentComponent::GetTotalEquipmentWeight() const
{
	return CachedTotalStats.Weight;
}

float URTSEquipmentComponent::GetWeaponRange() const
{
	if (HasWeaponEquipped())
	{
		return MainHand.ItemData->GetStatsForQuality(MainHand.Quality).Range;
	}
	return 150.0f; // Default unarmed range
}

float URTSEquipmentComponent::GetWeaponAttackSpeed() const
{
	if (HasWeaponEquipped())
	{
		return MainHand.ItemData->GetStatsForQuality(MainHand.Quality).AttackSpeed;
	}
	return 1.0f;
}

// ============================================
// DURABILITY
// ============================================

void URTSEquipmentComponent::DamageEquipmentDurability(ERTSEquipmentSlot Slot, float Amount)
{
	FRTSItemInstance* SlotPtr = GetSlotPtr(Slot);
	if (SlotPtr && SlotPtr->IsValid() && SlotPtr->ItemData && SlotPtr->ItemData->bHasDurability)
	{
		SlotPtr->CurrentDurability = FMath::Max(0.0f, SlotPtr->CurrentDurability - Amount);
	}
}

void URTSEquipmentComponent::DamageWeaponDurability(float Amount)
{
	DamageEquipmentDurability(ERTSEquipmentSlot::MainHand, Amount);
}

void URTSEquipmentComponent::RepairEquipment(ERTSEquipmentSlot Slot, float Amount)
{
	FRTSItemInstance* SlotPtr = GetSlotPtr(Slot);
	if (SlotPtr && SlotPtr->IsValid())
	{
		SlotPtr->CurrentDurability = FMath::Min(SlotPtr->MaxDurability, SlotPtr->CurrentDurability + Amount);
	}
}

// ============================================
// VISUAL
// ============================================

void URTSEquipmentComponent::AttachEquipmentMesh(ERTSEquipmentSlot Slot)
{
	// Implementation would attach mesh to character skeleton
	// Requires character reference and socket names
}

void URTSEquipmentComponent::DetachEquipmentMesh(ERTSEquipmentSlot Slot)
{
	// Implementation would detach mesh from character
}

// ============================================
// INTERNAL
// ============================================

FRTSItemInstance* URTSEquipmentComponent::GetSlotPtr(ERTSEquipmentSlot Slot)
{
	switch (Slot)
	{
		case ERTSEquipmentSlot::MainHand:   return &MainHand;
		case ERTSEquipmentSlot::OffHand:    return &OffHand;
		case ERTSEquipmentSlot::Head:       return &Head;
		case ERTSEquipmentSlot::Chest:      return &Chest;
		case ERTSEquipmentSlot::Legs:       return &Legs;
		case ERTSEquipmentSlot::Boots:      return &Boots;
		case ERTSEquipmentSlot::Gloves:     return &Gloves;
		case ERTSEquipmentSlot::Backpack:   return &Backpack;
		case ERTSEquipmentSlot::Accessory1: return &Accessory1;
		case ERTSEquipmentSlot::Accessory2: return &Accessory2;
		default: return nullptr;
	}
}

const FRTSItemInstance* URTSEquipmentComponent::GetSlotPtr(ERTSEquipmentSlot Slot) const
{
	return const_cast<URTSEquipmentComponent*>(this)->GetSlotPtr(Slot);
}

void URTSEquipmentComponent::RecalculateStats()
{
	CachedTotalStats = FRTSItemStats();

	auto AddStats = [this](const FRTSItemInstance& Item)
	{
		if (Item.IsValid() && Item.ItemData)
		{
			FRTSItemStats Stats = Item.ItemData->GetStatsForQuality(Item.Quality);
			
			// Apply durability modifier
			float DurabilityMod = Item.IsBroken() ? 0.0f : FMath::Lerp(0.5f, 1.0f, Item.GetDurabilityPercent());
			
			CachedTotalStats.CutDamage += Stats.CutDamage * DurabilityMod;
			CachedTotalStats.BluntDamage += Stats.BluntDamage * DurabilityMod;
			CachedTotalStats.CutResistance += Stats.CutResistance * DurabilityMod;
			CachedTotalStats.BluntResistance += Stats.BluntResistance * DurabilityMod;
			CachedTotalStats.AttackBonus += Stats.AttackBonus * DurabilityMod;
			CachedTotalStats.DefenseBonus += Stats.DefenseBonus * DurabilityMod;
			CachedTotalStats.DodgeBonus += Stats.DodgeBonus * DurabilityMod;
			CachedTotalStats.StrengthBonus += Stats.StrengthBonus;
			CachedTotalStats.DexterityBonus += Stats.DexterityBonus;
			CachedTotalStats.ToughnessBonus += Stats.ToughnessBonus;
			CachedTotalStats.AthleticsBonus += Stats.AthleticsBonus;
			CachedTotalStats.Weight += Stats.Weight;
		}
	};

	AddStats(MainHand);
	AddStats(OffHand);
	AddStats(Head);
	AddStats(Chest);
	AddStats(Legs);
	AddStats(Boots);
	AddStats(Gloves);
	AddStats(Backpack);
	AddStats(Accessory1);
	AddStats(Accessory2);

	OnEquipmentStatsChanged.Broadcast();
}

void URTSEquipmentComponent::NotifyEquipmentChanged(ERTSEquipmentSlot Slot, const FRTSItemInstance& OldItem)
{
	OnEquipmentChanged.Broadcast(Slot, OldItem, GetEquippedItem(Slot));
}

void URTSEquipmentComponent::OnRep_Equipment()
{
	RecalculateStats();
}

