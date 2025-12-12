// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSAttributeSet.h"
#include "GAS/RTSGameplayEffectContext.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemComponent.h"

URTSAttributeSet::URTSAttributeSet()
{
	// Initialize Vital attributes
	InitHealth(100.0f);
	InitMaxHealth(100.0f);
	InitStamina(100.0f);
	InitMaxStamina(100.0f);

	// Initialize Base Stats (Kenshi-style - start low, train to improve)
	InitStrength(1.0f);
	InitToughness(1.0f);
	InitDexterity(1.0f);
	InitAthletics(1.0f);

	// Initialize Combat Skills
	InitMeleeAttack(1.0f);
	InitMeleeDefense(1.0f);
	InitDodge(1.0f);

	// Initialize Derived Combat attributes
	InitMeleeDamage(10.0f);
	InitDefense(0.0f);
	InitAttackSpeed(1.0f);
	InitMovementSpeed(1.0f);

	// Initialize Meta attributes
	InitIncomingDamage(0.0f);
	InitIncomingXP(0.0f);
}

void URTSAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Vital attributes
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);

	// Base Stats
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Toughness, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Dexterity, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Athletics, COND_None, REPNOTIFY_Always);

	// Combat Skills
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MeleeAttack, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MeleeDefense, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Dodge, COND_None, REPNOTIFY_Always);

	// Derived Combat attributes
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MeleeDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, Defense, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, AttackSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(URTSAttributeSet, MovementSpeed, COND_None, REPNOTIFY_Always);
}

void URTSAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	ClampAttribute(Attribute, NewValue);
}

void URTSAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// Get context
	FGameplayEffectContextHandle ContextHandle = Data.EffectSpec.GetContext();
	UAbilitySystemComponent* Source = ContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	// Try to get our custom context
	FRTSGameplayEffectContext* RTSContext = nullptr;
	if (ContextHandle.IsValid())
	{
		RTSContext = static_cast<FRTSGameplayEffectContext*>(ContextHandle.Get());
	}

	// Get target actor
	AActor* TargetActor = nullptr;
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		TargetActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
	}

	// ============================================
	// HANDLE INCOMING DAMAGE
	// ============================================

	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		float LocalIncomingDamage = GetIncomingDamage();
		SetIncomingDamage(0.0f); // Reset meta attribute

		if (LocalIncomingDamage > 0.0f)
		{
			// Apply critical hit multiplier if applicable
			if (RTSContext && RTSContext->IsCriticalHit())
			{
				LocalIncomingDamage *= RTSContext->GetCriticalMultiplier();
			}

			// Apply block reduction if applicable
			if (RTSContext && RTSContext->IsBlocked())
			{
				LocalIncomingDamage *= (1.0f - RTSContext->GetBlockedReduction());
			}

			// Check for dodge - if dodged, no damage
			if (RTSContext && RTSContext->IsDodged())
			{
				LocalIncomingDamage = 0.0f;
			}

			// Apply damage to health
			if (LocalIncomingDamage > 0.0f)
			{
				float NewHealth = GetHealth() - LocalIncomingDamage;
				SetHealth(FMath::Clamp(NewHealth, 0.0f, GetMaxHealth()));

				// Grant Toughness XP for taking damage (Kenshi-style)
				// Taking damage trains Toughness
				float ToughnessXP = LocalIncomingDamage * 0.01f; // 1% of damage as XP
				SetToughness(GetToughness() + ToughnessXP);
			}
		}
	}

	// ============================================
	// HANDLE INCOMING XP (for skill training)
	// ============================================

	if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
	{
		float LocalXP = GetIncomingXP();
		SetIncomingXP(0.0f); // Reset meta attribute

		// XP can be routed to different skills based on tags
		// This is handled by specific GameplayEffects
	}

	// ============================================
	// CLAMP VALUES
	// ============================================

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}

	if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
	{
		SetStamina(FMath::Clamp(GetStamina(), 0.0f, GetMaxStamina()));
	}

	// Clamp skills to max 100
	if (Data.EvaluatedData.Attribute == GetStrengthAttribute())
	{
		SetStrength(FMath::Clamp(GetStrength(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetToughnessAttribute())
	{
		SetToughness(FMath::Clamp(GetToughness(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetDexterityAttribute())
	{
		SetDexterity(FMath::Clamp(GetDexterity(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetAthleticsAttribute())
	{
		SetAthletics(FMath::Clamp(GetAthletics(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetMeleeAttackAttribute())
	{
		SetMeleeAttack(FMath::Clamp(GetMeleeAttack(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetMeleeDefenseAttribute())
	{
		SetMeleeDefense(FMath::Clamp(GetMeleeDefense(), 0.0f, 100.0f));
	}
	if (Data.EvaluatedData.Attribute == GetDodgeAttribute())
	{
		SetDodge(FMath::Clamp(GetDodge(), 0.0f, 100.0f));
	}
}

void URTSAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
	else if (Attribute == GetMaxHealthAttribute() || Attribute == GetMaxStaminaAttribute())
	{
		NewValue = FMath::Max(NewValue, 1.0f);
	}
	else if (Attribute == GetAttackSpeedAttribute() || Attribute == GetMovementSpeedAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.1f);
	}
	else if (Attribute == GetDefenseAttribute() || Attribute == GetMeleeDamageAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.0f);
	}
	// Base stats and skills capped at 100
	else if (Attribute == GetStrengthAttribute() || Attribute == GetToughnessAttribute() ||
			 Attribute == GetDexterityAttribute() || Attribute == GetAthleticsAttribute() ||
			 Attribute == GetMeleeAttackAttribute() || Attribute == GetMeleeDefenseAttribute() ||
			 Attribute == GetDodgeAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, 100.0f);
	}
}

// ============================================
// REPLICATION CALLBACKS - Vital
// ============================================

void URTSAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Health, OldHealth);
}

void URTSAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MaxHealth, OldMaxHealth);
}

void URTSAttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Stamina, OldStamina);
}

void URTSAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MaxStamina, OldMaxStamina);
}

// ============================================
// REPLICATION CALLBACKS - Base Stats
// ============================================

void URTSAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldStrength)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Strength, OldStrength);
}

