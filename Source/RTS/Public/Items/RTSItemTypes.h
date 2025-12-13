// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "RTSItemTypes.generated.h"

class URTSItemDataAsset;

/**
 * ERTSItemType
 * 
 * Categories of items.
 */
UENUM(BlueprintType)
enum class ERTSItemType : uint8
{
	None            UMETA(DisplayName = "None"),
	
	// Equipment
	Weapon          UMETA(DisplayName = "Weapon"),
	Armor           UMETA(DisplayName = "Armor"),
	Accessory       UMETA(DisplayName = "Accessory"),
	
	// Consumables
	Food            UMETA(DisplayName = "Food"),
	Medicine        UMETA(DisplayName = "Medicine"),
	
	// Resources
	Material        UMETA(DisplayName = "Material"),
	Currency        UMETA(DisplayName = "Currency"),
	
	// Misc
	Quest           UMETA(DisplayName = "Quest Item"),
	Junk            UMETA(DisplayName = "Junk")
};

/**
 * ERTSWeaponType
 * 
 * Types of weapons (Kenshi-style).
 */
UENUM(BlueprintType)
enum class ERTSWeaponType : uint8
{
	None            UMETA(DisplayName = "None"),
	Katana          UMETA(DisplayName = "Katana"),
	Sabre           UMETA(DisplayName = "Sabre"),
	Hacker          UMETA(DisplayName = "Hacker"),
	HeavyWeapon     UMETA(DisplayName = "Heavy Weapon"),
	Blunt           UMETA(DisplayName = "Blunt"),
	Polearm         UMETA(DisplayName = "Polearm"),
	Crossbow        UMETA(DisplayName = "Crossbow"),
	MartialArts     UMETA(DisplayName = "Martial Arts")
};

/**
 * ERTSArmorSlot
 * 
 * Slots where armor can be equipped.
 */
UENUM(BlueprintType)
enum class ERTSArmorSlot : uint8
{
	None            UMETA(DisplayName = "None"),
	Head            UMETA(DisplayName = "Head"),
	Chest           UMETA(DisplayName = "Chest"),
	Legs            UMETA(DisplayName = "Legs"),
	Boots           UMETA(DisplayName = "Boots"),
	Gloves          UMETA(DisplayName = "Gloves"),
	Backpack        UMETA(DisplayName = "Backpack")
};

/**
 * ERTSEquipmentSlot
 * 
 * All equipment slots.
 */
UENUM(BlueprintType)
enum class ERTSEquipmentSlot : uint8
{
	None            UMETA(DisplayName = "None"),
	MainHand        UMETA(DisplayName = "Main Hand"),
	OffHand         UMETA(DisplayName = "Off Hand"),
	Head            UMETA(DisplayName = "Head"),
	Chest           UMETA(DisplayName = "Chest"),
	Legs            UMETA(DisplayName = "Legs"),
	Boots           UMETA(DisplayName = "Boots"),
	Gloves          UMETA(DisplayName = "Gloves"),
	Backpack        UMETA(DisplayName = "Backpack"),
	Accessory1      UMETA(DisplayName = "Accessory 1"),
	Accessory2      UMETA(DisplayName = "Accessory 2")
};

/**
 * ERTSItemQuality
 * 
 * Quality tier of items (affects stats).
 */
UENUM(BlueprintType)
enum class ERTSItemQuality : uint8
{
	Ruined          UMETA(DisplayName = "Ruined"),       // 0.5x stats
	Poor            UMETA(DisplayName = "Poor"),         // 0.75x stats
	Standard        UMETA(DisplayName = "Standard"),     // 1.0x stats
	Good            UMETA(DisplayName = "Good"),         // 1.25x stats
	Excellent       UMETA(DisplayName = "Excellent"),    // 1.5x stats
	Masterwork      UMETA(DisplayName = "Masterwork"),   // 1.75x stats
	Legendary       UMETA(DisplayName = "Legendary")     // 2.0x stats
};

