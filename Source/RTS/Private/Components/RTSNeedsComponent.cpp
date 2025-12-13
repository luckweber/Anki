// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSNeedsComponent.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "Data/RTSNeedsConfigDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemComponent.h"

URTSNeedsComponent::URTSNeedsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void URTSNeedsComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeNeeds();
}

void URTSNeedsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Only tick on server
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// Convert real time to game time
	GameTimeAccumulator += DeltaTime;
	float GameHoursPassed = GameTimeAccumulator / GameTimeScale;
	
	if (GameHoursPassed >= 0.01f) // Process every ~0.01 game hours
	{
		GameTimeAccumulator = 0.0f;
		
		ProcessNeedDecay(GameHoursPassed);
		ProcessSleep(GameHoursPassed);
		ProcessMoodModifiers(DeltaTime); // Real time for mood modifiers
		UpdateMoodFromNeeds();
	}
}

void URTSNeedsComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(URTSNeedsComponent, Hunger);
	DOREPLIFETIME(URTSNeedsComponent, Fatigue);
	DOREPLIFETIME(URTSNeedsComponent, Morale);
	DOREPLIFETIME(URTSNeedsComponent, Blood);
	DOREPLIFETIME(URTSNeedsComponent, SleepData);
}

void URTSNeedsComponent::InitializeNeeds()
{
	Hunger = FRTSNeedValue(ERTSNeedType::Hunger, 100.0f, HungerDecayRate);
	Hunger.CurrentValue = InitialHunger;

	Fatigue = FRTSNeedValue(ERTSNeedType::Fatigue, 100.0f, FatigueDecayRate);
	Fatigue.CurrentValue = InitialFatigue;

	Morale = FRTSNeedValue(ERTSNeedType::Morale, 100.0f, 0.0f); // No natural decay
	Morale.CurrentValue = InitialMorale;

	Blood = FRTSNeedValue(ERTSNeedType::Blood, 100.0f, 0.0f); // Only lost from injuries
	Blood.CurrentValue = 100.0f;

	PreviousHungerState = Hunger.GetState();
	PreviousFatigueState = Fatigue.GetState();
	PreviousMoodState = GetMoodState();
}

// ============================================
// HUNGER
// ============================================

void URTSNeedsComponent::Feed(float Amount)
{
	if (!bEnableHunger)
	{
		return;
	}

	float OldValue = Hunger.CurrentValue;
	Hunger.Add(Amount);
	
	NotifyNeedChanged(ERTSNeedType::Hunger, OldValue, Hunger.CurrentValue);

	// Eating good food can boost morale
	if (Amount >= 20.0f)
	{
		AddMoodModifier(FName("AteWell"), FText::FromString("Ate a good meal"), 5.0f, 3600.0f);
	}
}

// ============================================
// FATIGUE
// ============================================

void URTSNeedsComponent::Rest(float Amount)
{
	if (!bEnableFatigue)
	{
		return;
	}

	float OldValue = Fatigue.CurrentValue;
	Fatigue.Add(Amount);
	
	NotifyNeedChanged(ERTSNeedType::Fatigue, OldValue, Fatigue.CurrentValue);
}

// ============================================
// SLEEP
// ============================================

void URTSNeedsComponent::StartSleep(bool bInBed, float BedQuality)
{
	if (SleepData.bIsSleeping)
	{
		return;
	}

	SleepData.StartSleep(GetWorld()->GetTimeSeconds(), bInBed, BedQuality);
	
	// Pause hunger decay while sleeping (reduced rate)
	Hunger.DecayRate = HungerDecayRate * 0.5f;
	
	OnSleepStateChanged.Broadcast(true);
}

void URTSNeedsComponent::StopSleep()
{
	if (!SleepData.bIsSleeping)
	{
		return;
	}

	SleepData.EndSleep();
	
	// Restore normal hunger decay
	Hunger.DecayRate = HungerDecayRate;
	
	// Good sleep mood boost
	if (SleepData.TotalSleepTime >= 6.0f) // 6+ hours
	{
		AddMoodModifier(FName("WellRested"), FText::FromString("Well Rested"), 10.0f, 7200.0f);
	}
	
	OnSleepStateChanged.Broadcast(false);
}

// ============================================
// MORALE
// ============================================

