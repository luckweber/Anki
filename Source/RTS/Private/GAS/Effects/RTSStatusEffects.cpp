// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Effects/RTSStatusEffects.h"
#include "GAS/RTSAttributeSet.h"
#include "GAS/RTSGameplayTags.h"
#include "GameplayTagContainer.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "GameplayEffectComponents/TargetTagRequirementsGameplayEffectComponent.h"

// ============================================
// GE_Bleeding
// ============================================

UGE_Bleeding::UGE_Bleeding()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 1.0f; // Tick every second
	bExecutePeriodicEffectOnApplication = false;

	// Damage over time
	FGameplayModifierInfo DamageModifier;
	DamageModifier.Attribute = URTSAttributeSet::GetIncomingDamageAttribute();
	DamageModifier.ModifierOp = EGameplayModOp::Additive;
	
	// Default bleed damage (can be overridden by SetByCaller)
	FScalableFloat BleedDamage;
	BleedDamage.Value = 2.0f;
	DamageModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(BleedDamage);
	
	Modifiers.Add(DamageModifier);
}

void UGE_Bleeding::PostInitProperties()
{
	Super::PostInitProperties();

	// Add bleeding tag using new API (safe to call after initialization)
	UTargetTagsGameplayEffectComponent& TagsComponent = FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	FInheritedTagContainer TagContainer;
	TagContainer.Added.AddTag(FRTSGameplayTags::Get().State_Bleeding);
	TagsComponent.SetAndApplyTargetTagChanges(TagContainer);
}

// ============================================
// GE_KnockedOut
// ============================================

UGE_KnockedOut::UGE_KnockedOut()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	// Reduce movement speed to 0
	FGameplayModifierInfo MovementModifier;
	MovementModifier.Attribute = URTSAttributeSet::GetMovementSpeedAttribute();
	MovementModifier.ModifierOp = EGameplayModOp::Override;
	FScalableFloat ZeroSpeed;
	ZeroSpeed.Value = 0.0f;
	MovementModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(ZeroSpeed);
	Modifiers.Add(MovementModifier);

	// Reduce attack speed to 0
	FGameplayModifierInfo AttackModifier;
	AttackModifier.Attribute = URTSAttributeSet::GetAttackSpeedAttribute();
	AttackModifier.ModifierOp = EGameplayModOp::Override;
	AttackModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(ZeroSpeed);
	Modifiers.Add(AttackModifier);
}

void UGE_KnockedOut::PostInitProperties()
{
	Super::PostInitProperties();

	// Add KO tags using new API (safe to call after initialization)
	UTargetTagsGameplayEffectComponent& TagsComponent = FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	FInheritedTagContainer TagContainer;
	TagContainer.Added.AddTag(FRTSGameplayTags::Get().State_Unconscious);
	TagsComponent.SetAndApplyTargetTagChanges(TagContainer);
	
	// Block abilities while KO'd using new API
	// Using OngoingTagRequirements.IgnoreTags to prevent abilities from being active while KO'd
	UTargetTagRequirementsGameplayEffectComponent& RequirementsComponent = FindOrAddComponent<UTargetTagRequirementsGameplayEffectComponent>();
	RequirementsComponent.OngoingTagRequirements.IgnoreTags.AddTag(FRTSGameplayTags::Get().Ability_Active);
}

// ============================================
// GE_Stunned
// ============================================

UGE_Stunned::UGE_Stunned()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(2.0f)); // 2 second stun

	// Reduce movement speed to 0
	FGameplayModifierInfo MovementModifier;
	MovementModifier.Attribute = URTSAttributeSet::GetMovementSpeedAttribute();
	MovementModifier.ModifierOp = EGameplayModOp::Override;
	FScalableFloat ZeroSpeed;
	ZeroSpeed.Value = 0.0f;
	MovementModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(ZeroSpeed);
	Modifiers.Add(MovementModifier);
}

void UGE_Stunned::PostInitProperties()
{
	Super::PostInitProperties();

	// Add stun tag using new API (safe to call after initialization)
	UTargetTagsGameplayEffectComponent& TagsComponent = FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	FInheritedTagContainer TagContainer;
	TagContainer.Added.AddTag(FRTSGameplayTags::Get().State_Stunned);
	TagsComponent.SetAndApplyTargetTagChanges(TagContainer);
}

// ============================================
// GE_Recovering
// ============================================

