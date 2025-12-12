// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "RTSGameplayAbility.generated.h"

/**
 * URTSGameplayAbility
 * 
 * Base class for all RTS gameplay abilities.
 * Provides common functionality for the Kenshi-style combat system.
 */
UCLASS()
class RTS_API URTSGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	URTSGameplayAbility();

	/** Abilities with this set will automatically activate when the input is pressed */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "RTS|Ability")
	FGameplayTag AbilityInputTag;

	/** If true, this ability will activate as soon as it's granted */
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "RTS|Ability")
	bool bActivateOnGranted = false;

	/** Called when the ability is granted to an ASC */
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

protected:
	/** Get the RTS Ability System Component from the owner */
	UFUNCTION(BlueprintCallable, Category = "RTS|Ability")
	class URTSAbilitySystemComponent* GetRTSAbilitySystemComponent() const;

	/** Get the RTS Attribute Set from the owner */
	UFUNCTION(BlueprintCallable, Category = "RTS|Ability")
	class URTSAttributeSet* GetRTSAttributeSet() const;

	/** Get the character that owns this ability */
	UFUNCTION(BlueprintCallable, Category = "RTS|Ability")
	class ARTSCharacterBase* GetRTSCharacter() const;

	/** Apply a gameplay effect to the owner with optional magnitude */
	UFUNCTION(BlueprintCallable, Category = "RTS|Ability")
	FActiveGameplayEffectHandle ApplyEffectToOwner(TSubclassOf<class UGameplayEffect> EffectClass, float Level = 1.0f);

	/** Apply a gameplay effect to a target with optional magnitude */
	UFUNCTION(BlueprintCallable, Category = "RTS|Ability")
	FActiveGameplayEffectHandle ApplyEffectToTarget(AActor* Target, TSubclassOf<class UGameplayEffect> EffectClass, float Level = 1.0f);
};

