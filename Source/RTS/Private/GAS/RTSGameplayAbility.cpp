// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSGameplayAbility.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "GAS/RTSAttributeSet.h"
#include "Characters/RTSCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

URTSGameplayAbility::URTSGameplayAbility()
{
	// Default settings for RTS abilities
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	
	// By default, abilities can be activated while others are active
	// Individual abilities can override this
	bRetriggerInstancedAbility = true;
}

void URTSGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	// Auto-activate if configured
	if (bActivateOnGranted && ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle, false);
	}
}

URTSAbilitySystemComponent* URTSGameplayAbility::GetRTSAbilitySystemComponent() const
{
	return Cast<URTSAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo());
}

URTSAttributeSet* URTSGameplayAbility::GetRTSAttributeSet() const
{
	if (URTSAbilitySystemComponent* ASC = GetRTSAbilitySystemComponent())
	{
		return const_cast<URTSAttributeSet*>(ASC->GetSet<URTSAttributeSet>());
	}
	return nullptr;
}

ARTSCharacterBase* URTSGameplayAbility::GetRTSCharacter() const
{
	return Cast<ARTSCharacterBase>(GetAvatarActorFromActorInfo());
}

FActiveGameplayEffectHandle URTSGameplayAbility::ApplyEffectToOwner(TSubclassOf<UGameplayEffect> EffectClass, float Level)
{
	if (!EffectClass)
	{
		return FActiveGameplayEffectHandle();
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC)
	{
		return FActiveGameplayEffectHandle();
	}

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectClass, Level, ContextHandle);
	if (SpecHandle.IsValid())
	{
		return ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}

	return FActiveGameplayEffectHandle();
}

FActiveGameplayEffectHandle URTSGameplayAbility::ApplyEffectToTarget(AActor* Target, TSubclassOf<UGameplayEffect> EffectClass, float Level)
{
	if (!Target || !EffectClass)
	{
		return FActiveGameplayEffectHandle();
	}

	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();

	if (!TargetASC || !SourceASC)
	{
		return FActiveGameplayEffectHandle();
	}

	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	
	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(EffectClass, Level, ContextHandle);
	if (SpecHandle.IsValid())
	{
		return SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
	}

	return FActiveGameplayEffectHandle();
}

