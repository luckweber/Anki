// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Items/RTSItemTypes.h"
#include "RTSEquipmentComponent.generated.h"

class URTSInventoryComponent;
class URTSItemDataAsset;
class USkeletalMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEquipmentChanged, ERTSEquipmentSlot, Slot, const FRTSItemInstance&, OldItem, const FRTSItemInstance&, NewItem);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponEquipped, ERTSWeaponType, WeaponType, const FRTSItemInstance&, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEquipmentStatsChanged);

/**
 * URTSEquipmentComponent
 * 
 * Component that manages equipped items for a character.
 * Handles stat calculations from equipment.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSEquipmentComponent();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// EQUIPPING
	// ============================================

	/** Equip item from inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	bool EquipItem(URTSInventoryComponent* Inventory, int32 InventorySlot);

	/** Equip item directly */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	bool EquipItemDirect(const FRTSItemInstance& Item);

	/** Unequip item to inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	bool UnequipToInventory(ERTSEquipmentSlot Slot, URTSInventoryComponent* Inventory);

	/** Unequip and drop item */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	FRTSItemInstance UnequipSlot(ERTSEquipmentSlot Slot);

	/** Swap equipment between slots */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	bool SwapEquipment(ERTSEquipmentSlot SlotA, ERTSEquipmentSlot SlotB);

	// ============================================
	// QUERIES
	// ============================================

	/** Get equipped item in slot */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	FRTSItemInstance GetEquippedItem(ERTSEquipmentSlot Slot) const;

	/** Is slot empty? */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	bool IsSlotEmpty(ERTSEquipmentSlot Slot) const;

	/** Has weapon equipped? */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	bool HasWeaponEquipped() const;

	/** Get equipped weapon */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	FRTSItemInstance GetEquippedWeapon() const;

	/** Get equipped weapon type */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	ERTSWeaponType GetEquippedWeaponType() const;

	/** Can equip item? */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	bool CanEquipItem(const FRTSItemInstance& Item) const;

	// ============================================
	// STATS
	// ============================================

	/** Get total stats from all equipment */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	FRTSItemStats GetTotalEquipmentStats() const;

	/** Get total cut damage */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetTotalCutDamage() const;

	/** Get total blunt damage */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetTotalBluntDamage() const;

	/** Get total cut resistance */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetTotalCutResistance() const;

	/** Get total blunt resistance */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetTotalBluntResistance() const;

	/** Get total weight of equipment */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetTotalEquipmentWeight() const;

	/** Get attack range from weapon */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetWeaponRange() const;

	/** Get attack speed from weapon */
	UFUNCTION(BlueprintPure, Category = "RTS|Equipment")
	float GetWeaponAttackSpeed() const;

	// ============================================
	// DURABILITY
	// ============================================

	/** Damage equipment durability */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	void DamageEquipmentDurability(ERTSEquipmentSlot Slot, float Amount);

	/** Damage weapon durability */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	void DamageWeaponDurability(float Amount);

	/** Repair equipment */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	void RepairEquipment(ERTSEquipmentSlot Slot, float Amount);

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Equipment")
	FOnEquipmentChanged OnEquipmentChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Equipment")
	FOnWeaponEquipped OnWeaponEquipped;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Equipment")
	FOnEquipmentStatsChanged OnEquipmentStatsChanged;

	// ============================================
	// VISUAL
	// ============================================

	/** Attach equipment mesh to skeleton */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	void AttachEquipmentMesh(ERTSEquipmentSlot Slot);

	/** Detach equipment mesh */
	UFUNCTION(BlueprintCallable, Category = "RTS|Equipment")
	void DetachEquipmentMesh(ERTSEquipmentSlot Slot);

protected:
	/** Get slot for equipment slot enum */
	FRTSItemInstance* GetSlotPtr(ERTSEquipmentSlot Slot);
	const FRTSItemInstance* GetSlotPtr(ERTSEquipmentSlot Slot) const;

	/** Recalculate cached stats */
	void RecalculateStats();

	/** Notify equipment change */
	void NotifyEquipmentChanged(ERTSEquipmentSlot Slot, const FRTSItemInstance& OldItem);

private:
	// Equipment slots
	UPROPERTY(ReplicatedUsing = OnRep_Equipment)
	FRTSItemInstance MainHand;

	UPROPERTY(Replicated)
	FRTSItemInstance OffHand;

	UPROPERTY(Replicated)
	FRTSItemInstance Head;

	UPROPERTY(Replicated)
	FRTSItemInstance Chest;

	UPROPERTY(Replicated)
	FRTSItemInstance Legs;

	UPROPERTY(Replicated)
	FRTSItemInstance Boots;

	UPROPERTY(Replicated)
	FRTSItemInstance Gloves;

	UPROPERTY(Replicated)
	FRTSItemInstance Backpack;

	UPROPERTY(Replicated)
	FRTSItemInstance Accessory1;

	UPROPERTY(Replicated)
	FRTSItemInstance Accessory2;

	// Cached stats
	UPROPERTY()
	FRTSItemStats CachedTotalStats;

	// Equipment meshes
	UPROPERTY()
	TMap<ERTSEquipmentSlot, USkeletalMeshComponent*> EquipmentMeshes;

	UFUNCTION()
	void OnRep_Equipment();
};