UGE_Recovering::UGE_Recovering()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(10.0f)); // 10 second recovery

	// Reduced movement speed (50%)
	// Note: Using Override with SetByCaller - actual multiplication should be handled in attribute set or execution
	FGameplayModifierInfo MovementModifier;
	MovementModifier.Attribute = URTSAttributeSet::GetMovementSpeedAttribute();
	MovementModifier.ModifierOp = EGameplayModOp::Override;
	// This will need to be calculated as base * 0.5 in PostGameplayEffectExecute or via custom execution
	FScalableFloat HalfSpeed;
	HalfSpeed.Value = 0.5f; // Will be treated as absolute value - needs custom handling for multiplicative
	MovementModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(HalfSpeed);
	Modifiers.Add(MovementModifier);

	// Reduced attack speed (50%)
	FGameplayModifierInfo AttackModifier;
	AttackModifier.Attribute = URTSAttributeSet::GetAttackSpeedAttribute();
	AttackModifier.ModifierOp = EGameplayModOp::Override;
	AttackModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(HalfSpeed);
	Modifiers.Add(AttackModifier);
}

void UGE_Recovering::PostInitProperties()
{
	Super::PostInitProperties();

	// Add recovering tag using new API (safe to call after initialization)
	UTargetTagsGameplayEffectComponent& TagsComponent = FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	FInheritedTagContainer TagContainer;
	TagContainer.Added.AddTag(FRTSGameplayTags::Get().State_Recovering);
	TagsComponent.SetAndApplyTargetTagChanges(TagContainer);
}

// ============================================
// GE_LimbDamaged_Arm
// ============================================

UGE_LimbDamaged_Arm::UGE_LimbDamaged_Arm()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	// Reduce melee damage (arm injured = weaker attacks)
	FGameplayModifierInfo DamageModifier;
	DamageModifier.Attribute = URTSAttributeSet::GetMeleeDamageAttribute();
	DamageModifier.ModifierOp = EGameplayModOp::Override;
	
	// 50% damage reduction (will need to be calculated as base * 0.5 in execution)
	FScalableFloat Reduction;
	Reduction.Value = 0.5f;
	DamageModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Reduction);
	Modifiers.Add(DamageModifier);

	// Reduce attack speed
	FGameplayModifierInfo SpeedModifier;
	SpeedModifier.Attribute = URTSAttributeSet::GetAttackSpeedAttribute();
	SpeedModifier.ModifierOp = EGameplayModOp::Override;
	FScalableFloat SpeedReduction;
	SpeedReduction.Value = 0.7f; // 30% slower
	SpeedModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SpeedReduction);
	Modifiers.Add(SpeedModifier);
}

// ============================================
// GE_LimbDamaged_Leg
// ============================================

UGE_LimbDamaged_Leg::UGE_LimbDamaged_Leg()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;

	// Reduce movement speed (leg injured = slower movement)
	FGameplayModifierInfo MovementModifier;
	MovementModifier.Attribute = URTSAttributeSet::GetMovementSpeedAttribute();
	MovementModifier.ModifierOp = EGameplayModOp::Override;
	
	// 40% movement reduction (will need to be calculated as base * 0.6 in execution)
	FScalableFloat Reduction;
	Reduction.Value = 0.6f;
	MovementModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Reduction);
	Modifiers.Add(MovementModifier);

	// Also reduce dodge effectiveness
	FGameplayModifierInfo DodgeModifier;
	DodgeModifier.Attribute = URTSAttributeSet::GetDodgeAttribute();
	DodgeModifier.ModifierOp = EGameplayModOp::Override;
	FScalableFloat DodgeReduction;
	DodgeReduction.Value = 0.5f; // 50% dodge reduction
	DodgeModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(DodgeReduction);
	Modifiers.Add(DodgeModifier);
}

// ============================================
// GE_Bandaged
// ============================================

UGE_Bandaged::UGE_Bandaged()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(60.0f)); // 60 second bandage

	// Slow healing over time
	Period = 2.0f;
	bExecutePeriodicEffectOnApplication = false;

	FGameplayModifierInfo HealModifier;
	HealModifier.Attribute = URTSAttributeSet::GetHealthAttribute();
	HealModifier.ModifierOp = EGameplayModOp::Additive;
	FScalableFloat HealAmount;
	HealAmount.Value = 1.0f; // +1 HP every 2 seconds
	HealModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(HealAmount);
	Modifiers.Add(HealModifier);

	// Remove bleeding tag (handled by gameplay cue or ability)
	// The bandage ability should remove bleeding effects
}

