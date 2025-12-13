// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Executions/RTSDamageExecution.h"
#include "GAS/RTSAttributeSet.h"
#include "GAS/RTSGameplayTags.h"
#include "AbilitySystemComponent.h"

// Declare attribute capture for static initialization
struct RTSDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(MeleeDamage);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Strength);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Defense);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Toughness);
	DECLARE_ATTRIBUTE_CAPTUREDEF(Health);

	RTSDamageStatics()
	{
		// Source attributes (attacker)
		DEFINE_ATTRIBUTE_CAPTUREDEF(URTSAttributeSet, MeleeDamage, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(URTSAttributeSet, Strength, Source, false);
		
		// Target attributes (defender)
		DEFINE_ATTRIBUTE_CAPTUREDEF(URTSAttributeSet, Defense, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(URTSAttributeSet, Toughness, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(URTSAttributeSet, Health, Target, false);
	}
};

static const RTSDamageStatics& DamageStatics()
{
	static RTSDamageStatics DStatics;
	return DStatics;
}

URTSDamageExecution::URTSDamageExecution()
{
	// Capture source attributes
	RelevantAttributesToCapture.Add(DamageStatics().MeleeDamageDef);
	RelevantAttributesToCapture.Add(DamageStatics().StrengthDef);
	
	// Capture target attributes
	RelevantAttributesToCapture.Add(DamageStatics().DefenseDef);
	RelevantAttributesToCapture.Add(DamageStatics().ToughnessDef);
	RelevantAttributesToCapture.Add(DamageStatics().HealthDef);
}

void URTSDamageExecution::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();

	AActor* SourceActor = SourceASC ? SourceASC->GetAvatarActor() : nullptr;
	AActor* TargetActor = TargetASC ? TargetASC->GetAvatarActor() : nullptr;

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

	// Gather tags from source and target
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;

	// ============================================
	// GET BASE DAMAGE FROM SETBYCALLER
	// ============================================
	
	float BaseDamage = 0.0f;
	
	// Try to get base damage from SetByCaller
	BaseDamage = Spec.GetSetByCallerMagnitude(
		FRTSGameplayTags::Get().Data_Damage, 
		false,  // Don't warn if not found
		0.0f    // Default value
	);

	// ============================================
	// GET SOURCE ATTRIBUTES (Attacker)
	// ============================================

	float SourceMeleeDamage = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().MeleeDamageDef, EvaluationParameters, SourceMeleeDamage);

	float SourceStrength = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().StrengthDef, EvaluationParameters, SourceStrength);

	// ============================================
	// GET TARGET ATTRIBUTES (Defender)
	// ============================================

	float TargetDefense = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().DefenseDef, EvaluationParameters, TargetDefense);

	float TargetToughness = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
		DamageStatics().ToughnessDef, EvaluationParameters, TargetToughness);

	// ============================================
	// CALCULATE FINAL DAMAGE (Kenshi-inspired formula)
	// ============================================

	// Attack power = Base + MeleeDamage, scaled by Strength
	// Strength adds percentage bonus (100 Strength = +100% damage)
	float StrengthMultiplier = 1.0f + (SourceStrength / 100.0f);
	float AttackPower = (BaseDamage + SourceMeleeDamage) * StrengthMultiplier;

	// Defense reduces damage, scaled by Toughness
	// Toughness makes defense more effective (100 Toughness = +100% defense effectiveness)
	float ToughnessMultiplier = 1.0f + (TargetToughness / 100.0f);
	float EffectiveDefense = TargetDefense * ToughnessMultiplier;

	// Final damage = Attack - Defense (minimum 1 damage if attack > 0)
	float FinalDamage = AttackPower - EffectiveDefense;
	
	if (AttackPower > 0.0f)
	{
		FinalDamage = FMath::Max(1.0f, FinalDamage);
	}
	else
	{
		FinalDamage = FMath::Max(0.0f, FinalDamage);
	}

	// ============================================
	// OUTPUT - Apply to IncomingDamage meta attribute
	// ============================================

	if (FinalDamage > 0.0f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				URTSAttributeSet::GetIncomingDamageAttribute(),
				EGameplayModOp::Additive,
				FinalDamage
			)
		);
	}

	// Log for debugging
	UE_LOG(LogTemp, Verbose, 
		TEXT("Damage Calculation: Base=%.1f, MeleeDmg=%.1f, Str=%.1f, Def=%.1f, Tough=%.1f -> Final=%.1f"),
		BaseDamage, SourceMeleeDamage, SourceStrength, TargetDefense, TargetToughness, FinalDamage);
}

