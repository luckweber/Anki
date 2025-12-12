// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Calculations/RTSMaxStaminaMMC.h"
#include "GAS/RTSAttributeSet.h"
#include "AbilitySystemComponent.h"

URTSMaxStaminaMMC::URTSMaxStaminaMMC()
{
	// Capture Athletics from the target
	AthleticsDef.AttributeToCapture = URTSAttributeSet::GetAthleticsAttribute();
	AthleticsDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	AthleticsDef.bSnapshot = false;

	RelevantAttributesToCapture.Add(AthleticsDef);
}

float URTSMaxStaminaMMC::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = SourceTags;
	EvaluationParameters.TargetTags = TargetTags;

	// Get Athletics
	float Athletics = 0.0f;
	GetCapturedAttributeMagnitude(AthleticsDef, Spec, EvaluationParameters, Athletics);
	Athletics = FMath::Max(0.0f, Athletics);

	// Calculate MaxStamina
	// Base: 50, +1 Stamina per point of Athletics
	// At 0 Athletics: 50 Stamina
	// At 50 Athletics: 100 Stamina
	// At 100 Athletics: 150 Stamina
	const float BaseStamina = 50.0f;
	const float StaminaPerAthletics = 1.0f;

	float MaxStamina = BaseStamina + (Athletics * StaminaPerAthletics);
	
	return MaxStamina;
}

