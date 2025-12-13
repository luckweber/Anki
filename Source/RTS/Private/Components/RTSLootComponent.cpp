// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSLootComponent.h"
#include "Components/RTSInventoryComponent.h"
#include "Components/RTSEquipmentComponent.h"
#include "Data/RTSItemDataAsset.h"

URTSLootComponent::URTSLootComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// ============================================
// LOOT GENERATION
// ============================================

void URTSLootComponent::GenerateLoot()
{
	GenerateLootWithLuck(1.0f);
}

void URTSLootComponent::GenerateLootWithLuck(float LuckModifier)
{
	LootDrops.Empty();

	// Generate from loot table
	for (const FRTSLootTableEntry& Entry : LootTable)
	{
		if (!Entry.ItemData.IsNull() && RollForDrop(Entry.DropChance, LuckModifier))
		{
			URTSItemDataAsset* ItemData = Entry.ItemData.LoadSynchronous();
			if (ItemData)
			{
				// Random quantity
				int32 Quantity = FMath::RandRange(Entry.MinQuantity, Entry.MaxQuantity);
				
				// Random quality
				ERTSItemQuality Quality = GenerateRandomQuality(Entry.MinQuality, Entry.MaxQuality);
				
				FRTSLootDrop Drop;
				Drop.Item = ItemData->CreateInstance(Quality, Quantity);
				Drop.bWasCollected = false;
				
				LootDrops.Add(Drop);
			}
		}
	}

	// Add guaranteed money
	if (GuaranteedMoneyMin > 0 || GuaranteedMoneyMax > 0)
	{
		int32 MoneyAmount = FMath::RandRange(GuaranteedMoneyMin, GuaranteedMoneyMax);
		if (MoneyAmount > 0)
		{
			// TODO: Create money item instance
			// For now, money would be handled differently
		}
	}

	// Include equipment from owner
	if (bIncludeEquipment)
	{
		URTSEquipmentComponent* Equipment = GetOwner()->FindComponentByClass<URTSEquipmentComponent>();
		if (Equipment)
		{
			// Add equipped items
			auto AddEquipment = [this](const FRTSItemInstance& Item)
			{
				if (Item.IsValid())
				{
					FRTSLootDrop Drop;
					Drop.Item = Item;
					Drop.bWasCollected = false;
					LootDrops.Add(Drop);
				}
			};

			AddEquipment(Equipment->GetEquippedItem(ERTSEquipmentSlot::MainHand));
			AddEquipment(Equipment->GetEquippedItem(ERTSEquipmentSlot::Head));
			AddEquipment(Equipment->GetEquippedItem(ERTSEquipmentSlot::Chest));
			AddEquipment(Equipment->GetEquippedItem(ERTSEquipmentSlot::Legs));
			AddEquipment(Equipment->GetEquippedItem(ERTSEquipmentSlot::Boots));
		}
	}

	// Include inventory from owner
	if (bIncludeInventory)
	{
		URTSInventoryComponent* Inventory = GetOwner()->FindComponentByClass<URTSInventoryComponent>();
		if (Inventory)
		{
			for (const FRTSInventorySlot& Slot : Inventory->GetAllSlots())
			{
				if (Slot.HasItem())
				{
					FRTSLootDrop Drop;
					Drop.Item = Slot.Item;
					Drop.bWasCollected = false;
					LootDrops.Add(Drop);
				}
			}
		}
	}

	if (LootDrops.Num() > 0)
	{
		OnLootGenerated.Broadcast(LootDrops);
	}
}

void URTSLootComponent::AddGuaranteedLoot(URTSItemDataAsset* ItemData, int32 Quantity, ERTSItemQuality Quality)
{
	if (!ItemData)
	{
		return;
	}

	FRTSLootDrop Drop;
	Drop.Item = ItemData->CreateInstance(Quality, Quantity);
	Drop.bWasCollected = false;
	
	LootDrops.Add(Drop);
}

void URTSLootComponent::ClearLoot()
{
	LootDrops.Empty();
}

// ============================================
// LOOT COLLECTION
// ============================================

int32 URTSLootComponent::CollectAllToInventory(URTSInventoryComponent* Inventory)
{
	if (!Inventory)
	{
		return 0;
	}

	int32 CollectedCount = 0;
	
	for (int32 i = 0; i < LootDrops.Num(); i++)
	{
		if (!LootDrops[i].bWasCollected)
		{
			if (CollectLoot(i, Inventory))
			{
				CollectedCount++;
			}
		}
	}

	// Check if all loot collected
	if (!HasUncollectedLoot())
	{
		OnAllLootCollected.Broadcast();
	}

	return CollectedCount;
}

bool URTSLootComponent::CollectLoot(int32 LootIndex, URTSInventoryComponent* Inventory)
{
	if (!Inventory || !LootDrops.IsValidIndex(LootIndex))
	{
		return false;
	}

	FRTSLootDrop& Drop = LootDrops[LootIndex];
	if (Drop.bWasCollected || !Drop.Item.IsValid())
	{
		return false;
	}

	int32 OutSlot;
	if (Inventory->AddItem(Drop.Item, OutSlot))
	{
		Drop.bWasCollected = true;
		OnLootCollected.Broadcast(Drop.Item);
		return true;
	}

	return false;
}

bool URTSLootComponent::CanCollectLoot(URTSInventoryComponent* Inventory) const
{
	return Inventory && !Inventory->IsFull() && HasUncollectedLoot();
}

// ============================================
// QUERIES
// ============================================

TArray<FRTSLootDrop> URTSLootComponent::GetUncollectedLoot() const
{
	TArray<FRTSLootDrop> Result;
	for (const FRTSLootDrop& Drop : LootDrops)
	{
		if (!Drop.bWasCollected)
		{
			Result.Add(Drop);
		}
	}
	return Result;
}

bool URTSLootComponent::HasUncollectedLoot() const
{
	for (const FRTSLootDrop& Drop : LootDrops)
	{
		if (!Drop.bWasCollected)
		{
			return true;
		}
	}
	return false;
}

int32 URTSLootComponent::GetTotalLootValue() const
{
	int32 TotalValue = 0;
	for (const FRTSLootDrop& Drop : LootDrops)
	{
		if (!Drop.bWasCollected && Drop.Item.IsValid() && Drop.Item.ItemData)
		{
			TotalValue += Drop.Item.ItemData->GetValueForInstance(Drop.Item);
		}
	}
	return TotalValue;
}

// ============================================
// INTERNAL
// ============================================

ERTSItemQuality URTSLootComponent::GenerateRandomQuality(ERTSItemQuality Min, ERTSItemQuality Max) const
{
	int32 MinVal = static_cast<int32>(Min);
	int32 MaxVal = static_cast<int32>(Max);
	
	// Weighted random - lower qualities more common
	int32 Roll = FMath::RandRange(0, 100);
	int32 QualityRange = MaxVal - MinVal;
	
	// Bias towards lower qualities
	float BiasedRoll = FMath::Pow(Roll / 100.0f, 1.5f); // Higher power = more bias towards low
	int32 QualityIndex = MinVal + FMath::FloorToInt(BiasedRoll * (QualityRange + 1));
	
	return static_cast<ERTSItemQuality>(FMath::Clamp(QualityIndex, MinVal, MaxVal));
}

bool URTSLootComponent::RollForDrop(float DropChance, float LuckModifier) const
{
	float ModifiedChance = FMath::Clamp(DropChance * LuckModifier, 0.0f, 1.0f);
	return FMath::FRand() < ModifiedChance;
}

