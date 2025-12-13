// Copyright Epic Games, Inc. All Rights Reserved.

#include "Animation/RTSAnimInstance.h"
#include "Characters/RTSCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/RTSBodyPartComponent.h"
#include "GAS/RTSAttributeSet.h"
#include "Components/RTSSelectionComponent.h"
#include "Kismet/KismetMathLibrary.h"

URTSAnimInstance::URTSAnimInstance()
{
	Speed = 0.0f;
	NormalizedSpeed = 0.0f;
	bIsMoving = false;
	bIsFalling = false;
	bIsOnGround = true;
	Direction = 0.0f;
	MovementMode = MOVE_Walking;
	bIsDead = false;
	bIsKnockedOut = false;
	bIsInCombat = false;
	HealthPercent = 1.0f;
	StaminaPercent = 1.0f;
	bIsSelected = false;
}

void URTSAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	// Cache character reference
	RTSCharacter = GetRTSCharacter();
	CharacterMovement = GetCharacterMovement();
}

void URTSAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// Update cached references if needed
	if (!RTSCharacter)
	{
		RTSCharacter = GetRTSCharacter();
	}
	if (!CharacterMovement)
	{
		CharacterMovement = GetCharacterMovement();
	}

	// Update animation variables
	UpdateMovementVariables(DeltaSeconds);
	UpdateStateVariables();
}

ARTSCharacterBase* URTSAnimInstance::GetRTSCharacter() const
{
	if (APawn* Pawn = TryGetPawnOwner())
	{
		return Cast<ARTSCharacterBase>(Pawn);
	}
	return nullptr;
}

UCharacterMovementComponent* URTSAnimInstance::GetCharacterMovement() const
{
	if (ARTSCharacterBase* Character = GetRTSCharacter())
	{
		return Character->GetCharacterMovement();
	}
	return nullptr;
}

void URTSAnimInstance::UpdateMovementVariables(float DeltaSeconds)
{
	if (!CharacterMovement || !RTSCharacter)
	{
		// Reset to defaults if no movement component
		Speed = 0.0f;
		NormalizedSpeed = 0.0f;
		bIsMoving = false;
		bIsFalling = false;
		bIsOnGround = true;
		Direction = 0.0f;
		MovementMode = MOVE_Walking;
		return;
	}

	// Get velocity
	FVector Velocity = CharacterMovement->Velocity;
	Speed = Velocity.Size2D(); // Use 2D speed for RTS (top-down)

	// Normalized speed (0-1) based on MaxWalkSpeed
	float MaxSpeed = CharacterMovement->MaxWalkSpeed;
	NormalizedSpeed = MaxSpeed > 0.0f ? FMath::Clamp(Speed / MaxSpeed, 0.0f, 1.0f) : 0.0f;

	// Is moving (with threshold to avoid jitter)
	bIsMoving = Speed > 10.0f;

	// Movement mode
	MovementMode = CharacterMovement->MovementMode;

	// Is falling
	bIsFalling = MovementMode == MOVE_Falling;

	// Is on ground
	bIsOnGround = CharacterMovement->IsMovingOnGround();

	// Calculate direction relative to character forward
	FRotator CharacterRotation = RTSCharacter->GetActorRotation();
	Direction = CalculateDirection(Velocity, CharacterRotation);
}

void URTSAnimInstance::UpdateStateVariables()
{
	if (!RTSCharacter)
	{
		// Reset to defaults if no character
		bIsDead = false;
		bIsKnockedOut = false;
		bIsInCombat = false;
		HealthPercent = 1.0f;
		StaminaPercent = 1.0f;
		bIsSelected = false;
		return;
	}

	// Death state
	bIsDead = !RTSCharacter->IsAlive();

	// Knockout state (from BodyPartComponent)
	if (URTSBodyPartComponent* BodyPartComp = RTSCharacter->GetBodyPartComponent())
	{
		bIsKnockedOut = BodyPartComp->IsKnockedOut();
	}
	else
	{
		bIsKnockedOut = false;
	}

	// Health and Stamina (from AttributeSet)
	if (URTSAttributeSet* AttributeSet = RTSCharacter->GetAttributeSet())
	{
		float Health = AttributeSet->GetHealth();
		float MaxHealth = AttributeSet->GetMaxHealth();
		HealthPercent = MaxHealth > 0.0f ? FMath::Clamp(Health / MaxHealth, 0.0f, 1.0f) : 0.0f;

		float Stamina = AttributeSet->GetStamina();
		float MaxStamina = AttributeSet->GetMaxStamina();
		StaminaPercent = MaxStamina > 0.0f ? FMath::Clamp(Stamina / MaxStamina, 0.0f, 1.0f) : 0.0f;
	}
	else
	{
		HealthPercent = 1.0f;
		StaminaPercent = 1.0f;
	}

	// Selection state
	if (URTSSelectionComponent* SelectionComp = RTSCharacter->GetSelectionComponent())
	{
		bIsSelected = SelectionComp->IsSelected();
	}
	else
	{
		bIsSelected = false;
	}

	// Combat state (TODO: implement combat detection)
	// For now, assume not in combat if not attacking
	bIsInCombat = false;
}

float URTSAnimInstance::CalculateDirection(const FVector& Velocity, const FRotator& BaseRotation) const
{
	if (Velocity.SizeSquared2D() < KINDA_SMALL_NUMBER)
	{
		return 0.0f;
	}

	// Get forward vector of character
	FVector ForwardVector = BaseRotation.Vector();
	ForwardVector.Z = 0.0f;
	ForwardVector.Normalize();

	// Get velocity direction
	FVector VelocityDirection = Velocity;
	VelocityDirection.Z = 0.0f;
	VelocityDirection.Normalize();

	// Calculate angle between forward and velocity
	float DotProduct = FVector::DotProduct(ForwardVector, VelocityDirection);
	float Angle = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(DotProduct, -1.0f, 1.0f)));

	// Determine left/right using cross product
	FVector CrossProduct = FVector::CrossProduct(ForwardVector, VelocityDirection);
	if (CrossProduct.Z < 0.0f)
	{
		Angle = -Angle;
	}

	return Angle;
}