ERTSMoodState URTSNeedsComponent::GetMoodState() const
{
	float Percent = Morale.GetPercent();
	if (Percent >= 90.0f) return ERTSMoodState::Ecstatic;
	if (Percent >= 70.0f) return ERTSMoodState::Happy;
	if (Percent >= 50.0f) return ERTSMoodState::Content;
	if (Percent >= 30.0f) return ERTSMoodState::Neutral;
	if (Percent >= 15.0f) return ERTSMoodState::Unhappy;
	if (Percent >= 5.0f) return ERTSMoodState::Miserable;
	return ERTSMoodState::BrokenSpirit;
}

void URTSNeedsComponent::AddMoodModifier(FName ModifierID, FText Description, float MoodChange, float Duration)
{
	// Remove existing modifier with same ID
	RemoveMoodModifier(ModifierID);
	
	FRTSMoodModifier Modifier(ModifierID, Description, MoodChange, Duration);
	MoodModifiers.Add(Modifier);
	
	// Apply immediate mood change
	float OldMorale = Morale.CurrentValue;
	Morale.Add(MoodChange);
	
	OnMoodChanged.Broadcast(OldMorale, Morale.CurrentValue);
}

void URTSNeedsComponent::RemoveMoodModifier(FName ModifierID)
{
	for (int32 i = MoodModifiers.Num() - 1; i >= 0; i--)
	{
		if (MoodModifiers[i].ModifierID == ModifierID)
		{
			// Remove mood effect
			float OldMorale = Morale.CurrentValue;
			Morale.Remove(MoodModifiers[i].MoodChange);
			MoodModifiers.RemoveAt(i);
			
			OnMoodChanged.Broadcast(OldMorale, Morale.CurrentValue);
			break;
		}
	}
}

bool URTSNeedsComponent::HasMoodModifier(FName ModifierID) const
{
	for (const FRTSMoodModifier& Modifier : MoodModifiers)
	{
		if (Modifier.ModifierID == ModifierID)
		{
			return true;
		}
	}
	return false;
}

void URTSNeedsComponent::BoostMorale(float Amount)
{
	float OldMorale = Morale.CurrentValue;
	Morale.Add(Amount);
	
	OnMoodChanged.Broadcast(OldMorale, Morale.CurrentValue);
}

// ============================================
// BLOOD
// ============================================

void URTSNeedsComponent::LoseBlood(float Amount)
{
	if (!bEnableBlood)
	{
		return;
	}

	float OldValue = Blood.CurrentValue;
	Blood.Remove(Amount);
	
	NotifyNeedChanged(ERTSNeedType::Blood, OldValue, Blood.CurrentValue);

	// Low blood affects morale
	if (Blood.IsCritical() && !HasMoodModifier(FName("BloodLoss")))
	{
		AddMoodModifier(FName("BloodLoss"), FText::FromString("Severe Blood Loss"), -20.0f, -1.0f);
	}
}

void URTSNeedsComponent::RecoverBlood(float Amount)
{
	if (!bEnableBlood)
	{
		return;
	}

	float OldValue = Blood.CurrentValue;
	Blood.Add(Amount);
	
	NotifyNeedChanged(ERTSNeedType::Blood, OldValue, Blood.CurrentValue);

	// Remove blood loss mood modifier if recovered
	if (!Blood.IsCritical())
	{
		RemoveMoodModifier(FName("BloodLoss"));
	}
}

// ============================================
// CONSUMABLES
// ============================================

void URTSNeedsComponent::Consume(const FRTSConsumableEffect& Effect)
{
	if (Effect.HungerRestored > 0.0f)
	{
		Feed(Effect.HungerRestored);
	}

	if (Effect.ThirstRestored > 0.0f)
	{
		// Thirst system if implemented
	}

	if (Effect.FatigueRestored > 0.0f)
	{
		Rest(Effect.FatigueRestored);
	}

	if (Effect.MoraleBonus != 0.0f)
	{
		BoostMorale(Effect.MoraleBonus);
	}

	if (Effect.HealthRestored > 0.0f)
	{
		// Apply healing via GAS
		URTSAbilitySystemComponent* ASC = GetASC();
		if (ASC && Effect.BonusEffect)
		{
			FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
			ASC->ApplyGameplayEffectToSelf(Effect.BonusEffect.GetDefaultObject(), 1.0f, Context);
		}
	}
}

// ============================================
// GENERAL
// ============================================

FRTSNeedValue URTSNeedsComponent::GetNeed(ERTSNeedType NeedType) const
{
	switch (NeedType)
	{
		case ERTSNeedType::Hunger:  return Hunger;
		case ERTSNeedType::Fatigue: return Fatigue;
		case ERTSNeedType::Morale:  return Morale;
		case ERTSNeedType::Blood:   return Blood;
		default: return FRTSNeedValue();
	}
}

