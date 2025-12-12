// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSAbilitySystemGlobals.h"
#include "GAS/RTSGameplayEffectContext.h"

URTSAbilitySystemGlobals::URTSAbilitySystemGlobals()
{
}

FGameplayEffectContext* URTSAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	// Return our custom context instead of the default one
	return new FRTSGameplayEffectContext();
}

FRTSGameplayEffectContext* URTSAbilitySystemGlobals::GetRTSEffectContext(FGameplayEffectContextHandle Handle)
{
	FGameplayEffectContext* Context = Handle.Get();
	
	if (Context && Context->GetScriptStruct() == FRTSGameplayEffectContext::StaticStruct())
	{
		return static_cast<FRTSGameplayEffectContext*>(Context);
	}
	
	return nullptr;
}

