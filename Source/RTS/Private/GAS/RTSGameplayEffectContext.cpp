// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSGameplayEffectContext.h"
#include "Engine/NetSerialization.h"

bool FRTSGameplayEffectContext::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	// Call parent serialization first
	// This handles: Instigator, EffectCauser, AbilityCD, SourceObject, Actors, HitResult, WorldOrigin
	FGameplayEffectContext::NetSerialize(Ar, Map, bOutSuccess);

	// ============================================
	// SERIALIZE CUSTOM DATA
	// ============================================

	// Use a bitmask for booleans to save bandwidth
	uint8 RepBits = 0;
	if (Ar.IsSaving())
	{
		if (bIsCriticalHit) RepBits |= 1 << 0;
		if (bIsBlocked)     RepBits |= 1 << 1;
		if (bIsDodged)      RepBits |= 1 << 2;
		if (WeaponClass)    RepBits |= 1 << 3;
		if (!HitLocation.IsZero())    RepBits |= 1 << 4;
		if (!AttackDirection.IsZero()) RepBits |= 1 << 5;
	}

	Ar << RepBits;

	// Enums as bytes
	uint8 DamageTypeByte = static_cast<uint8>(DamageType);
	uint8 BodyPartByte = static_cast<uint8>(TargetBodyPart);
	Ar << DamageTypeByte;
	Ar << BodyPartByte;

	// Booleans unpacked from bitmask
	if (Ar.IsLoading())
	{
		bIsCriticalHit = (RepBits & (1 << 0)) != 0;
		bIsBlocked = (RepBits & (1 << 1)) != 0;
		bIsDodged = (RepBits & (1 << 2)) != 0;
		DamageType = static_cast<ERTSDamageType>(DamageTypeByte);
		TargetBodyPart = static_cast<ERTSBodyPart>(BodyPartByte);
	}

	// Floats - only serialize if relevant
	if (bIsCriticalHit)
	{
		Ar << CriticalHitMultiplier;
	}

	if (bIsBlocked)
	{
		Ar << BlockedDamageReduction;
	}

	Ar << KnockbackForce;

	// Weapon class (optional)
	if (RepBits & (1 << 3))
	{
		Ar << WeaponClass;
	}

	// Hit location (optional - only if non-zero)
	if (RepBits & (1 << 4))
	{
		Ar << HitLocation;
	}
	else if (Ar.IsLoading())
	{
		HitLocation = FVector::ZeroVector;
	}

	// Attack direction (optional - only if non-zero)
	if (RepBits & (1 << 5))
	{
		// Serialize as packed direction to save bandwidth
		AttackDirection.NetSerialize(Ar, Map, bOutSuccess);
	}
	else if (Ar.IsLoading())
	{
		AttackDirection = FVector::ZeroVector;
	}

	bOutSuccess = true;
	return true;
}