void URTSNeedsComponent::ModifyNeed(ERTSNeedType NeedType, float Amount)
{
	FRTSNeedValue* Need = GetNeedPtr(NeedType);
	if (Need)
	{
		float OldValue = Need->CurrentValue;
		Need->Add(Amount);
		NotifyNeedChanged(NeedType, OldValue, Need->CurrentValue);
	}
}

void URTSNeedsComponent::SetNeed(ERTSNeedType NeedType, float Value)
{
	FRTSNeedValue* Need = GetNeedPtr(NeedType);
	if (Need)
	{
		float OldValue = Need->CurrentValue;
		Need->CurrentValue = FMath::Clamp(Value, 0.0f, Need->MaxValue);
		NotifyNeedChanged(NeedType, OldValue, Need->CurrentValue);
	}
}

void URTSNeedsComponent::SetNeedPaused(ERTSNeedType NeedType, bool bPaused)
{
	FRTSNeedValue* Need = GetNeedPtr(NeedType);
	if (Need)
	{
		Need->bIsPaused = bPaused;
	}
}

void URTSNeedsComponent::ResetAllNeeds()
{
	Hunger.SetToMax();
	Fatigue.SetToMax();
	Morale.CurrentValue = 75.0f;
	Blood.SetToMax();
	MoodModifiers.Empty();
}

float URTSNeedsComponent::GetOverallWellbeing() const
{
	float HungerWeight = bEnableHunger ? 0.3f : 0.0f;
	float FatigueWeight = bEnableFatigue ? 0.3f : 0.0f;
	float MoraleWeight = 0.3f;
	float BloodWeight = bEnableBlood ? 0.1f : 0.0f;

	float Total = (Hunger.GetNormalizedValue() * HungerWeight) +
				  (Fatigue.GetNormalizedValue() * FatigueWeight) +
				  (Morale.GetNormalizedValue() * MoraleWeight) +
				  (Blood.GetNormalizedValue() * BloodWeight);

	float TotalWeight = HungerWeight + FatigueWeight + MoraleWeight + BloodWeight;
	return TotalWeight > 0 ? Total / TotalWeight : 1.0f;
}

// ============================================
// INTERNAL
// ============================================

void URTSNeedsComponent::ProcessNeedDecay(float GameHours)
{
	// Hunger decay
	if (bEnableHunger && !Hunger.bIsPaused)
	{
		float OldHunger = Hunger.CurrentValue;
		Hunger.Remove(Hunger.DecayRate * GameHours);
		
		if (Hunger.CurrentValue != OldHunger)
		{
			NotifyNeedChanged(ERTSNeedType::Hunger, OldHunger, Hunger.CurrentValue);
		}

		// Apply starvation damage
		if (Hunger.IsDesperate())
		{
			float Damage = StarvationDamageRate * GameHours;
			OnStarvationDamage.Broadcast(Damage);

			// Apply damage via GAS
			URTSAbilitySystemComponent* ASC = GetASC();
			if (ASC)
			{
				// Would apply starvation damage effect
			}
		}
	}

	// Fatigue decay (when not sleeping)
	if (bEnableFatigue && !Fatigue.bIsPaused && !SleepData.bIsSleeping)
	{
		float OldFatigue = Fatigue.CurrentValue;
		Fatigue.Remove(Fatigue.DecayRate * GameHours);
		
		if (Fatigue.CurrentValue != OldFatigue)
		{
			NotifyNeedChanged(ERTSNeedType::Fatigue, OldFatigue, Fatigue.CurrentValue);
		}
	}

	// Blood recovery (when not actively bleeding)
	if (bEnableBlood && Blood.CurrentValue < Blood.MaxValue)
	{
		float OldBlood = Blood.CurrentValue;
		Blood.Add(BloodRecoveryRate * GameHours);
		
		if (Blood.CurrentValue != OldBlood)
		{
			NotifyNeedChanged(ERTSNeedType::Blood, OldBlood, Blood.CurrentValue);
		}
	}
}

