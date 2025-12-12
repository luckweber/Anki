// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "RTSGameplayEffectContext.h"
#include "RTSTargetData.generated.h"

/**
 * FRTSGameplayAbilityTargetData_SingleTarget
 * 
 * Target data for a single target with RTS-specific information.
 * Includes body part targeting for Kenshi-style combat.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSGameplayAbilityTargetData_SingleTarget : public FGameplayAbilityTargetData
{
	GENERATED_BODY()

public:
	FRTSGameplayAbilityTargetData_SingleTarget()
		: TargetBodyPart(ERTSBodyPart::None)
		, DamageType(ERTSDamageType::None)
	{
	}

	/** The target actor */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	TWeakObjectPtr<AActor> TargetActor;

	/** Hit location on the target */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	FVector HitLocation;

	/** Body part hit (for locational damage) */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	ERTSBodyPart TargetBodyPart;

	/** Type of damage to apply */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	ERTSDamageType DamageType;

	// Required overrides
	virtual bool HasHitResult() const override { return true; }
	virtual TArray<TWeakObjectPtr<AActor>> GetActors() const override
	{
		TArray<TWeakObjectPtr<AActor>> Actors;
		if (TargetActor.IsValid())
		{
			Actors.Add(TargetActor);
		}
		return Actors;
	}

	bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
	virtual UScriptStruct* GetScriptStruct() const override { return StaticStruct(); }
};

template<>
struct TStructOpsTypeTraits<FRTSGameplayAbilityTargetData_SingleTarget> : public TStructOpsTypeTraitsBase2<FRTSGameplayAbilityTargetData_SingleTarget>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};

/**
 * FRTSGameplayAbilityTargetData_MultiTarget
 * 
 * Target data for multiple targets (area attacks, squad selection).
 * Used for abilities that affect multiple units.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSGameplayAbilityTargetData_MultiTarget : public FGameplayAbilityTargetData
{
	GENERATED_BODY()

public:
	FRTSGameplayAbilityTargetData_MultiTarget()
		: OriginLocation(FVector::ZeroVector)
		, Radius(0.0f)
	{
	}

	/** Array of target actors (C++ only - TWeakObjectPtr arrays not supported by Blueprint) */
	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> TargetActors;

	/** Origin of the area effect */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	FVector OriginLocation;

	/** Radius of the area effect */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	float Radius;

	/** Type of damage to apply */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	ERTSDamageType DamageType;

	// Required overrides
	virtual TArray<TWeakObjectPtr<AActor>> GetActors() const override { return TargetActors; }
	bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
	virtual UScriptStruct* GetScriptStruct() const override { return StaticStruct(); }

	/** Add a target to the list */
	void AddTarget(AActor* Target)
	{
		if (Target)
		{
			TargetActors.AddUnique(Target);
		}
	}
};

/**
 * FRTSGameplayAbilityTargetData_LocationTarget
 * 
 * Target data for location-based abilities (move commands, area effects).
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSGameplayAbilityTargetData_LocationTarget : public FGameplayAbilityTargetData
{
	GENERATED_BODY()

public:
	/** Target location */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	FVector TargetLocation;

	/** Direction facing at target */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	FRotator TargetRotation;

	/** Source location (where ability originated) */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Targeting")
	FVector SourceLocation;

	// Required overrides
	virtual bool HasHitResult() const override { return false; }
	virtual bool HasOrigin() const override { return true; }
	virtual FTransform GetOrigin() const override { return FTransform(TargetRotation, SourceLocation); }
	virtual FVector GetEndPoint() const override { return TargetLocation; }
	bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
	virtual UScriptStruct* GetScriptStruct() const override { return StaticStruct(); }
};

template<>
struct TStructOpsTypeTraits<FRTSGameplayAbilityTargetData_MultiTarget> : public TStructOpsTypeTraitsBase2<FRTSGameplayAbilityTargetData_MultiTarget>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};

template<>
struct TStructOpsTypeTraits<FRTSGameplayAbilityTargetData_LocationTarget> : public TStructOpsTypeTraitsBase2<FRTSGameplayAbilityTargetData_LocationTarget>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};

