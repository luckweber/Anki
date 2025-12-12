// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"
#include "RTSAbilitySystemGlobals.generated.h"

struct FRTSGameplayEffectContext;

/**
 * URTSAbilitySystemGlobals
 * 
 * Custom AbilitySystemGlobals to register our custom GameplayEffectContext.
 * 
 * IMPORTANT: You must configure this in DefaultGame.ini:
 * 
 * [/Script/GameplayAbilities.AbilitySystemGlobals]
 * AbilitySystemGlobalsClassName="/Script/RTS.RTSAbilitySystemGlobals"
 */
UCLASS()
class RTS_API URTSAbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()

public:
	URTSAbilitySystemGlobals();

	/** Override to return our custom GameplayEffectContext */
	virtual FGameplayEffectContext* AllocGameplayEffectContext() const override;

	/** 
	 * Static helper to get our custom context from a handle.
	 * Returns nullptr if the context is not our custom type.
	 * Note: C++ only - cannot expose raw struct pointers to Blueprint.
	 */
	static FRTSGameplayEffectContext* GetRTSEffectContext(FGameplayEffectContextHandle Handle);
};

