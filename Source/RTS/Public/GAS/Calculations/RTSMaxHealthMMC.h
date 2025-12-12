// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "RTSMaxHealthMMC.generated.h"

/**
 * URTSMaxHealthMMC
 * 
 * Modifier Magnitude Calculation for MaxHealth.
 * 
 * MaxHealth is calculated based on Toughness (Kenshi-style):
 * MaxHealth = BaseHealth + (Toughness * HealthPerToughness)
 * 
 * As Toughness increases from training (getting hit), MaxHealth increases.
 */
UCLASS()
class RTS_API URTSMaxHealthMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	URTSMaxHealthMMC();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Capture definition for Toughness */
	FGameplayEffectAttributeCaptureDefinition ToughnessDef;
};
