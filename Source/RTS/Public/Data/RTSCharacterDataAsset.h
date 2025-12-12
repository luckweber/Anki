// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "RTSCharacterDataAsset.generated.h"

class ARTSCharacterBase;
class UGameplayAbility;
class UGameplayEffect;
class USkeletalMesh;
class UAnimBlueprint;

/**
 * ERTSCharacterRace
 * 
 * Character race (Kenshi-style).
 */
UENUM(BlueprintType)
enum class ERTSCharacterRace : uint8
{
	Human       UMETA(DisplayName = "Human"),
	Shek        UMETA(DisplayName = "Shek"),
	Hive_Worker UMETA(DisplayName = "Hive Worker"),
	Hive_Soldier UMETA(DisplayName = "Hive Soldier"),
	Hive_Prince UMETA(DisplayName = "Hive Prince"),
	Skeleton    UMETA(DisplayName = "Skeleton")
};

/**
 * FRTSBaseStats
 * 
 * Base attribute values for a character type.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSBaseStats
{
	GENERATED_BODY()

	// Vital stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vital", meta = (ClampMin = "1"))
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vital", meta = (ClampMin = "1"))
	float BaseStamina = 100.0f;

	// Base attributes (0-100 scale, starting values)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes", meta = (ClampMin = "1", ClampMax = "100"))
	float Strength = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes", meta = (ClampMin = "1", ClampMax = "100"))
	float Toughness = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes", meta = (ClampMin = "1", ClampMax = "100"))
	float Dexterity = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes", meta = (ClampMin = "1", ClampMax = "100"))
	float Athletics = 10.0f;

	// Combat skills
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "1", ClampMax = "100"))
	float MeleeAttack = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "1", ClampMax = "100"))
	float MeleeDefense = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "1", ClampMax = "100"))
	float Dodge = 10.0f;

	// Derived (can be overridden)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived", meta = (ClampMin = "0"))
	float BaseMeleeDamage = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived", meta = (ClampMin = "0"))
	float BaseDefense = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived", meta = (ClampMin = "0.1"))
	float BaseAttackSpeed = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived", meta = (ClampMin = "100"))
	float BaseMovementSpeed = 600.0f;
};

/**
 * FRTSRaceBonuses
 * 
 * Racial stat modifiers.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSRaceBonuses
{
	GENERATED_BODY()

	/** Health multiplier (1.0 = no change) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float HealthMultiplier = 1.0f;

	/** Stamina multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float StaminaMultiplier = 1.0f;

	/** Strength multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float StrengthMultiplier = 1.0f;

	/** Combat XP multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float CombatXPMultiplier = 1.0f;

	/** Labor XP multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float LaborXPMultiplier = 1.0f;

	/** Hunger rate (1.0 = normal, 0 = doesn't need food) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0", ClampMax = "3"))
	float HungerRate = 1.0f;

	/** Healing rate multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses", meta = (ClampMin = "0.1", ClampMax = "3"))
	float HealingMultiplier = 1.0f;

	/** Can this race bleed? (Skeletons don't) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses")
	bool bCanBleed = true;

	/** Does this race need food? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bonuses")
	bool bNeedsFood = true;
};

/**
 * URTSCharacterDataAsset
 * 
 * Data Asset defining a character type/template.
 */
UCLASS(BlueprintType)
class RTS_API URTSCharacterDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSCharacterDataAsset();

	// ============================================
	// IDENTITY
	// ============================================

	/** Internal ID */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Identity")
	FName CharacterID;

	/** Display name */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Identity")
	FText DisplayName;

	/** Description */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Identity", meta = (MultiLine = true))
	FText Description;

	/** Race */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Identity")
	ERTSCharacterRace Race = ERTSCharacterRace::Human;

	/** Gameplay tags for this character type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Identity")
	FGameplayTagContainer CharacterTags;

	// ============================================
	// VISUAL
	// ============================================

	/** Portrait for UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Visual")
	TSoftObjectPtr<UTexture2D> Portrait;

	/** Character mesh */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Visual")
	TSoftObjectPtr<USkeletalMesh> CharacterMesh;

	/** Anim blueprint */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Visual")
	TSoftClassPtr<UAnimInstance> AnimBlueprint;

	// ============================================
	// STATS
	// ============================================

	/** Base stats for this character type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Stats")
	FRTSBaseStats BaseStats;

	/** Racial bonuses (applied on top of base stats) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Stats")
	FRTSRaceBonuses RaceBonuses;

	/** Randomization range for stats (± this percent) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Stats", meta = (ClampMin = "0", ClampMax = "0.5"))
	float StatRandomization = 0.1f;

	// ============================================
	// ABILITIES
	// ============================================

	/** Default abilities granted on spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;

	/** Initial effects applied on spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Abilities")
	TArray<TSubclassOf<UGameplayEffect>> InitialEffects;

	// ============================================
	// AI
	// ============================================

	/** Detection range for enemies */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AI", meta = (ClampMin = "0"))
	float DetectionRange = 800.0f;

	/** Attack range */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AI", meta = (ClampMin = "0"))
	float AttackRange = 200.0f;

	/** Does this character auto-attack? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AI")
	bool bAutoAttack = true;

	/** Is this character aggressive by default? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|AI")
	bool bAggressive = false;

	// ============================================
	// FACTION
	// ============================================

	/** Default faction ID */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Faction")
	int32 DefaultFactionID = 0;

	// ============================================
	// ECONOMY
	// ============================================

	/** Cost to recruit (in Cats) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Economy", meta = (ClampMin = "0"))
	int32 RecruitCost = 0;

	/** Daily wage (in Cats) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Economy", meta = (ClampMin = "0"))
	int32 DailyWage = 0;

	// ============================================
	// SPAWNING
	// ============================================

	/** Actor class to spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Spawning")
	TSubclassOf<ARTSCharacterBase> CharacterClass;

	// ============================================
	// HELPERS
	// ============================================

	/** Get randomized stats */
	UFUNCTION(BlueprintPure, Category = "Character")
	FRTSBaseStats GetRandomizedStats() const;

	/** Apply racial bonuses to stats */
	UFUNCTION(BlueprintPure, Category = "Character")
	FRTSBaseStats ApplyRaceBonuses(const FRTSBaseStats& Stats) const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

