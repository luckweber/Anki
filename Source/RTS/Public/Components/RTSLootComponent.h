// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Items/RTSItemTypes.h"
#include "RTSLootComponent.generated.h"

class URTSInventoryComponent;
class URTSItemDataAsset;

/**
 * FRTSLootDrop
 * 
 * A generated loot drop.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSLootDrop
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Loot")
	FRTSItemInstance Item;

	UPROPERTY(BlueprintReadOnly, Category = "Loot")
	bool bWasCollected = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLootGenerated, const TArray<FRTSLootDrop>&, Loot);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLootCollected, const FRTSItemInstance&, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAllLootCollected);

/**
 * URTSLootComponent
 * 
 * Component that handles loot generation and collection.
 * Add to enemies, containers, resource nodes, etc.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSLootComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSLootComponent();

	// ============================================
	// LOOT GENERATION
	// ============================================

	/** Generate loot from loot table */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	void GenerateLoot();

	/** Generate loot with luck modifier */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	void GenerateLootWithLuck(float LuckModifier = 1.0f);

	/** Add specific item to loot */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	void AddGuaranteedLoot(URTSItemDataAsset* ItemData, int32 Quantity = 1, ERTSItemQuality Quality = ERTSItemQuality::Standard);

	/** Clear all loot */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	void ClearLoot();

	// ============================================
	// LOOT COLLECTION
	// ============================================

	/** Collect all loot to inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	int32 CollectAllToInventory(URTSInventoryComponent* Inventory);

	/** Collect specific loot item */
	UFUNCTION(BlueprintCallable, Category = "RTS|Loot")
	bool CollectLoot(int32 LootIndex, URTSInventoryComponent* Inventory);

	/** Can collect loot? */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	bool CanCollectLoot(URTSInventoryComponent* Inventory) const;

	// ============================================
	// QUERIES
	// ============================================

	/** Get all loot drops */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	TArray<FRTSLootDrop> GetLoot() const { return LootDrops; }

	/** Get uncollected loot */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	TArray<FRTSLootDrop> GetUncollectedLoot() const;

	/** Has loot? */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	bool HasLoot() const { return LootDrops.Num() > 0; }

	/** Has uncollected loot? */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	bool HasUncollectedLoot() const;

	/** Get total loot value */
	UFUNCTION(BlueprintPure, Category = "RTS|Loot")
	int32 GetTotalLootValue() const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Loot")
	FOnLootGenerated OnLootGenerated;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Loot")
	FOnLootCollected OnLootCollected;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Loot")
	FOnAllLootCollected OnAllLootCollected;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Loot table entries */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot")
	TArray<FRTSLootTableEntry> LootTable;

	/** Guaranteed money drop (Cats) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot", meta = (ClampMin = "0"))
	int32 GuaranteedMoneyMin = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot", meta = (ClampMin = "0"))
	int32 GuaranteedMoneyMax = 0;

	/** Auto-generate loot on owner death? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot")
	bool bAutoGenerateOnDeath = true;

	/** Include equipped items in loot? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot")
	bool bIncludeEquipment = true;

	/** Include inventory items in loot? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Loot")
	bool bIncludeInventory = true;

protected:
	/** Generate random quality between min and max */
	ERTSItemQuality GenerateRandomQuality(ERTSItemQuality Min, ERTSItemQuality Max) const;

	/** Roll for loot drop */
	bool RollForDrop(float DropChance, float LuckModifier = 1.0f) const;

private:
	/** Generated loot */
	UPROPERTY()
	TArray<FRTSLootDrop> LootDrops;
};

