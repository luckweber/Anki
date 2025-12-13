// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "RTSNeedsTypes.generated.h"

class UGameplayEffect;

/**
 * ERTSNeedType
 * 
 * Types of needs a character can have.
 */
UENUM(BlueprintType)
enum class ERTSNeedType : uint8
{
	None            UMETA(DisplayName = "None"),
	Hunger          UMETA(DisplayName = "Hunger"),
	Thirst          UMETA(DisplayName = "Thirst"),      // Optional for hardcore mode
	Fatigue         UMETA(DisplayName = "Fatigue"),     // Sleep/rest need
	Morale          UMETA(DisplayName = "Morale"),      // Mental state
	Blood           UMETA(DisplayName = "Blood"),       // Blood level (from injuries)
	
	MAX             UMETA(Hidden)
};

/**
 * ERTSNeedState
 * 
 * Current state of a need (severity level).
 */
UENUM(BlueprintType)
enum class ERTSNeedState : uint8
{
	Satisfied       UMETA(DisplayName = "Satisfied"),    // 75-100%
	Normal          UMETA(DisplayName = "Normal"),       // 50-75%
	Low             UMETA(DisplayName = "Low"),          // 25-50%
	Critical        UMETA(DisplayName = "Critical"),     // 10-25%
	Desperate       UMETA(DisplayName = "Desperate")     // 0-10%
};

/**
 * ERTSMoodState
 * 
 * Overall mood/morale state.
 */
UENUM(BlueprintType)
enum class ERTSMoodState : uint8
{
	Ecstatic        UMETA(DisplayName = "Ecstatic"),     // 90-100%
	Happy           UMETA(DisplayName = "Happy"),        // 70-90%
	Content         UMETA(DisplayName = "Content"),      // 50-70%
	Neutral         UMETA(DisplayName = "Neutral"),      // 30-50%
	Unhappy         UMETA(DisplayName = "Unhappy"),      // 15-30%
	Miserable       UMETA(DisplayName = "Miserable"),    // 5-15%
	BrokenSpirit    UMETA(DisplayName = "Broken Spirit") // 0-5%
};

/**
 * FRTSNeedValue
 * 
 * Current value of a specific need.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSNeedValue
{
	GENERATED_BODY()

	FRTSNeedValue()
		: NeedType(ERTSNeedType::None)
		, CurrentValue(100.0f)
		, MaxValue(100.0f)
		, DecayRate(1.0f)
		, bIsPaused(false)
	{
	}

	FRTSNeedValue(ERTSNeedType InType, float InMax = 100.0f, float InDecay = 1.0f)
		: NeedType(InType)
		, CurrentValue(InMax)
		, MaxValue(InMax)
		, DecayRate(InDecay)
		, bIsPaused(false)
	{
	}

	/** Type of need */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	ERTSNeedType NeedType;

	/** Current value (0 = desperate, MaxValue = satisfied) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "0"))
	float CurrentValue;

	/** Maximum value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "1"))
	float MaxValue;

	/** How fast this need depletes per hour (in-game time) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need", meta = (ClampMin = "0"))
	float DecayRate;

	/** Is decay paused? (sleeping, unconscious, etc.) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Need")
	bool bIsPaused;

	// ============================================
	// HELPERS
	// ============================================

	float GetPercent() const { return MaxValue > 0 ? (CurrentValue / MaxValue) * 100.0f : 0.0f; }
	float GetNormalizedValue() const { return MaxValue > 0 ? CurrentValue / MaxValue : 0.0f; }
	
	ERTSNeedState GetState() const
	{
		float Percent = GetPercent();
		if (Percent >= 75.0f) return ERTSNeedState::Satisfied;
		if (Percent >= 50.0f) return ERTSNeedState::Normal;
		if (Percent >= 25.0f) return ERTSNeedState::Low;
		if (Percent >= 10.0f) return ERTSNeedState::Critical;
		return ERTSNeedState::Desperate;
	}

	bool IsCritical() const { return GetPercent() < 25.0f; }
	bool IsDesperate() const { return GetPercent() < 10.0f; }
	bool IsSatisfied() const { return GetPercent() >= 75.0f; }

	void Add(float Amount) { CurrentValue = FMath::Clamp(CurrentValue + Amount, 0.0f, MaxValue); }
	void Remove(float Amount) { CurrentValue = FMath::Clamp(CurrentValue - Amount, 0.0f, MaxValue); }
	void SetToMax() { CurrentValue = MaxValue; }
	void SetToZero() { CurrentValue = 0.0f; }
};

/**
 * FRTSNeedEffect
 * 
 * Effect to apply based on need state.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSNeedEffect
{
	GENERATED_BODY()

	FRTSNeedEffect()
		: NeedType(ERTSNeedType::Hunger)
		, TriggerState(ERTSNeedState::Critical)
		, GameplayEffect(nullptr)
	{
	}

	/** Need type that triggers this effect */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	ERTSNeedType NeedType;

	/** State at which effect triggers */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	ERTSNeedState TriggerState;

	/** Effect to apply */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	TSubclassOf<UGameplayEffect> GameplayEffect;

	/** Tags to apply when in this state */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FGameplayTagContainer StateTags;
};

