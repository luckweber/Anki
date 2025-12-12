// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "RTSCharacterBase.generated.h"

class URTSAbilitySystemComponent;
class URTSAttributeSet;
class URTSSelectionComponent;
class URTSBodyPartComponent;
class URTSFactionComponent;
class UGameplayAbility;
class UGameplayEffect;

// Delegate for attribute changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, float, NewValue, float, OldValue, float, MaxValue);

// Delegate for character death
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterDeath, ARTSCharacterBase*, DeadCharacter);

/**
 * ARTSCharacterBase
 * 
 * Base class for all RTS characters (player units, NPCs, enemies).
 * Integrates with Gameplay Ability System for combat and attributes.
 * Fully replicated for multiplayer support.
 */
UCLASS()
class RTS_API ARTSCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ARTSCharacterBase();

	// ============================================
	// IAbilitySystemInterface
	// ============================================

	/** Returns the Ability System Component */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/** Returns our custom ASC */
	UFUNCTION(BlueprintCallable, Category = "RTS|Abilities")
	URTSAbilitySystemComponent* GetRTSAbilitySystemComponent() const { return AbilitySystemComponent; }

	/** Returns our Attribute Set */
	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	URTSAttributeSet* GetAttributeSet() const { return AttributeSet; }

	/** Returns Selection Component */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	URTSSelectionComponent* GetSelectionComponent() const { return SelectionComponent; }

	/** Returns Body Part Component */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyParts")
	URTSBodyPartComponent* GetBodyPartComponent() const { return BodyPartComponent; }

	/** Returns Faction Component */
	UFUNCTION(BlueprintCallable, Category = "RTS|Faction")
	URTSFactionComponent* GetFactionComponent() const { return FactionComponent; }

	/** Get this character's faction ID */
	UFUNCTION(BlueprintCallable, Category = "RTS|Faction")
	int32 GetFactionID() const;

	// ============================================
	// ATTRIBUTES ACCESSORS
	// ============================================

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetHealth() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetMaxHealth() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetStamina() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetMaxStamina() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	float GetStaminaPercent() const;

	UFUNCTION(BlueprintCallable, Category = "RTS|Attributes")
	bool IsAlive() const { return !bIsDead; }

	// ============================================
	// COMBAT
	// ============================================

	/** Apply damage to this character */
	UFUNCTION(BlueprintCallable, Category = "RTS|Combat")
	void ApplyDamage(float DamageAmount, AActor* DamageCauser);

	/** Apply a gameplay effect to this character */
	UFUNCTION(BlueprintCallable, Category = "RTS|Combat")
	void ApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level = 1.0f);

	// ============================================
	// DELEGATES
	// ============================================

	/** Called when health changes */
	UPROPERTY(BlueprintAssignable, Category = "RTS|Events")
	FOnAttributeChanged OnHealthChanged;

	/** Called when stamina changes */
	UPROPERTY(BlueprintAssignable, Category = "RTS|Events")
	FOnAttributeChanged OnStaminaChanged;

	/** Called when this character dies */
	UPROPERTY(BlueprintAssignable, Category = "RTS|Events")
	FOnCharacterDeath OnDeath;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Default abilities to grant on spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;

	/** Default effects to apply on spawn (e.g., set initial stats) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Abilities")
	TArray<TSubclassOf<UGameplayEffect>> DefaultEffects;

	/** Gameplay effect to apply damage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Combat")
	TSubclassOf<UGameplayEffect> DamageEffect;

	/** Tags to apply when dead */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Combat")
	FGameplayTagContainer DeathTags;

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	// Replication
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** Initialize ability system - called on server and client */
	virtual void InitializeAbilitySystem();

	/** Grant default abilities - server only */
	virtual void GrantDefaultAbilities();

	/** Apply default effects - server only */
	virtual void ApplyDefaultEffects();

	/** Handle death */
	UFUNCTION()
	virtual void HandleDeath();

	/** Called when health attribute changes */
	void OnHealthAttributeChanged(const struct FOnAttributeChangeData& Data);

	/** Called when stamina attribute changes */
	void OnStaminaAttributeChanged(const struct FOnAttributeChangeData& Data);

	// ============================================
	// COMPONENTS
	// ============================================

	/** Ability System Component - handles all GAS functionality */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Abilities", meta = (AllowPrivateAccess = "true"))
	URTSAbilitySystemComponent* AbilitySystemComponent;

	/** Attribute Set - contains all character attributes */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Attributes", meta = (AllowPrivateAccess = "true"))
	URTSAttributeSet* AttributeSet;

	/** Selection Component - handles selection state and visuals */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Selection", meta = (AllowPrivateAccess = "true"))
	URTSSelectionComponent* SelectionComponent;

	/** Body Part Component - handles Kenshi-style body part HP system */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|BodyParts", meta = (AllowPrivateAccess = "true"))
	URTSBodyPartComponent* BodyPartComponent;

	/** Faction Component - handles faction membership and relations */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RTS|Faction", meta = (AllowPrivateAccess = "true"))
	URTSFactionComponent* FactionComponent;

	// ============================================
	// STATE
	// ============================================

	/** Is this character dead? */
	UPROPERTY(ReplicatedUsing = OnRep_IsDead, BlueprintReadOnly, Category = "RTS|State")
	bool bIsDead = false;

	UFUNCTION()
	void OnRep_IsDead();

	/** Has the ability system been initialized? */
	bool bAbilitySystemInitialized = false;
};

