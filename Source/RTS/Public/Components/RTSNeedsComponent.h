// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Needs/RTSNeedsTypes.h"
#include "GameplayEffectTypes.h"
#include "RTSNeedsComponent.generated.h"

class URTSAbilitySystemComponent;
class URTSNeedsConfigDataAsset;
class UGameplayEffect;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnNeedChanged, ERTSNeedType, NeedType, float, OldValue, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnNeedStateChanged, ERTSNeedType, NeedType, ERTSNeedState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMoodChanged, float, OldMood, float, NewMood);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMoodStateChanged, ERTSMoodState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSleepStateChanged, bool, bIsSleeping);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStarvationDamage, float, Damage);

/**
 * URTSNeedsComponent
 * 
 * Component that manages character needs (hunger, fatigue, morale).
 * Kenshi-style survival mechanics.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSNeedsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSNeedsComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// HUNGER
	// ============================================

	/** Get current hunger value */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Hunger")
	float GetHunger() const { return Hunger.CurrentValue; }

	/** Get hunger percent (0-100) */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Hunger")
	float GetHungerPercent() const { return Hunger.GetPercent(); }

	/** Get hunger state */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Hunger")
	ERTSNeedState GetHungerState() const { return Hunger.GetState(); }

	/** Is starving? */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Hunger")
	bool IsStarving() const { return Hunger.IsDesperate(); }

	/** Feed character */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Hunger")
	void Feed(float Amount);

	// ============================================
	// FATIGUE
	// ============================================

	/** Get current fatigue value */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Fatigue")
	float GetFatigue() const { return Fatigue.CurrentValue; }

	/** Get fatigue percent */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Fatigue")
	float GetFatiguePercent() const { return Fatigue.GetPercent(); }

	/** Get fatigue state */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Fatigue")
	ERTSNeedState GetFatigueState() const { return Fatigue.GetState(); }

	/** Is exhausted? */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Fatigue")
	bool IsExhausted() const { return Fatigue.IsDesperate(); }

	/** Rest/recover fatigue */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Fatigue")
	void Rest(float Amount);

	// ============================================
	// SLEEP
	// ============================================

	/** Start sleeping */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Sleep")
	void StartSleep(bool bInBed = false, float BedQuality = 1.0f);

	/** Stop sleeping */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Sleep")
	void StopSleep();

	/** Is sleeping? */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Sleep")
	bool IsSleeping() const { return SleepData.bIsSleeping; }

	/** Get sleep data */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Sleep")
	FRTSSleepData GetSleepData() const { return SleepData; }

	// ============================================
	// MORALE
	// ============================================

	/** Get current morale value */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Morale")
	float GetMorale() const { return Morale.CurrentValue; }

	/** Get morale percent */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Morale")
	float GetMoralePercent() const { return Morale.GetPercent(); }

	/** Get mood state */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Morale")
	ERTSMoodState GetMoodState() const;

	/** Add mood modifier */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Morale")
	void AddMoodModifier(FName ModifierID, FText Description, float MoodChange, float Duration = -1.0f);

	/** Remove mood modifier */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Morale")
	void RemoveMoodModifier(FName ModifierID);

	/** Has mood modifier? */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Morale")
	bool HasMoodModifier(FName ModifierID) const;

	/** Get all mood modifiers */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Morale")
	TArray<FRTSMoodModifier> GetMoodModifiers() const { return MoodModifiers; }

	/** Boost morale directly */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Morale")
	void BoostMorale(float Amount);

	// ============================================
	// BLOOD (Injury System)
	// ============================================

	/** Get blood level */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Blood")
	float GetBloodLevel() const { return Blood.CurrentValue; }

	/** Get blood percent */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Blood")
	float GetBloodPercent() const { return Blood.GetPercent(); }

	/** Is bleeding heavily? */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs|Blood")
	bool IsBleedingOut() const { return Blood.IsCritical(); }

	/** Lose blood (from injuries) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Blood")
	void LoseBlood(float Amount);

	/** Recover blood (over time, from food) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs|Blood")
	void RecoverBlood(float Amount);

	// ============================================
	// CONSUMABLES
	// ============================================

	/** Consume food/drink item */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs")
	void Consume(const FRTSConsumableEffect& Effect);

	// ============================================
	// GENERAL
	// ============================================

	/** Get need by type */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs")
	FRTSNeedValue GetNeed(ERTSNeedType NeedType) const;

	/** Modify need value */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs")
	void ModifyNeed(ERTSNeedType NeedType, float Amount);

	/** Set need value */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs")
	void SetNeed(ERTSNeedType NeedType, float Value);

	/** Pause need decay (sleeping, KO, etc.) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs")
	void SetNeedPaused(ERTSNeedType NeedType, bool bPaused);

	/** Reset all needs to max */
	UFUNCTION(BlueprintCallable, Category = "RTS|Needs")
	void ResetAllNeeds();

	/** Calculate overall well-being (for AI decisions) */
	UFUNCTION(BlueprintPure, Category = "RTS|Needs")
	float GetOverallWellbeing() const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnNeedChanged OnNeedChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnNeedStateChanged OnNeedStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnMoodChanged OnMoodChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnMoodStateChanged OnMoodStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnSleepStateChanged OnSleepStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Needs")
	FOnStarvationDamage OnStarvationDamage;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Configuration data asset */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config")
	URTSNeedsConfigDataAsset* NeedsConfig;

	/** Initial hunger value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0", ClampMax = "100"))
	float InitialHunger = 100.0f;

	/** Initial fatigue value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0", ClampMax = "100"))
	float InitialFatigue = 100.0f;

	/** Initial morale value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0", ClampMax = "100"))
	float InitialMorale = 75.0f;

	/** Hunger decay rate per hour */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0"))
	float HungerDecayRate = 4.0f;

	/** Fatigue decay rate per hour */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0"))
	float FatigueDecayRate = 3.0f;

	/** Blood recovery rate per hour (when not bleeding) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0"))
	float BloodRecoveryRate = 5.0f;

	/** Starvation damage rate per hour (when starving) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0"))
	float StarvationDamageRate = 5.0f;

	/** Sleep recovery multiplier (fatigue recovered per hour sleeping) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "0"))
	float SleepRecoveryRate = 20.0f;

	/** Game time scale (real seconds per game hour) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config", meta = (ClampMin = "1"))
	float GameTimeScale = 60.0f; // 1 real minute = 1 game hour

	/** Enable hunger system */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config")
	bool bEnableHunger = true;

	/** Enable fatigue system */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config")
	bool bEnableFatigue = true;

	/** Enable blood/injury system */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Needs|Config")
	bool bEnableBlood = true;

