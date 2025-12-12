// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "RTSDamageExecution.generated.h"

/**
 * URTSDamageExecution
 * 
 * Execution Calculation for damage in the RTS combat system.
 * 
 * Calculates final damage based on:
 * - Source: MeleeDamage (or RangedDamage), Strength bonus
 * - Target: Defense, Toughness reduction
 * 
 * Formula (Kenshi-inspired):
 * FinalDamage = (BaseDamage + SourceMeleeDamage) * (1 + Strength/100) - TargetDefense * (1 + Toughness/100)
 * 
 * The result is applied to the target's IncomingDamage meta attribute,
 * which is then processed in RTSAttributeSet::PostGameplayEffectExecute
 */
UCLASS()
class RTS_API URTSDamageExecution : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

public:
	URTSDamageExecution();

	virtual void Execute_Implementation(
		const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

protected:
	/** Capture definitions for attributes we need to read */
	FGameplayEffectAttributeCaptureDefinition SourceMeleeDamageDef;
	FGameplayEffectAttributeCaptureDefinition SourceStrengthDef;
	FGameplayEffectAttributeCaptureDefinition TargetDefenseDef;
	FGameplayEffectAttributeCaptureDefinition TargetToughnessDef;
	FGameplayEffectAttributeCaptureDefinition TargetHealthDef;
};