/**
 * FRTSItemStats
 * 
 * Stats provided by an item.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSItemStats
{
	GENERATED_BODY()

	FRTSItemStats()
		: CutDamage(0.0f)
		, BluntDamage(0.0f)
		, CutResistance(0.0f)
		, BluntResistance(0.0f)
		, AttackBonus(0.0f)
		, DefenseBonus(0.0f)
		, DodgeBonus(0.0f)
		, StrengthBonus(0.0f)
		, DexterityBonus(0.0f)
		, ToughnessBonus(0.0f)
		, AthleticsBonus(0.0f)
		, AttackSpeed(1.0f)
		, Range(200.0f)
		, Weight(1.0f)
	{
	}

	// Damage (weapons)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (ClampMin = "0"))
	float CutDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (ClampMin = "0"))
	float BluntDamage;

	// Resistance (armor)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defense", meta = (ClampMin = "0", ClampMax = "100"))
	float CutResistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defense", meta = (ClampMin = "0", ClampMax = "100"))
	float BluntResistance;

	// Combat bonuses
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DefenseBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DodgeBonus;

	// Stat bonuses
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float StrengthBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float DexterityBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float ToughnessBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AthleticsBonus;

	// Weapon specific
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (ClampMin = "0.1"))
	float AttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (ClampMin = "0"))
	float Range;

	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "General", meta = (ClampMin = "0"))
	float Weight;

	/** Apply quality multiplier to stats */
	FRTSItemStats ApplyQuality(ERTSItemQuality Quality) const;

	/** Get quality multiplier */
	static float GetQualityMultiplier(ERTSItemQuality Quality);
};

/**
 * FRTSItemInstance
 * 
 * A specific instance of an item with quality, durability, etc.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSItemInstance
{
	GENERATED_BODY()

	FRTSItemInstance()
		: ItemID(NAME_None)
		, ItemData(nullptr)
		, Quality(ERTSItemQuality::Standard)
		, StackCount(1)
		, CurrentDurability(100.0f)
		, MaxDurability(100.0f)
	{
	}

	/** Unique item ID */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FName ItemID;

	/** Reference to item data asset */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	URTSItemDataAsset* ItemData;

	/** Item quality */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	ERTSItemQuality Quality;

	/** Stack count (for stackable items) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = "1"))
	int32 StackCount;

	/** Current durability */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = "0"))
	float CurrentDurability;

	/** Max durability */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = "1"))
	float MaxDurability;

	/** Custom name (for named items) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FString CustomName;

	bool IsValid() const { return !ItemID.IsNone() && ItemData != nullptr; }
	bool IsBroken() const { return CurrentDurability <= 0.0f; }
	float GetDurabilityPercent() const { return MaxDurability > 0 ? CurrentDurability / MaxDurability : 0.0f; }
};

/**
 * FRTSInventorySlot
 * 
 * A slot in an inventory grid.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSInventorySlot
{
	GENERATED_BODY()

	FRTSInventorySlot()
		: SlotIndex(0)
		, bIsLocked(false)
	{
	}

	/** Item in this slot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slot")
	FRTSItemInstance Item;

	/** Slot index in inventory */
	UPROPERTY(BlueprintReadOnly, Category = "Slot")
	int32 SlotIndex;

	/** Is this slot locked? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slot")
	bool bIsLocked;

	bool IsEmpty() const { return !Item.IsValid(); }
	bool HasItem() const { return Item.IsValid(); }
};

/**
 * FRTSLootTableEntry
 * 
 * Entry in a loot table.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSLootTableEntry
{
	GENERATED_BODY()

	FRTSLootTableEntry()
		: DropChance(1.0f)
		, MinQuantity(1)
		, MaxQuantity(1)
		, MinQuality(ERTSItemQuality::Poor)
		, MaxQuality(ERTSItemQuality::Excellent)
	{
	}

	/** Item to drop */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	TSoftObjectPtr<URTSItemDataAsset> ItemData;

	/** Chance to drop (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot", meta = (ClampMin = "0", ClampMax = "1"))
	float DropChance;

	/** Min quantity */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot", meta = (ClampMin = "1"))
	int32 MinQuantity;

	/** Max quantity */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot", meta = (ClampMin = "1"))
	int32 MaxQuantity;

	/** Minimum quality */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	ERTSItemQuality MinQuality;

	/** Maximum quality */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	ERTSItemQuality MaxQuality;
};

