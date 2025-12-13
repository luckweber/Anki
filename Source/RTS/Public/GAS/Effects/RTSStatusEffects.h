// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "RTSStatusEffects.generated.h"

/**
 * UGE_Bleeding
 * 
 * GameplayEffect for bleeding status.
 * Applies periodic damage and tags the character as bleeding.
 */
UCLASS()
class RTS_API UGE_Bleeding : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_Bleeding();
	
	virtual void PostInitProperties() override;
};

/**
 * UGE_KnockedOut
 * 
 * GameplayEffect for knocked out status.
 * Prevents actions and applies KO state tag.
 */
UCLASS()
class RTS_API UGE_KnockedOut : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_KnockedOut();
	
	virtual void PostInitProperties() override;
};

/**
 * UGE_Stunned
 * 
 * GameplayEffect for stun status.
 * Short duration inability to act.
 */
UCLASS()
class RTS_API UGE_Stunned : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_Stunned();
	
	virtual void PostInitProperties() override;
};

/**
 * UGE_Recovering
 * 
 * GameplayEffect for recovery state.
 * Applied when waking up from KO, reduces stats temporarily.
 */
UCLASS()
class RTS_API UGE_Recovering : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_Recovering();
	
	virtual void PostInitProperties() override;
};

/**
 * UGE_LimbDamaged
 * 
 * GameplayEffect applied when a limb is damaged.
 * Reduces relevant stats based on limb type.
 */
UCLASS()
class RTS_API UGE_LimbDamaged_Arm : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_LimbDamaged_Arm();
};

UCLASS()
class RTS_API UGE_LimbDamaged_Leg : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_LimbDamaged_Leg();
};

/**
 * UGE_Bandaged
 * 
 * GameplayEffect for bandaged status.
 * Stops bleeding and provides slow healing.
 */
UCLASS()
class RTS_API UGE_Bandaged : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_Bandaged();
};

