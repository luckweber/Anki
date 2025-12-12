// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Calculations/RTSMeleeDamageMMC.h"
#include "GAS/RTSAttributeSet.h"
#include "AbilitySystemComponent.h"

URTSMeleeDamageMMC::URTSMeleeDamageMMC()
{
	// Capture Strength from the source
	StrengthDef.AttributeToCapture = URTSAttributeSet::GetStrengthAttribute();
	StrengthDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;
	StrengthDef.bSnapshot = false;

	// Capture MeleeAttack skill from the source
	MeleeAttackDef.AttributeToCapture = URTSAttributeSet::GetMeleeAttackAttribute();
	MeleeAttackDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;
	MeleeAttackDef.bSnapshot = false;

	RelevantAttributesToCapture.Add(StrengthDef);
	RelevantAttributesToCapture.Add(MeleeAttackDef);
}

float URTSMeleeDamageMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;

	// Get Strength
	float Strength = 0.0f;
	GetCapturedAttributeMagnitude(StrengthDef, Spec, EvaluationParameters, Strength);
	Strength = FMath::Max(0.0f, Strength);

	// Get MeleeAttack skill
	float MeleeAttack = 0.0f;
	GetCapturedAttributeMagnitude(MeleeAttackDef, Spec, EvaluationParameters, MeleeAttack);
	MeleeAttack = FMath::Max(0.0f, MeleeAttack);

	// Calculate MeleeDamage
	// Base damage: 5
	// +0.1 per Strength point
	// +0.2 per MeleeAttack point
	// At Str 50, MeleeAtk 50: 5 + 5 + 10 = 20 damage
	// At Str 100, MeleeAtk 100: 5 + 10 + 20 = 35 damage
	const float BaseDamage = 5.0f;
	const float DamagePerStrength = 0.1f;
	const float DamagePerMeleeAttack = 0.2f;

	float MeleeDamage = BaseDamage 
		+ (Strength * DamagePerStrength) 
		+ (MeleeAttack * DamagePerMeleeAttack);
	
	return MeleeDamage;
}

