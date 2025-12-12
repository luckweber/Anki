// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "RTSAbilitySystemComponent.generated.h"

/**
 * URTSAbilitySystemComponent
 * 
 * Custom Ability System Component for the RTS game.
 * Handles abilities, attributes, and gameplay effects for characters.
 * Configured for multiplayer replication with Mixed mode.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	URTSAbilitySystemComponent();

	/** Initialize the ASC with owner and avatar actors */
	void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor);

	/** Grant a set of abilities to this ASC */
	UFUNCTION(BlueprintCallable, Category = "RTS|Abilities")
	void GrantAbilities(const TArray<TSubclassOf<class UGameplayAbility>>& Abilities);

	/** Remove all granted abilities */
	void ClearAllAbilities();

	/** Apply initial gameplay effects (like setting default attribute values) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Effects")
	void ApplyInitialEffects(const TArray<TSubclassOf<class UGameplayEffect>>& Effects);

	/** Check if the ASC has been initialized */
	UFUNCTION(BlueprintCallable, Category = "RTS|Abilities")
	bool IsInitialized() const { return bAbilitiesInitialized; }

protected:
	/** Track if abilities have been initialized */
	bool bAbilitiesInitialized = false;

	/** Handles granted by this component - used for cleanup */
	UPROPERTY()
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
};

