// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSTargetData.h"
#include "Engine/NetSerialization.h"

// ============================================
// FRTSGameplayAbilityTargetData_SingleTarget
// ============================================

bool FRTSGameplayAbilityTargetData_SingleTarget::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	// Serialize actor reference
	AActor* Actor = TargetActor.Get();
	Ar << Actor;
	if (Ar.IsLoading())
	{
		TargetActor = Actor;
	}

	// Serialize hit location
	Ar << HitLocation;

	// Serialize enums as bytes
	uint8 BodyPartByte = static_cast<uint8>(TargetBodyPart);
	uint8 DamageTypeByte = static_cast<uint8>(DamageType);
	Ar << BodyPartByte;
	Ar << DamageTypeByte;

	if (Ar.IsLoading())
	{
		TargetBodyPart = static_cast<ERTSBodyPart>(BodyPartByte);
		DamageType = static_cast<ERTSDamageType>(DamageTypeByte);
	}

	bOutSuccess = true;
	return true;
}

// ============================================
// FRTSGameplayAbilityTargetData_MultiTarget
// ============================================

bool FRTSGameplayAbilityTargetData_MultiTarget::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	// Serialize number of targets
	int32 NumTargets = TargetActors.Num();
	Ar << NumTargets;

	if (Ar.IsLoading())
	{
		TargetActors.SetNum(NumTargets);
	}

	// Serialize each actor
	for (int32 i = 0; i < NumTargets; i++)
	{
		AActor* Actor = TargetActors[i].Get();
		Ar << Actor;
		if (Ar.IsLoading())
		{
			TargetActors[i] = Actor;
		}
	}

	// Serialize other properties
	Ar << OriginLocation;
	Ar << Radius;

	uint8 DamageTypeByte = static_cast<uint8>(DamageType);
	Ar << DamageTypeByte;
	if (Ar.IsLoading())
	{
		DamageType = static_cast<ERTSDamageType>(DamageTypeByte);
	}

	bOutSuccess = true;
	return true;
}

// ============================================
// FRTSGameplayAbilityTargetData_LocationTarget
// ============================================

bool FRTSGameplayAbilityTargetData_LocationTarget::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	Ar << TargetLocation;
	Ar << TargetRotation;
	Ar << SourceLocation;

	bOutSuccess = true;
	return true;
}

