// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GAS/RTSGameplayAbility.h"
#include "GA_MeleeAttack.generated.h"

/**
 * UGA_MeleeAttack
 * 
 * Base melee attack ability for RTS characters.
 * Features:
 * - Configurable attack range and angle
 * - Stamina cost
 * - Cooldown
 * - Hit detection via sphere trace
 * - Applies damage via GameplayEffect
 */
UCLASS()
class RTS_API UGA_MeleeAttack : public URTSGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_MeleeAttack();

	/** Actually activate the ability */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	/** Can this ability be activated? */
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

protected:
	// ============================================
	// ATTACK CONFIGURATION
	// ============================================

	/** Range of the melee attack */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	float AttackRange = 200.0f;

	/** Radius of the attack sphere trace */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	float AttackRadius = 50.0f;

	/** Angle in front of character for attack cone (degrees) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	float AttackAngle = 90.0f;

	/** Base damage of the attack (multiplied by MeleeDamage attribute) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	float BaseDamage = 10.0f;

	/** GameplayEffect to apply damage */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	TSubclassOf<class UGameplayEffect> DamageEffect;

	/** GameplayEffect for stamina cost */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	TSubclassOf<class UGameplayEffect> StaminaCostEffect;

	/** Animation montage to play during attack */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	UAnimMontage* AttackMontage;

	/** Time to wait before dealing damage (to sync with animation) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "RTS|Attack")
	float DamageDelay = 0.2f;

	// ============================================
	// INTERNAL
	// ============================================

	/** Perform the actual hit detection and damage */
	UFUNCTION()
	void PerformAttack();

	/** Called when attack animation ends */
	UFUNCTION()
	void OnAttackEnd();

	/** Find targets in attack range */
	TArray<AActor*> FindTargetsInRange() const;

	/** Check if target is within attack angle */
	bool IsTargetInAttackAngle(AActor* Target) const;

	/** Apply damage to a target */
	void ApplyDamageToTarget(AActor* Target);

private:
	/** Timer handle for damage delay */
	FTimerHandle DamageTimerHandle;

	/** Timer handle for attack end */
	FTimerHandle EndTimerHandle;
};

