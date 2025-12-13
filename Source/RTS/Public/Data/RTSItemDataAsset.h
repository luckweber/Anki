// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Items/RTSItemTypes.h"
#include "GameplayTagContainer.h"
#include "RTSItemDataAsset.generated.h"

class UGameplayEffect;
class UStaticMesh;
class USkeletalMesh;

/**
 * URTSItemDataAsset
 * 
 * Data Asset defining an item type.
 */
UCLASS(BlueprintType)
class RTS_API URTSItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSItemDataAsset();

	// ============================================
	// IDENTITY
	// ============================================

	/** Unique item ID */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Identity")
	FName ItemID;

	/** Display name */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Identity")
	FText DisplayName;

	/** Description */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Identity", meta = (MultiLine = true))
	FText Description;

	/** Item category */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Identity")
	ERTSItemType ItemType = ERTSItemType::None;

	/** Gameplay tags */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Identity")
	FGameplayTagContainer ItemTags;

	// ============================================
	// VISUAL
	// ============================================

	/** Inventory icon */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	TSoftObjectPtr<UTexture2D> Icon;

	/** World mesh (when dropped) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	TSoftObjectPtr<UStaticMesh> WorldMesh;

	/** Equipment mesh (when equipped) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	TSoftObjectPtr<USkeletalMesh> EquipmentMesh;

	/** Socket name for attachment */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	FName AttachSocketName;

	// ============================================
	// EQUIPMENT
	// ============================================

	/** Can this item be equipped? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Equipment")
	bool bIsEquippable = false;

	/** Equipment slot */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Equipment", meta = (EditCondition = "bIsEquippable"))
	ERTSEquipmentSlot EquipmentSlot = ERTSEquipmentSlot::None;

	/** Weapon type (if weapon) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Equipment", meta = (EditCondition = "bIsEquippable"))
	ERTSWeaponType WeaponType = ERTSWeaponType::None;

	/** Base item stats */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Equipment", meta = (EditCondition = "bIsEquippable"))
	FRTSItemStats BaseStats;

	/** Required strength to use effectively */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Equipment", meta = (EditCondition = "bIsEquippable", ClampMin = "0", ClampMax = "100"))
	int32 RequiredStrength = 0;

	// ============================================
	// CONSUMABLE
	// ============================================

	/** Is this consumable? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Consumable")
	bool bIsConsumable = false;

	/** Effect to apply when consumed */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Consumable", meta = (EditCondition = "bIsConsumable"))
	TSubclassOf<UGameplayEffect> ConsumeEffect;

	/** Hunger restored (for food) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Consumable", meta = (EditCondition = "bIsConsumable", ClampMin = "0"))
	float HungerRestored = 0.0f;

	// ============================================
	// STACKING
	// ============================================

	/** Can stack in inventory? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Stacking")
	bool bIsStackable = false;

	/** Max stack size */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Stacking", meta = (EditCondition = "bIsStackable", ClampMin = "1"))
	int32 MaxStackSize = 1;

	// ============================================
	// DURABILITY
	// ============================================

	/** Does this item have durability? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Durability")
	bool bHasDurability = true;

	/** Max durability */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Durability", meta = (EditCondition = "bHasDurability", ClampMin = "1"))
	float MaxDurability = 100.0f;

	/** Can be repaired? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Durability", meta = (EditCondition = "bHasDurability"))
	bool bCanBeRepaired = true;

	// ============================================
	// ECONOMY
	// ============================================

	/** Base value in Cats */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Economy", meta = (ClampMin = "0"))
	int32 BaseValue = 1;

	/** Weight per unit */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Economy", meta = (ClampMin = "0"))
	float Weight = 1.0f;

	// ============================================
	// HELPERS
	// ============================================

	/** Create item instance from this data */
	UFUNCTION(BlueprintPure, Category = "Item")
	FRTSItemInstance CreateInstance(ERTSItemQuality Quality = ERTSItemQuality::Standard, int32 StackCount = 1) const;

	/** Get stats adjusted for quality */
	UFUNCTION(BlueprintPure, Category = "Item")
	FRTSItemStats GetStatsForQuality(ERTSItemQuality Quality) const;

	/** Get value adjusted for quality and durability */
	UFUNCTION(BlueprintPure, Category = "Item")
	int32 GetValueForInstance(const FRTSItemInstance& Instance) const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