/**
 * FRTSMoodModifier
 * 
 * Modifier that affects morale.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSMoodModifier
{
	GENERATED_BODY()

	FRTSMoodModifier()
		: ModifierID(NAME_None)
		, MoodChange(0.0f)
		, Duration(-1.0f)
		, RemainingTime(0.0f)
		, bIsPermanent(false)
	{
	}

	FRTSMoodModifier(FName InID, FText InDesc, float InChange, float InDuration = -1.0f)
		: ModifierID(InID)
		, Description(InDesc)
		, MoodChange(InChange)
		, Duration(InDuration)
		, RemainingTime(InDuration)
		, bIsPermanent(InDuration < 0)
	{
	}

	/** Unique identifier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	FName ModifierID;

	/** Description for UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	FText Description;

	/** How much this affects mood (-100 to +100) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood", meta = (ClampMin = "-100", ClampMax = "100"))
	float MoodChange;

	/** Duration in seconds (-1 = permanent) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mood")
	float Duration;

	/** Time remaining */
	UPROPERTY(BlueprintReadOnly, Category = "Mood")
	float RemainingTime;

	/** Is this a permanent modifier? */
	UPROPERTY(BlueprintReadOnly, Category = "Mood")
	bool bIsPermanent;

	bool IsExpired() const { return !bIsPermanent && RemainingTime <= 0.0f; }
	void Tick(float DeltaTime) { if (!bIsPermanent) RemainingTime -= DeltaTime; }
};

/**
 * FRTSSleepData
 * 
 * Information about character's sleep state.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSSleepData
{
	GENERATED_BODY()

	FRTSSleepData()
		: bIsSleeping(false)
		, bIsInBed(false)
		, SleepQuality(1.0f)
		, SleepStartTime(0.0f)
		, TotalSleepTime(0.0f)
	{
	}

	/** Is currently sleeping? */
	UPROPERTY(BlueprintReadOnly, Category = "Sleep")
	bool bIsSleeping;

	/** Is sleeping in a bed? (better recovery) */
	UPROPERTY(BlueprintReadOnly, Category = "Sleep")
	bool bIsInBed;

	/** Sleep quality multiplier (bed quality, environment) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sleep", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float SleepQuality;

	/** When sleep started (game time) */
	UPROPERTY(BlueprintReadOnly, Category = "Sleep")
	float SleepStartTime;

	/** Total accumulated sleep time */
	UPROPERTY(BlueprintReadOnly, Category = "Sleep")
	float TotalSleepTime;

	void StartSleep(float GameTime, bool bInBed = false, float Quality = 1.0f)
	{
		bIsSleeping = true;
		bIsInBed = bInBed;
		SleepQuality = Quality;
		SleepStartTime = GameTime;
		TotalSleepTime = 0.0f;
	}

	void EndSleep()
	{
		bIsSleeping = false;
		bIsInBed = false;
	}
};

/**
 * FRTSConsumableEffect
 * 
 * Effect of consuming food/drink.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSConsumableEffect
{
	GENERATED_BODY()

	FRTSConsumableEffect()
		: HungerRestored(0.0f)
		, ThirstRestored(0.0f)
		, FatigueRestored(0.0f)
		, MoraleBonus(0.0f)
		, HealthRestored(0.0f)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	float HungerRestored;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	float ThirstRestored;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	float FatigueRestored;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	float MoraleBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	float HealthRestored;

	/** Optional gameplay effect to apply */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Consumable")
	TSubclassOf<UGameplayEffect> BonusEffect;
};

