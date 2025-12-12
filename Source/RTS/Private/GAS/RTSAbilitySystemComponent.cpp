// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

URTSAbilitySystemComponent::URTSAbilitySystemComponent()
{
	// Set replication mode for multiplayer
	// Mixed: GameplayEffects replicate, GameplayCues and Tags do not
	// This is recommended for player-controlled characters
	ReplicationMode = EGameplayEffectReplicationMode::Mixed;
}

void URTSAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);
	
	// Bind to ability ended delegate if needed
	// This is useful for tracking ability state
}

void URTSAbilitySystemComponent::GrantAbilities(const TArray<TSubclassOf<UGameplayAbility>>& Abilities)
{
	// Only grant on server
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : Abilities)
	{
		if (AbilityClass)
		{
			FGameplayAbilitySpec AbilitySpec(AbilityClass, 1, INDEX_NONE, GetOwner());
			FGameplayAbilitySpecHandle Handle = GiveAbility(AbilitySpec);
			GrantedAbilityHandles.Add(Handle);
		}
	}

	bAbilitiesInitialized = true;
}

void URTSAbilitySystemComponent::ClearAllAbilities()
{
	// Only clear on server
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (const FGameplayAbilitySpecHandle& Handle : GrantedAbilityHandles)
	{
		ClearAbility(Handle);
	}
	
	GrantedAbilityHandles.Empty();
	bAbilitiesInitialized = false;
}

void URTSAbilitySystemComponent::ApplyInitialEffects(const TArray<TSubclassOf<UGameplayEffect>>& Effects)
{
	// Only apply on server
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	for (const TSubclassOf<UGameplayEffect>& EffectClass : Effects)
	{
		if (EffectClass)
		{
			FGameplayEffectContextHandle ContextHandle = MakeEffectContext();
			ContextHandle.AddSourceObject(GetOwner());
			
			FGameplayEffectSpecHandle SpecHandle = MakeOutgoingSpec(EffectClass, 1, ContextHandle);
			if (SpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
			}
		}
	}
}

