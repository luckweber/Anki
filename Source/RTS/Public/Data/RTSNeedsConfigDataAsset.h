// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Needs/RTSNeedsTypes.h"
#include "RTSNeedsConfigDataAsset.generated.h"

class UGameplayEffect;

/**
 * FRTSNeedStateEffect
 * 
 * Effect to apply at a specific need state.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSNeedStateEffect
{
	GENERATED_BODY()

	/** State that triggers this effect */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	ERTSNeedState TriggerState = ERTSNeedState::Critical;

	/** Effect to apply */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	TSubclassOf<UGameplayEffect> Effect;

	/** Description for UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FText Description;

	/** Tags to apply */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FGameplayTagContainer StatusTags;
};

/**
 * FRTSNeedConfig
 * 
 * Configuration for a specific need.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSNeedConfig
{
	GENERATED_BODY()

	/** Need type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	ERTSNeedType NeedType = ERTSNeedType::Hunger;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	FText DisplayName;

	/** Maximum value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "1"))
	float MaxValue = 100.0f;

	/** Initial value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "0"))
	float InitialValue = 100.0f;

	/** Decay rate per game hour */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "0"))
	float DecayRate = 4.0f;

	/** Recovery rate per game hour (natural recovery) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "0"))
	float RecoveryRate = 0.0f;

	/** Effects to apply at different states */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	TArray<FRTSNeedStateEffect> StateEffects;

	/** Is this need enabled? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	bool bEnabled = true;
};

/**
 * FRTSMoodConfig
 * 
 * Configuration for morale/mood effects.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSMoodConfig
{
	GENERATED_BODY()

	/** Mood state */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	ERTSMoodState MoodState = ERTSMoodState::Content;

	/** Effect to apply at this mood level */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	TSubclassOf<UGameplayEffect> Effect;

	/** Work speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float WorkSpeedMultiplier = 1.0f;

	/** Combat effectiveness multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float CombatMultiplier = 1.0f;

	/** Movement speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float MovementMultiplier = 1.0f;

	/** Description for UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	FText Description;
};

/**
 * URTSNeedsConfigDataAsset
 * 
 * Data asset for configuring the needs system.
 */
UCLASS(BlueprintType)
class RTS_API URTSNeedsConfigDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// ============================================
	// NEEDS CONFIGURATION
	// ============================================

	/** Configuration for each need type */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Needs")
	TArray<FRTSNeedConfig> NeedConfigs;

	/** Configuration for each mood state */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mood")
	TArray<FRTSMoodConfig> MoodConfigs;

	// ============================================
	// TIME SETTINGS
	// ============================================

	/** Real seconds per game hour */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Time", meta = (ClampMin = "1"))
	float SecondsPerGameHour = 60.0f;

	/** Hours of sleep needed for "Well Rested" bonus */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Time", meta = (ClampMin = "1"))
	float HoursForFullRest = 6.0f;

	// ============================================
	// SLEEP SETTINGS
	// ============================================

	/** Fatigue recovery per game hour while sleeping (no bed) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sleep", meta = (ClampMin = "0"))
	float BaseSleepRecovery = 15.0f;

	/** Bed bonus multiplier */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sleep", meta = (ClampMin = "1.0"))
	float BedBonusMultiplier = 1.5f;

	/** Hunger decay multiplier while sleeping */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sleep", meta = (ClampMin = "0", ClampMax = "1"))
	float SleepHungerDecayMult = 0.5f;

	// ============================================
	// STARVATION SETTINGS
	// ============================================

	/** Enable starvation damage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Starvation")
	bool bEnableStarvationDamage = true;

	/** Damage per game hour when starving */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Starvation", meta = (ClampMin = "0"))
	float StarvationDamagePerHour = 5.0f;

	/** Effect to apply when starving */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Starvation")
	TSubclassOf<UGameplayEffect> StarvationEffect;

	// ============================================
	// BLOOD SETTINGS
	// ============================================

	/** Natural blood recovery per game hour */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Blood", meta = (ClampMin = "0"))
	float BloodRecoveryPerHour = 5.0f;

	/** Effect to apply when low blood */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Blood")
	TSubclassOf<UGameplayEffect> LowBloodEffect;

	// ============================================
	// ACTIVITY MODIFIERS
	// ============================================

	/** Hunger decay multiplier when working */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Activity", meta = (ClampMin = "1.0"))
	float WorkHungerMultiplier = 1.5f;

	/** Hunger decay multiplier when in combat */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Activity", meta = (ClampMin = "1.0"))
	float CombatHungerMultiplier = 2.0f;

	/** Fatigue decay multiplier when working */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Activity", meta = (ClampMin = "1.0"))
	float WorkFatigueMultiplier = 1.25f;

	/** Fatigue decay multiplier when in combat */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Activity", meta = (ClampMin = "1.0"))
	float CombatFatigueMultiplier = 1.5f;

	// ============================================
	// HELPERS
	// ============================================

	/** Get config for need type */
	UFUNCTION(BlueprintPure, Category = "Needs")
	FRTSNeedConfig GetNeedConfig(ERTSNeedType NeedType) const;

	/** Get config for mood state */
	UFUNCTION(BlueprintPure, Category = "Mood")
	FRTSMoodConfig GetMoodConfig(ERTSMoodState MoodState) const;

	/** Get effect for need state */
	UFUNCTION(BlueprintPure, Category = "Needs")
	TSubclassOf<UGameplayEffect> GetNeedStateEffect(ERTSNeedType NeedType, ERTSNeedState State) const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