void URTSAttributeSet::OnRep_Toughness(const FGameplayAttributeData& OldToughness)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Toughness, OldToughness);
}

void URTSAttributeSet::OnRep_Dexterity(const FGameplayAttributeData& OldDexterity)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Dexterity, OldDexterity);
}

void URTSAttributeSet::OnRep_Athletics(const FGameplayAttributeData& OldAthletics)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Athletics, OldAthletics);
}

// ============================================
// REPLICATION CALLBACKS - Combat Skills
// ============================================

void URTSAttributeSet::OnRep_MeleeAttack(const FGameplayAttributeData& OldMeleeAttack)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MeleeAttack, OldMeleeAttack);
}

void URTSAttributeSet::OnRep_MeleeDefense(const FGameplayAttributeData& OldMeleeDefense)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MeleeDefense, OldMeleeDefense);
}

void URTSAttributeSet::OnRep_Dodge(const FGameplayAttributeData& OldDodge)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Dodge, OldDodge);
}

// ============================================
// REPLICATION CALLBACKS - Derived Combat
// ============================================

void URTSAttributeSet::OnRep_MeleeDamage(const FGameplayAttributeData& OldMeleeDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MeleeDamage, OldMeleeDamage);
}

void URTSAttributeSet::OnRep_Defense(const FGameplayAttributeData& OldDefense)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, Defense, OldDefense);
}

void URTSAttributeSet::OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, AttackSpeed, OldAttackSpeed);
}

void URTSAttributeSet::OnRep_MovementSpeed(const FGameplayAttributeData& OldMovementSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URTSAttributeSet, MovementSpeed, OldMovementSpeed);
}

