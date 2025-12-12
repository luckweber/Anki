// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "RTSMeleeDamageMMC.generated.h"

/**
 * URTSMeleeDamageMMC
 * 
 * Modifier Magnitude Calculation for MeleeDamage.
 * 
 * MeleeDamage is calculated based on Strength and MeleeAttack skill (Kenshi-style):
 * MeleeDamage = BaseDamage + (Strength * 0.1) + (MeleeAttack * 0.2)
 * 
 * Strength provides raw damage bonus.
 * MeleeAttack skill provides technique bonus.
 */
UCLASS()
class RTS_API URTSMeleeDamageMMC : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	URTSMeleeDamageMMC();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

protected:
	/** Capture definition for Strength */
	FGameplayEffectAttributeCaptureDefinition StrengthDef;

	/** Capture definition for MeleeAttack skill */
	FGameplayEffectAttributeCaptureDefinition MeleeAttackDef;
};

