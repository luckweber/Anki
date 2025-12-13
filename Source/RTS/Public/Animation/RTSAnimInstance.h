// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RTSAnimInstance.generated.h"

class ARTSCharacterBase;
class UCharacterMovementComponent;

/**
 * URTSAnimInstance
 * 
 * Animation Instance for RTS characters.
 * Provides animation variables based on character movement and state.
 * Fully replicated for multiplayer support.
 */
UCLASS()
class RTS_API URTSAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	URTSAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	// ============================================
	// ANIMATION VARIABLES
	// ============================================

	/** Current movement speed (units/sec) */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	float Speed = 0.0f;

	/** Normalized speed (0-1) based on MaxWalkSpeed */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	float NormalizedSpeed = 0.0f;

	/** Is the character currently moving? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	bool bIsMoving = false;

	/** Is the character in the air? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	bool bIsFalling = false;

	/** Is the character on the ground? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	bool bIsOnGround = true;

	/** Movement direction relative to character forward (in degrees, -180 to 180) */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	float Direction = 0.0f;

	/** Current movement mode */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|Movement")
	TEnumAsByte<EMovementMode> MovementMode = MOVE_Walking;

	/** Is the character dead? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	bool bIsDead = false;

	/** Is the character knocked out? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	bool bIsKnockedOut = false;

	/** Is the character in combat? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	bool bIsInCombat = false;

	/** Current health percentage (0-1) */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	float HealthPercent = 1.0f;

	/** Current stamina percentage (0-1) */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	float StaminaPercent = 1.0f;

	/** Is the character selected? */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Animation|State")
	bool bIsSelected = false;

protected:
	/** Get the RTS character owner */
	ARTSCharacterBase* GetRTSCharacter() const;

	/** Get the character movement component */
	UCharacterMovementComponent* GetCharacterMovement() const;

	/** Update movement-based animation variables */
	void UpdateMovementVariables(float DeltaSeconds);

	/** Update state-based animation variables */
	void UpdateStateVariables();

	/** Calculate movement direction relative to character forward */
	float CalculateDirection(const FVector& Velocity, const FRotator& BaseRotation) const;

private:
	/** Cached reference to the character */
	UPROPERTY()
	ARTSCharacterBase* RTSCharacter = nullptr;

	/** Cached reference to character movement */
	UPROPERTY()
	UCharacterMovementComponent* CharacterMovement = nullptr;
};

