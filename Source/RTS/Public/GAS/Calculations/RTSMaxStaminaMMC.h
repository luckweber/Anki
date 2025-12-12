// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "RTSMaxStaminaMMC.generated.h"

/**
 * URTSMaxStaminaMMC
 * 
 * Modifier Magnitude Calculation for MaxStamina.
 * 
 * MaxStamina is calculated based on Athletics (Kenshi-style):
 * MaxStamina = BaseStamina + (Athletics * StaminaPerAthletics)
 * 
 * As Athletics increases from running, MaxStamina increases.
 */
UCLASS()
class RTS_API URTSMaxStaminaMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	URTSMaxStaminaMMC();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Capture definition for Athletics */
	FGameplayEffectAttributeCaptureDefinition AthleticsDef;
};

