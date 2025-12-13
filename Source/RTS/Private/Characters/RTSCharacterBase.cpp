// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/RTSCharacterBase.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "GAS/RTSAttributeSet.h"
#include "Components/RTSSelectionComponent.h"
#include "Components/RTSBodyPartComponent.h"
#include "Components/RTSFactionComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

ARTSCharacterBase::ARTSCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create Ability System Component
	AbilitySystemComponent = CreateDefaultSubobject<URTSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// Create Attribute Set
	AttributeSet = CreateDefaultSubobject<URTSAttributeSet>(TEXT("AttributeSet"));

	// Create Selection Component
	SelectionComponent = CreateDefaultSubobject<URTSSelectionComponent>(TEXT("SelectionComponent"));

	// Create Body Part Component (Kenshi-style health system)
	BodyPartComponent = CreateDefaultSubobject<URTSBodyPartComponent>(TEXT("BodyPartComponent"));

	// Create Faction Component
	FactionComponent = CreateDefaultSubobject<URTSFactionComponent>(TEXT("FactionComponent"));

	// Configure replication
	bReplicates = true;
	SetReplicateMovement(true);

	// Configure character movement for RTS
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->bOrientRotationToMovement = true;
		Movement->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
		Movement->bConstrainToPlane = true;
		Movement->bSnapToPlaneAtStart = true;
		
		// Set reasonable movement speed for RTS (Kenshi-style: ~300-400 units/sec)
		// Default Unreal is 600, which is too fast for RTS
		Movement->MaxWalkSpeed = 350.0f;
		
		// Smooth acceleration/deceleration
		Movement->BrakingDecelerationWalking = 2048.0f;
		Movement->GroundFriction = 8.0f;
	}

	// Don't use controller rotation
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

void ARTSCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARTSCharacterBase, bIsDead);
}

void ARTSCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// Initialize ability system
	InitializeAbilitySystem();
	
	// Server: Apply default effects if not already applied (in case PossessedBy wasn't called)
	if (HasAuthority() && !bAbilitySystemInitialized)
	{
		GrantDefaultAbilities();
		ApplyDefaultEffects();
	}
}

void ARTSCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// Server: Initialize ability system and grant abilities
	if (HasAuthority())
	{
		InitializeAbilitySystem();
		GrantDefaultAbilities();
		ApplyDefaultEffects();
	}
}

void ARTSCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	// Client: Initialize ability system
	InitializeAbilitySystem();
}

void ARTSCharacterBase::InitializeAbilitySystem()
{
	if (bAbilitySystemInitialized || !AbilitySystemComponent)
	{
		return;
	}

	// Initialize with owner and avatar
	// For player characters, owner is the PlayerState
	// For AI, owner is the character itself
	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	// Bind to attribute change delegates
	if (AttributeSet)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			AttributeSet->GetHealthAttribute()).AddUObject(this, &ARTSCharacterBase::OnHealthAttributeChanged);
		
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			AttributeSet->GetStaminaAttribute()).AddUObject(this, &ARTSCharacterBase::OnStaminaAttributeChanged);
	}

	bAbilitySystemInitialized = true;
}

void ARTSCharacterBase::GrantDefaultAbilities()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}

	AbilitySystemComponent->GrantAbilities(DefaultAbilities);
}

void ARTSCharacterBase::ApplyDefaultEffects()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("ApplyDefaultEffects: No authority or no ASC. HasAuthority: %s, ASC: %s"), 
			HasAuthority() ? TEXT("Yes") : TEXT("No"),
			AbilitySystemComponent ? TEXT("Yes") : TEXT("No"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("ApplyDefaultEffects: Applying %d effects"), DefaultEffects.Num());
	AbilitySystemComponent->ApplyInitialEffects(DefaultEffects);
}

UAbilitySystemComponent* ARTSCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

// ============================================
// ATTRIBUTE ACCESSORS
// ============================================

