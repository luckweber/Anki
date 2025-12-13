// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Effects/RTSGameplayEffects.h"
#include "GAS/RTSAttributeSet.h"
#include "GAS/RTSGameplayTags.h"
#include "GameplayEffectTypes.h"

// ============================================
// GE_Damage
// ============================================

UGE_Damage::UGE_Damage()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	// Modify IncomingDamage (meta attribute)
	FGameplayModifierInfo DamageModifier;
	DamageModifier.Attribute = URTSAttributeSet::GetIncomingDamageAttribute();
	DamageModifier.ModifierOp = EGameplayModOp::Additive;
	
	// Use SetByCaller for dynamic damage values
	FSetByCallerFloat SetByCaller;
	SetByCaller.DataTag = FRTSGameplayTags::Get().Data_Damage;
	DamageModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SetByCaller);
	
	Modifiers.Add(DamageModifier);
}

// ============================================
// GE_StaminaCost
// ============================================

UGE_StaminaCost::UGE_StaminaCost()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	// Reduce Stamina
	FGameplayModifierInfo StaminaModifier;
	StaminaModifier.Attribute = URTSAttributeSet::GetStaminaAttribute();
	StaminaModifier.ModifierOp = EGameplayModOp::Additive;
	
	// Default stamina cost (can be overridden)
	FScalableFloat StaminaCost;
	StaminaCost.Value = -15.0f; // Negative to reduce
	StaminaModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(StaminaCost);
	
	Modifiers.Add(StaminaModifier);
}

// ============================================
// GE_StaminaRegen
// ============================================

UGE_StaminaRegen::UGE_StaminaRegen()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 0.1f; // Tick every 0.1 seconds
	bExecutePeriodicEffectOnApplication = false;

	// Regenerate Stamina
	FGameplayModifierInfo StaminaModifier;
	StaminaModifier.Attribute = URTSAttributeSet::GetStaminaAttribute();
	StaminaModifier.ModifierOp = EGameplayModOp::Additive;
	
	// Regen 5 stamina per tick (50 per second)
	FScalableFloat RegenAmount;
	RegenAmount.Value = 5.0f;
	StaminaModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(RegenAmount);
	
	Modifiers.Add(StaminaModifier);
}

// ============================================
// GE_InitializeAttributes
// ============================================

UGE_InitializeAttributes::UGE_InitializeAttributes()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	// Set MaxHealth
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetMaxHealthAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 100.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set Health to MaxHealth
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetHealthAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 100.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set MaxStamina
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetMaxStaminaAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 100.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set Stamina to MaxStamina
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetStaminaAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 100.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set MeleeDamage
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetMeleeDamageAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 10.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set Defense
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetDefenseAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 0.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}

	// Set AttackSpeed
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = URTSAttributeSet::GetAttackSpeedAttribute();
		Modifier.ModifierOp = EGameplayModOp::Override;
		FScalableFloat Value;
		Value.Value = 1.0f;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Value);
		Modifiers.Add(Modifier);
	}
}

// ============================================
// GE_HealthRegen
// ============================================

UGE_HealthRegen::UGE_HealthRegen()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 1.0f; // Tick every 1 second (slower than stamina)
	bExecutePeriodicEffectOnApplication = false;

	// Regenerate Health
	FGameplayModifierInfo HealthModifier;
	HealthModifier.Attribute = URTSAttributeSet::GetHealthAttribute();
	HealthModifier.ModifierOp = EGameplayModOp::Additive;
	
	// Regen 1 health per second
	FScalableFloat RegenAmount;
	RegenAmount.Value = 1.0f;
	HealthModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(RegenAmount);
	
	Modifiers.Add(HealthModifier);
}

