// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GAS/RTSGameplayEffectContext.h"
#include "RTSCombatConfigDataAsset.generated.h"

/**
 * FRTSDamageTypeConfig
 * 
 * Configuration for a damage type.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSDamageTypeConfig
{
	GENERATED_BODY()

	/** Damage type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	ERTSDamageType DamageType = ERTSDamageType::Cut;

	/** Base damage multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (ClampMin = "0.1"))
	float DamageMultiplier = 1.0f;

	/** Armor penetration (0-1, reduces armor effectiveness) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (ClampMin = "0", ClampMax = "1"))
	float ArmorPenetration = 0.0f;

	/** Causes bleeding? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	bool bCausesBleeding = false;

	/** Bleeding damage per tick */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (EditCondition = "bCausesBleeding", ClampMin = "0"))
	float BleedingDamage = 1.0f;

	/** Bleeding duration (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (EditCondition = "bCausesBleeding", ClampMin = "0"))
	float BleedingDuration = 10.0f;

	/** KO chance bonus */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage", meta = (ClampMin = "0", ClampMax = "1"))
	float KOChanceBonus = 0.0f;
};

/**
 * FRTSBodyPartConfig
 * 
 * Configuration for a body part.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSBodyPartConfig
{
	GENERATED_BODY()

	/** Body part */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	ERTSBodyPart BodyPart = ERTSBodyPart::Chest;

	/** Damage multiplier for this body part */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart", meta = (ClampMin = "0.1"))
	float DamageMultiplier = 1.0f;

	/** Max HP as percentage of total (0.5 = 50% of character max HP) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart", meta = (ClampMin = "0.1", ClampMax = "2"))
	float HPPercent = 1.0f;

	/** KO threshold (HP % below which causes KO) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart", meta = (ClampMin = "0", ClampMax = "1"))
	float KOThreshold = 0.0f;

	/** Is destruction fatal? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	bool bFatalIfDestroyed = false;

	/** Movement penalty when damaged (0 = no penalty) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart|Penalties", meta = (ClampMin = "0", ClampMax = "1"))
	float MovementPenalty = 0.0f;

	/** Combat penalty when damaged (0 = no penalty) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart|Penalties", meta = (ClampMin = "0", ClampMax = "1"))
	float CombatPenalty = 0.0f;
};

/**
 * URTSCombatConfigDataAsset
 * 
 * Global combat configuration for easy balancing.
 */
UCLASS(BlueprintType)
class RTS_API URTSCombatConfigDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSCombatConfigDataAsset();

	// ============================================
	// DAMAGE CALCULATION
	// ============================================

	/** Base damage formula multiplier */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage")
	float BaseDamageMultiplier = 1.0f;

	/** How much Strength affects damage (0.01 = 1% per point) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage", meta = (ClampMin = "0"))
	float StrengthDamageScale = 0.01f;

	/** How much MeleeAttack skill affects damage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage", meta = (ClampMin = "0"))
	float MeleeAttackDamageScale = 0.02f;

	/** Minimum damage dealt (even if target has high defense) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Damage", meta = (ClampMin = "0"))
	float MinimumDamage = 1.0f;

	// ============================================
	// DEFENSE CALCULATION
	// ============================================

	/** How much Toughness affects defense */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Defense", meta = (ClampMin = "0"))
	float ToughnessDefenseScale = 0.01f;

	/** Maximum damage reduction from defense (0.9 = 90% max reduction) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Defense", meta = (ClampMin = "0", ClampMax = "0.99"))
	float MaxDefenseReduction = 0.9f;

	// ============================================
	// CRITICAL HITS
	// ============================================

	/** Base critical hit chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Critical", meta = (ClampMin = "0", ClampMax = "1"))
	float BaseCritChance = 0.05f;

	/** Critical hit damage multiplier */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Critical", meta = (ClampMin = "1"))
	float CritDamageMultiplier = 2.0f;

	/** How much Dexterity affects crit chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Critical", meta = (ClampMin = "0"))
	float DexterityCritScale = 0.001f;

	// ============================================
	// BLOCKING
	// ============================================

	/** Base block chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Block", meta = (ClampMin = "0", ClampMax = "1"))
	float BaseBlockChance = 0.1f;

	/** How much MeleeDefense affects block chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Block", meta = (ClampMin = "0"))
	float MeleeDefenseBlockScale = 0.005f;

	/** Damage reduction when blocking */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Block", meta = (ClampMin = "0", ClampMax = "1"))
	float BlockDamageReduction = 0.7f;

	// ============================================
	// DODGING
	// ============================================

	/** Base dodge chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Dodge", meta = (ClampMin = "0", ClampMax = "1"))
	float BaseDodgeChance = 0.05f;

	/** How much Dodge skill affects dodge chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Dodge", meta = (ClampMin = "0"))
	float DodgeSkillScale = 0.005f;

	/** How much Athletics affects dodge chance */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Dodge", meta = (ClampMin = "0"))
	float AthleticsDodgeScale = 0.002f;

	// ============================================
	// DAMAGE TYPES
	// ============================================

	/** Configuration for each damage type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|DamageTypes")
	TArray<FRTSDamageTypeConfig> DamageTypeConfigs;

	// ============================================
	// BODY PARTS
	// ============================================

	/** Configuration for each body part */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|BodyParts")
	TArray<FRTSBodyPartConfig> BodyPartConfigs;

	// ============================================
	// KO/DEATH
	// ============================================

	/** Time unconscious before recovery check (seconds) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|KO", meta = (ClampMin = "1"))
	float KODuration = 30.0f;

	/** Recovery debuff duration after waking from KO */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|KO", meta = (ClampMin = "0"))
	float RecoveryDebuffDuration = 10.0f;

	/** HP threshold for chest to cause KO (0.1 = 10%) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|KO", meta = (ClampMin = "0", ClampMax = "0.5"))
	float ChestKOThreshold = 0.1f;

	/** HP threshold for head to cause KO */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|KO", meta = (ClampMin = "0", ClampMax = "0.5"))
	float HeadKOThreshold = 0.25f;

	// ============================================
	// BLEEDING
	// ============================================

	/** Bleeding damage per tick */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Bleeding", meta = (ClampMin = "0"))
	float BleedingDamagePerTick = 1.0f;

	/** Time between bleeding ticks (seconds) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Bleeding", meta = (ClampMin = "0.1"))
	float BleedingTickInterval = 2.0f;

	/** Chance to stop bleeding naturally per tick */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Bleeding", meta = (ClampMin = "0", ClampMax = "1"))
	float NaturalBleedStopChance = 0.05f;

	// ============================================
	// HELPERS
	// ============================================

	/** Get damage type config */
	UFUNCTION(BlueprintPure, Category = "Combat")
	FRTSDamageTypeConfig GetDamageTypeConfig(ERTSDamageType Type) const;

	/** Get body part config */
	UFUNCTION(BlueprintPure, Category = "Combat")
	FRTSBodyPartConfig GetBodyPartConfig(ERTSBodyPart Part) const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

