// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "RTSGameplayEffectContext.generated.h"

/**
 * ERTSDamageType
 * 
 * Types of damage in Kenshi-style combat.
 * Different damage types have different effects on body parts.
 */
UENUM(BlueprintType)
enum class ERTSDamageType : uint8
{
	None        UMETA(DisplayName = "None"),
	Cut         UMETA(DisplayName = "Cut - Slashing damage"),
	Blunt       UMETA(DisplayName = "Blunt - Impact damage"),
	Pierce      UMETA(DisplayName = "Pierce - Piercing damage"),
	Fire        UMETA(DisplayName = "Fire - Burn damage"),
	Poison      UMETA(DisplayName = "Poison - DoT damage")
};

/**
 * ERTSBodyPart
 * 
 * Body parts that can be damaged (Kenshi-style).
 * Each body part has different effects when damaged.
 */
UENUM(BlueprintType)
enum class ERTSBodyPart : uint8
{
	None        UMETA(DisplayName = "None"),
	Head        UMETA(DisplayName = "Head - KO when critical"),
	Chest       UMETA(DisplayName = "Chest - Death when depleted"),
	Stomach     UMETA(DisplayName = "Stomach - Affects hunger/healing"),
	LeftArm     UMETA(DisplayName = "Left Arm - Affects combat"),
	RightArm    UMETA(DisplayName = "Right Arm - Affects combat"),
	LeftLeg     UMETA(DisplayName = "Left Leg - Affects movement"),
	RightLeg    UMETA(DisplayName = "Right Leg - Affects movement")
};

/**
 * FRTSGameplayEffectContext
 * 
 * Custom GameplayEffectContext with additional combat information.
 * Used to pass detailed damage information through the GAS pipeline.
 */
USTRUCT()
struct RTS_API FRTSGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	FRTSGameplayEffectContext()
		: FGameplayEffectContext()
		, DamageType(ERTSDamageType::None)
		, TargetBodyPart(ERTSBodyPart::None)
		, bIsCriticalHit(false)
		, bIsBlocked(false)
		, bIsDodged(false)
		, CriticalHitMultiplier(1.5f)
		, BlockedDamageReduction(0.0f)
		, KnockbackForce(0.0f)
	{
	}

	// ============================================
	// DAMAGE INFO
	// ============================================

	/** Type of damage dealt */
	UPROPERTY()
	ERTSDamageType DamageType;

	/** Body part that was hit */
	UPROPERTY()
	ERTSBodyPart TargetBodyPart;

	/** Was this a critical hit? */
	UPROPERTY()
	bool bIsCriticalHit;

	/** Was the attack blocked? */
	UPROPERTY()
	bool bIsBlocked;

	/** Was the attack dodged? */
	UPROPERTY()
	bool bIsDodged;

	/** Critical hit damage multiplier */
	UPROPERTY()
	float CriticalHitMultiplier;

	/** Percentage of damage reduced by blocking */
	UPROPERTY()
	float BlockedDamageReduction;

	/** Knockback force to apply */
	UPROPERTY()
	float KnockbackForce;

	// ============================================
	// WEAPON INFO
	// ============================================

	/** Class of weapon used (if any) */
	UPROPERTY()
	TSubclassOf<AActor> WeaponClass;

	/** Hit location in world space */
	UPROPERTY()
	FVector HitLocation;

	/** Direction of the attack */
	UPROPERTY()
	FVector AttackDirection;

	// ============================================
	// ACCESSORS
	// ============================================

	void SetDamageType(ERTSDamageType InDamageType) { DamageType = InDamageType; }
	ERTSDamageType GetDamageType() const { return DamageType; }

	void SetTargetBodyPart(ERTSBodyPart InBodyPart) { TargetBodyPart = InBodyPart; }
	ERTSBodyPart GetTargetBodyPart() const { return TargetBodyPart; }

	void SetCriticalHit(bool bInCritical, float Multiplier = 1.5f) 
	{ 
		bIsCriticalHit = bInCritical; 
		CriticalHitMultiplier = Multiplier;
	}
	bool IsCriticalHit() const { return bIsCriticalHit; }
	float GetCriticalMultiplier() const { return bIsCriticalHit ? CriticalHitMultiplier : 1.0f; }

	void SetBlocked(bool bInBlocked, float DamageReduction = 0.5f)
	{
		bIsBlocked = bInBlocked;
		BlockedDamageReduction = DamageReduction;
	}
	bool IsBlocked() const { return bIsBlocked; }
	float GetBlockedReduction() const { return bIsBlocked ? BlockedDamageReduction : 0.0f; }

	void SetDodged(bool bInDodged) { bIsDodged = bInDodged; }
	bool IsDodged() const { return bIsDodged; }

	void SetKnockback(float Force) { KnockbackForce = Force; }
	float GetKnockbackForce() const { return KnockbackForce; }

	void SetHitInfo(FVector Location, FVector Direction)
	{
		HitLocation = Location;
		AttackDirection = Direction;
	}

	// ============================================
	// REQUIRED OVERRIDES
	// ============================================

	/** Returns the actual struct used for serialization */
	virtual UScriptStruct* GetScriptStruct() const override
	{
		return FRTSGameplayEffectContext::StaticStruct();
	}

	/** Creates a copy of this context */
	virtual FRTSGameplayEffectContext* Duplicate() const override
	{
		FRTSGameplayEffectContext* NewContext = new FRTSGameplayEffectContext();
		*NewContext = *this;
		
		if (GetHitResult())
		{
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		
		return NewContext;
	}

	/** Serialize for network */
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override;
};

/**
 * Template to get our custom context from a handle
 */
template<>
struct TStructOpsTypeTraits<FRTSGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FRTSGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};

