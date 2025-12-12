// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "RTSAttributeSet.generated.h"

// Macro to define attribute accessors
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * URTSAttributeSet
 * 
 * Defines all attributes for RTS characters (Kenshi-style).
 * Attributes are automatically replicated in multiplayer.
 * 
 * ATTRIBUTE CATEGORIES:
 * - Vital: Health, Stamina (derived from base stats)
 * - Base Stats: Strength, Toughness, Dexterity, Athletics (train by doing)
 * - Combat Skills: MeleeAttack, MeleeDefense, Dodge (train by fighting)
 * - Derived: MeleeDamage, Defense, MaxHealth, MaxStamina (calculated from base stats)
 * - Meta: IncomingDamage (used for damage calculations, not replicated)
 */
UCLASS()
class RTS_API URTSAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	URTSAttributeSet();

	// Replication
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// Called before attribute changes - can clamp values here
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	// Called after a GameplayEffect executes - can react to changes here
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// ============================================
	// VITAL ATTRIBUTES (Health, Stamina)
	// ============================================

	/** Current Health - when reaches 0, character dies */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Vital", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Health)

	/** Maximum Health - derived from Toughness via MMC */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Vital", ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MaxHealth)

	/** Current Stamina - used for actions like attacking, running */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Vital", ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Stamina)

	/** Maximum Stamina - derived from Athletics via MMC */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Vital", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MaxStamina)

	// ============================================
	// BASE STATS (Kenshi-style - train by doing)
	// ============================================

	/** Strength - increases melee damage, carry capacity. Train: carrying heavy loads, melee combat */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|BaseStats", ReplicatedUsing = OnRep_Strength)
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Strength)

	/** Toughness - increases max health, damage resistance. Train: taking damage, recovering from KO */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|BaseStats", ReplicatedUsing = OnRep_Toughness)
	FGameplayAttributeData Toughness;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Toughness)

	/** Dexterity - increases attack speed, crafting. Train: attacking, crafting */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|BaseStats", ReplicatedUsing = OnRep_Dexterity)
	FGameplayAttributeData Dexterity;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Dexterity)

	/** Athletics - increases max stamina, movement speed. Train: running, swimming */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|BaseStats", ReplicatedUsing = OnRep_Athletics)
	FGameplayAttributeData Athletics;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Athletics)

	// ============================================
	// COMBAT SKILLS (train by fighting)
	// ============================================

	/** Melee Attack skill - increases hit chance and damage. Train: landing hits */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|CombatSkills", ReplicatedUsing = OnRep_MeleeAttack)
	FGameplayAttributeData MeleeAttack;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MeleeAttack)

	/** Melee Defense skill - increases block chance. Train: blocking attacks */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|CombatSkills", ReplicatedUsing = OnRep_MeleeDefense)
	FGameplayAttributeData MeleeDefense;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MeleeDefense)

	/** Dodge skill - chance to evade attacks. Train: dodging */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|CombatSkills", ReplicatedUsing = OnRep_Dodge)
	FGameplayAttributeData Dodge;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Dodge)

	// ============================================
	// DERIVED COMBAT ATTRIBUTES (calculated from base stats)
	// ============================================

	/** Melee damage dealt - derived from Strength + MeleeAttack via MMC */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Combat", ReplicatedUsing = OnRep_MeleeDamage)
	FGameplayAttributeData MeleeDamage;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MeleeDamage)

	/** Defense - reduces incoming damage. From armor + Toughness */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Combat", ReplicatedUsing = OnRep_Defense)
	FGameplayAttributeData Defense;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, Defense)

	/** Attack Speed multiplier (1.0 = normal). Affected by Dexterity */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Combat", ReplicatedUsing = OnRep_AttackSpeed)
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, AttackSpeed)

	/** Movement Speed multiplier (1.0 = normal). Affected by Athletics and leg injuries */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Combat", ReplicatedUsing = OnRep_MovementSpeed)
	FGameplayAttributeData MovementSpeed;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, MovementSpeed)

	// ============================================
	// META ATTRIBUTES (Used for calculations, not replicated)
	// ============================================

	/** Incoming damage - meta attribute used to calculate final damage */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Meta")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, IncomingDamage)

	/** Experience gained - meta attribute for skill training */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Attributes|Meta")
	FGameplayAttributeData IncomingXP;
	ATTRIBUTE_ACCESSORS(URTSAttributeSet, IncomingXP)

protected:
	// Replication callbacks - Vital
	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth);
	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);
	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);
	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);

	// Replication callbacks - Base Stats
	UFUNCTION()
	virtual void OnRep_Strength(const FGameplayAttributeData& OldStrength);
	UFUNCTION()
	virtual void OnRep_Toughness(const FGameplayAttributeData& OldToughness);
	UFUNCTION()
	virtual void OnRep_Dexterity(const FGameplayAttributeData& OldDexterity);
	UFUNCTION()
	virtual void OnRep_Athletics(const FGameplayAttributeData& OldAthletics);

	// Replication callbacks - Combat Skills
	UFUNCTION()
	virtual void OnRep_MeleeAttack(const FGameplayAttributeData& OldMeleeAttack);
	UFUNCTION()
	virtual void OnRep_MeleeDefense(const FGameplayAttributeData& OldMeleeDefense);
	UFUNCTION()
	virtual void OnRep_Dodge(const FGameplayAttributeData& OldDodge);

	// Replication callbacks - Derived Combat
	UFUNCTION()
	virtual void OnRep_MeleeDamage(const FGameplayAttributeData& OldMeleeDamage);
	UFUNCTION()
	virtual void OnRep_Defense(const FGameplayAttributeData& OldDefense);
	UFUNCTION()
	virtual void OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed);
	UFUNCTION()
	virtual void OnRep_MovementSpeed(const FGameplayAttributeData& OldMovementSpeed);

private:
	/** Helper to clamp attribute values */
	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;
};
