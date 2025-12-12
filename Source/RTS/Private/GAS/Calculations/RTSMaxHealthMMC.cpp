// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Calculations/RTSMaxHealthMMC.h"
#include "GAS/RTSAttributeSet.h"
#include "AbilitySystemComponent.h"

URTSMaxHealthMMC::URTSMaxHealthMMC()
{
	// Capture Toughness from the target
	ToughnessDef.AttributeToCapture = URTSAttributeSet::GetToughnessAttribute();
	ToughnessDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	ToughnessDef.bSnapshot = false;

	RelevantAttributesToCapture.Add(ToughnessDef);
}

float URTSMaxHealthMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	// Gather tags
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;

	// Get Toughness
	float Toughness = 0.0f;
	GetCapturedAttributeMagnitude(ToughnessDef, Spec, EvaluationParameters, Toughness);
	Toughness = FMath::Max(0.0f, Toughness);

	// Calculate MaxHealth
	// Base: 50, +1 HP per point of Toughness
	// At 0 Toughness: 50 HP
	// At 50 Toughness: 100 HP
	// At 100 Toughness: 150 HP
	const float BaseHealth = 50.0f;
	const float HealthPerToughness = 1.0f;

	float MaxHealth = BaseHealth + (Toughness * HealthPerToughness);
	
	return MaxHealth;
}

