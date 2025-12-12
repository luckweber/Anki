// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "RTSGameplayEffects.generated.h"

/**
 * UGE_Damage
 * 
 * GameplayEffect that applies damage to the IncomingDamage meta attribute.
 * The actual health reduction is handled in RTSAttributeSet::PostGameplayEffectExecute
 * 
 * Usage: Apply this effect with SetByCaller magnitude using tag "Data.Damage"
 */
UCLASS()
class RTS_API UGE_Damage : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_Damage();
};

/**
 * UGE_StaminaCost
 * 
 * GameplayEffect that reduces stamina.
 * Used by abilities that consume stamina (attacks, dodges, etc.)
 */
UCLASS()
class RTS_API UGE_StaminaCost : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_StaminaCost();
};

/**
 * UGE_StaminaRegen
 * 
 * GameplayEffect that regenerates stamina over time.
 * Apply this as an infinite effect for passive regeneration.
 */
UCLASS()
class RTS_API UGE_StaminaRegen : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_StaminaRegen();
};

/**
 * UGE_InitializeAttributes
 * 
 * GameplayEffect that sets initial attribute values.
 * Apply this on character spawn/possession.
 */
UCLASS()
class RTS_API UGE_InitializeAttributes : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_InitializeAttributes();
};

/**
 * UGE_HealthRegen
 * 
 * GameplayEffect that regenerates health over time.
 * Slower than stamina regeneration.
 */
UCLASS()
class RTS_API UGE_HealthRegen : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGE_HealthRegen();
};