protected:
	/** Initialize needs */
	void InitializeNeeds();

	/** Process need decay */
	void ProcessNeedDecay(float DeltaTime);

	/** Process sleep recovery */
	void ProcessSleep(float DeltaTime);

	/** Process mood modifiers */
	void ProcessMoodModifiers(float DeltaTime);

	/** Update mood based on needs */
	void UpdateMoodFromNeeds();

	/** Apply need effects (GAS) */
	void ApplyNeedEffects(ERTSNeedType NeedType, ERTSNeedState NewState);

	/** Get Ability System Component */
	URTSAbilitySystemComponent* GetASC() const;

	/** Notify need changed */
	void NotifyNeedChanged(ERTSNeedType NeedType, float OldValue, float NewValue);

	/** Get need pointer */
	FRTSNeedValue* GetNeedPtr(ERTSNeedType NeedType);

private:
	/** Core needs */
	UPROPERTY(Replicated)
	FRTSNeedValue Hunger;

	UPROPERTY(Replicated)
	FRTSNeedValue Fatigue;

	UPROPERTY(Replicated)
	FRTSNeedValue Morale;

	UPROPERTY(Replicated)
	FRTSNeedValue Blood;

	/** Sleep data */
	UPROPERTY(Replicated)
	FRTSSleepData SleepData;

	/** Active mood modifiers */
	UPROPERTY()
	TArray<FRTSMoodModifier> MoodModifiers;

	/** Previous states (for detecting changes) */
	ERTSNeedState PreviousHungerState;
	ERTSNeedState PreviousFatigueState;
	ERTSMoodState PreviousMoodState;

	/** Game time accumulator */
	float GameTimeAccumulator = 0.0f;

	/** Active effects (for cleanup) */
	TMap<ERTSNeedType, FActiveGameplayEffectHandle> ActiveNeedEffects;
};