float ARTSCharacterBase::GetHealth() const
{
	if (AttributeSet)
	{
		return AttributeSet->GetHealth();
	}
	return 0.0f;
}

float ARTSCharacterBase::GetMaxHealth() const
{
	if (AttributeSet)
	{
		return AttributeSet->GetMaxHealth();
	}
	return 0.0f;
}

float ARTSCharacterBase::GetHealthPercent() const
{
	float MaxHP = GetMaxHealth();
	if (MaxHP > 0.0f)
	{
		return GetHealth() / MaxHP;
	}
	return 0.0f;
}

float ARTSCharacterBase::GetStamina() const
{
	if (AttributeSet)
	{
		return AttributeSet->GetStamina();
	}
	return 0.0f;
}

float ARTSCharacterBase::GetMaxStamina() const
{
	if (AttributeSet)
	{
		return AttributeSet->GetMaxStamina();
	}
	return 0.0f;
}

float ARTSCharacterBase::GetStaminaPercent() const
{
	float MaxSP = GetMaxStamina();
	if (MaxSP > 0.0f)
	{
		return GetStamina() / MaxSP;
	}
	return 0.0f;
}

// ============================================
// COMBAT
// ============================================

void ARTSCharacterBase::ApplyDamage(float DamageAmount, AActor* DamageCauser)
{
	if (!AbilitySystemComponent || bIsDead || DamageAmount <= 0.0f)
	{
		return;
	}

	// Create damage effect
	if (DamageEffect)
	{
		FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
		ContextHandle.AddSourceObject(DamageCauser);

		FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(DamageEffect, 1.0f, ContextHandle);
		if (SpecHandle.IsValid())
		{
			// Set the damage magnitude
			SpecHandle.Data.Get()->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), DamageAmount);
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
	else
	{
		// Fallback: directly modify health (not recommended, use effects)
		if (AttributeSet)
		{
			float NewHealth = AttributeSet->GetHealth() - DamageAmount;
			AttributeSet->SetHealth(FMath::Max(0.0f, NewHealth));
		}
	}
}

void ARTSCharacterBase::ApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level)
{
	if (!AbilitySystemComponent || !EffectClass)
	{
		return;
	}

	FGameplayEffectContextHandle ContextHandle = AbilitySystemComponent->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(EffectClass, Level, ContextHandle);
	if (SpecHandle.IsValid())
	{
		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

// ============================================
// ATTRIBUTE CHANGE HANDLERS
// ============================================

void ARTSCharacterBase::OnHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	// Broadcast to Blueprints and UI
	OnHealthChanged.Broadcast(Data.NewValue, Data.OldValue, GetMaxHealth());

	// Check for death
	if (Data.NewValue <= 0.0f && !bIsDead)
	{
		HandleDeath();
	}
}

void ARTSCharacterBase::OnStaminaAttributeChanged(const FOnAttributeChangeData& Data)
{
	// Broadcast to Blueprints and UI
	OnStaminaChanged.Broadcast(Data.NewValue, Data.OldValue, GetMaxStamina());
}

// ============================================
// DEATH
// ============================================

void ARTSCharacterBase::HandleDeath()
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;

	// Cancel all abilities
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->CancelAllAbilities();

		// Add death tags
		AbilitySystemComponent->AddLooseGameplayTags(DeathTags);
	}

	// Disable movement
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->DisableMovement();
		Movement->StopMovementImmediately();
	}

	// Disable collision
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Broadcast death event
	OnDeath.Broadcast(this);

	// Play death animation / ragdoll (can be extended in child classes)
}

void ARTSCharacterBase::OnRep_IsDead()
{
	if (bIsDead)
	{
		// Client-side death handling
		HandleDeath();
	}
}

int32 ARTSCharacterBase::GetFactionID() const
{
	if (FactionComponent)
	{
		return FactionComponent->GetFactionID();
	}
	return 0;
}