void URTSNeedsComponent::ProcessSleep(float GameHours)
{
	if (!SleepData.bIsSleeping)
	{
		return;
	}

	SleepData.TotalSleepTime += GameHours;

	// Recover fatigue while sleeping
	float RecoveryAmount = SleepRecoveryRate * GameHours * SleepData.SleepQuality;
	if (SleepData.bIsInBed)
	{
		RecoveryAmount *= 1.5f; // Bonus for sleeping in bed
	}

	float OldFatigue = Fatigue.CurrentValue;
	Fatigue.Add(RecoveryAmount);

	if (Fatigue.CurrentValue != OldFatigue)
	{
		NotifyNeedChanged(ERTSNeedType::Fatigue, OldFatigue, Fatigue.CurrentValue);
	}

	// Auto wake when fully rested
	if (Fatigue.IsSatisfied())
	{
		StopSleep();
	}
}

void URTSNeedsComponent::ProcessMoodModifiers(float DeltaTime)
{
	for (int32 i = MoodModifiers.Num() - 1; i >= 0; i--)
	{
		MoodModifiers[i].Tick(DeltaTime);
		
		if (MoodModifiers[i].IsExpired())
		{
			RemoveMoodModifier(MoodModifiers[i].ModifierID);
		}
	}
}

void URTSNeedsComponent::UpdateMoodFromNeeds()
{
	// Hunger affects morale
	if (bEnableHunger)
	{
		if (Hunger.IsCritical() && !HasMoodModifier(FName("Hungry")))
		{
			AddMoodModifier(FName("Hungry"), FText::FromString("Hungry"), -15.0f, -1.0f);
		}
		else if (!Hunger.IsCritical())
		{
			RemoveMoodModifier(FName("Hungry"));
		}
	}

	// Fatigue affects morale
	if (bEnableFatigue)
	{
		if (Fatigue.IsCritical() && !HasMoodModifier(FName("Exhausted")))
		{
			AddMoodModifier(FName("Exhausted"), FText::FromString("Exhausted"), -10.0f, -1.0f);
		}
		else if (!Fatigue.IsCritical())
		{
			RemoveMoodModifier(FName("Exhausted"));
		}
	}

	// Check for mood state change
	ERTSMoodState CurrentMood = GetMoodState();
	if (CurrentMood != PreviousMoodState)
	{
		OnMoodStateChanged.Broadcast(CurrentMood);
		PreviousMoodState = CurrentMood;
	}
}

void URTSNeedsComponent::ApplyNeedEffects(ERTSNeedType NeedType, ERTSNeedState NewState)
{
	// Get config if available
	if (!NeedsConfig)
	{
		return;
	}

	URTSAbilitySystemComponent* ASC = GetASC();
	if (!ASC)
	{
		return;
	}

	// Remove previous effect for this need
	if (ActiveNeedEffects.Contains(NeedType))
	{
		ASC->RemoveActiveGameplayEffect(ActiveNeedEffects[NeedType]);
		ActiveNeedEffects.Remove(NeedType);
	}

	// Apply new effect based on state
	// Effects would be defined in NeedsConfig
}

URTSAbilitySystemComponent* URTSNeedsComponent::GetASC() const
{
	return GetOwner()->FindComponentByClass<URTSAbilitySystemComponent>();
}

void URTSNeedsComponent::NotifyNeedChanged(ERTSNeedType NeedType, float OldValue, float NewValue)
{
	OnNeedChanged.Broadcast(NeedType, OldValue, NewValue);

	// Check for state change
	FRTSNeedValue* Need = const_cast<URTSNeedsComponent*>(this)->GetNeedPtr(NeedType);
	if (!Need)
	{
		return;
	}

	ERTSNeedState NewState = Need->GetState();
	ERTSNeedState* PreviousState = nullptr;

	switch (NeedType)
	{
		case ERTSNeedType::Hunger:
			PreviousState = &PreviousHungerState;
			break;
		case ERTSNeedType::Fatigue:
			PreviousState = &PreviousFatigueState;
			break;
		default:
			break;
	}

	if (PreviousState && NewState != *PreviousState)
	{
		OnNeedStateChanged.Broadcast(NeedType, NewState);
		ApplyNeedEffects(NeedType, NewState);
		*PreviousState = NewState;
	}
}

FRTSNeedValue* URTSNeedsComponent::GetNeedPtr(ERTSNeedType NeedType)
{
	switch (NeedType)
	{
		case ERTSNeedType::Hunger:  return &Hunger;
		case ERTSNeedType::Fatigue: return &Fatigue;
		case ERTSNeedType::Morale:  return &Morale;
		case ERTSNeedType::Blood:   return &Blood;
		default: return nullptr;
	}
}

