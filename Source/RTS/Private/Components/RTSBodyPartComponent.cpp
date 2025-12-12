// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSBodyPartComponent.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"

// Target weights for random body part selection
const TMap<ERTSBodyPart, float> URTSBodyPartComponent::BodyPartTargetWeights = {
	{ ERTSBodyPart::Head, 0.1f },      // 10% - Hard to hit
	{ ERTSBodyPart::Chest, 0.3f },     // 30% - Large target
	{ ERTSBodyPart::Stomach, 0.15f },  // 15% - Medium target
	{ ERTSBodyPart::LeftArm, 0.1f },   // 10% - Small target
	{ ERTSBodyPart::RightArm, 0.1f },  // 10% - Small target
	{ ERTSBodyPart::LeftLeg, 0.125f }, // 12.5% - Medium target
	{ ERTSBodyPart::RightLeg, 0.125f } // 12.5% - Medium target
};

URTSBodyPartComponent::URTSBodyPartComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void URTSBodyPartComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeBodyParts();
}

void URTSBodyPartComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(URTSBodyPartComponent, BodyParts);
	DOREPLIFETIME(URTSBodyPartComponent, bIsKnockedOut);
	DOREPLIFETIME(URTSBodyPartComponent, bIsDead);
}

void URTSBodyPartComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsDead)
	{
		return;
	}

	ProcessBleeding(DeltaTime);
	
	if (bIsKnockedOut)
	{
		ProcessKORecovery(DeltaTime);
	}
	else
	{
		ProcessNaturalHealing(DeltaTime);
	}
}

void URTSBodyPartComponent::InitializeBodyParts()
{
	BodyParts.Empty();

	// Create data for each body part
	TArray<ERTSBodyPart> AllParts = {
		ERTSBodyPart::Head,
		ERTSBodyPart::Chest,
		ERTSBodyPart::Stomach,
		ERTSBodyPart::LeftArm,
		ERTSBodyPart::RightArm,
		ERTSBodyPart::LeftLeg,
		ERTSBodyPart::RightLeg
	};

	for (ERTSBodyPart Part : AllParts)
	{
		FRTSBodyPartData Data;
		Data.BodyPart = Part;
		Data.MaxHealth = BaseBodyPartHealth;
		Data.CurrentHealth = BaseBodyPartHealth;
		Data.BleedRate = 0.0f;
		Data.bIsDestroyed = false;
		Data.bIsBleeding = false;

		// Set damage multipliers
		switch (Part)
		{
			case ERTSBodyPart::Head:
				Data.DamageMultiplier = 2.0f; // Head shots do 2x damage
				break;
			case ERTSBodyPart::Chest:
				Data.DamageMultiplier = 1.0f; // Normal damage
				break;
			case ERTSBodyPart::Stomach:
				Data.DamageMultiplier = 1.2f; // Slightly more damage
				break;
			default:
				Data.DamageMultiplier = 0.75f; // Limbs take less damage
				break;
		}

		BodyParts.Add(Data);
	}
}

// ============================================
// DAMAGE & HEALING
// ============================================

float URTSBodyPartComponent::ApplyDamageToBodyPart(ERTSBodyPart BodyPart, float Damage, ERTSDamageType DamageType, AActor* DamageCauser)
{
	if (bIsDead || Damage <= 0.0f)
	{
		return 0.0f;
	}

	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index == INDEX_NONE)
	{
		return 0.0f;
	}

	FRTSBodyPartData& PartData = BodyParts[Index];
	
	if (PartData.bIsDestroyed)
	{
		return 0.0f; // Can't damage destroyed parts
	}

	// Apply damage multiplier
	float FinalDamage = Damage * PartData.DamageMultiplier;

	// Apply damage
	float OldHealth = PartData.CurrentHealth;
	PartData.CurrentHealth = FMath::Max(0.0f, PartData.CurrentHealth - FinalDamage);

	// Check for bleeding (Cut damage causes bleeding)
	if (DamageType == ERTSDamageType::Cut && FinalDamage > 5.0f)
	{
		float NewBleedRate = FinalDamage * BleedRatePerCutDamage;
		StartBleeding(BodyPart, NewBleedRate);
	}

	// Broadcast damage event
	OnBodyPartDamaged.Broadcast(BodyPart, FinalDamage, PartData.CurrentHealth);

	// Check for body part destruction
	if (PartData.CurrentHealth <= 0.0f && !PartData.bIsDestroyed)
	{
		PartData.bIsDestroyed = true;
		OnBodyPartDestroyed.Broadcast(BodyPart);
	}

	// Check for KO and death
	CheckKOConditions(BodyPart);
	CheckDeathConditions(BodyPart);

	return FinalDamage;
}

float URTSBodyPartComponent::ApplyDamageRandom(float Damage, ERTSDamageType DamageType, AActor* DamageCauser)
{
	// Calculate total weight of non-destroyed parts
	float TotalWeight = 0.0f;
	for (const FRTSBodyPartData& Part : BodyParts)
	{
		if (!Part.bIsDestroyed)
		{
			const float* Weight = BodyPartTargetWeights.Find(Part.BodyPart);
			if (Weight)
			{
				TotalWeight += *Weight;
			}
		}
	}

	if (TotalWeight <= 0.0f)
	{
		return 0.0f;
	}

	// Random selection weighted by body part
	float RandomValue = FMath::FRand() * TotalWeight;
	float CurrentWeight = 0.0f;

	for (const FRTSBodyPartData& Part : BodyParts)
	{
		if (!Part.bIsDestroyed)
		{
			const float* Weight = BodyPartTargetWeights.Find(Part.BodyPart);
			if (Weight)
			{
				CurrentWeight += *Weight;
				if (RandomValue <= CurrentWeight)
				{
					return ApplyDamageToBodyPart(Part.BodyPart, Damage, DamageType, DamageCauser);
				}
			}
		}
	}

	// Fallback to chest
	return ApplyDamageToBodyPart(ERTSBodyPart::Chest, Damage, DamageType, DamageCauser);
}

void URTSBodyPartComponent::HealBodyPart(ERTSBodyPart BodyPart, float HealAmount)
{
	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index == INDEX_NONE || HealAmount <= 0.0f)
	{
		return;
	}

	FRTSBodyPartData& PartData = BodyParts[Index];
	
	// Can't heal destroyed parts (need prosthetics/robotics)
	if (PartData.bIsDestroyed)
	{
		return;
	}

	PartData.CurrentHealth = FMath::Min(PartData.MaxHealth, PartData.CurrentHealth + HealAmount);
	OnBodyPartHealed.Broadcast(BodyPart, PartData.CurrentHealth);
}

void URTSBodyPartComponent::HealAllBodyParts(float HealAmount)
{
	for (FRTSBodyPartData& Part : BodyParts)
	{
		if (!Part.bIsDestroyed)
		{
			Part.CurrentHealth = FMath::Min(Part.MaxHealth, Part.CurrentHealth + HealAmount);
			OnBodyPartHealed.Broadcast(Part.BodyPart, Part.CurrentHealth);
		}
	}
}

void URTSBodyPartComponent::ApplyBandage(ERTSBodyPart BodyPart)
{
	StopBleeding(BodyPart);
}

// ============================================
// STATE QUERIES
// ============================================

FRTSBodyPartData URTSBodyPartComponent::GetBodyPartData(ERTSBodyPart BodyPart) const
{
	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index != INDEX_NONE)
	{
		return BodyParts[Index];
	}
	return FRTSBodyPartData();
}

float URTSBodyPartComponent::GetBodyPartHealthPercent(ERTSBodyPart BodyPart) const
{
	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index != INDEX_NONE)
	{
		return BodyParts[Index].GetHealthPercent();
	}
	return 0.0f;
}

bool URTSBodyPartComponent::IsAnyPartBleeding() const
{
	for (const FRTSBodyPartData& Part : BodyParts)
	{
		if (Part.bIsBleeding)
		{
			return true;
		}
	}
	return false;
}

float URTSBodyPartComponent::GetTotalBleedRate() const
{
	float Total = 0.0f;
	for (const FRTSBodyPartData& Part : BodyParts)
	{
		if (Part.bIsBleeding)
		{
			Total += Part.BleedRate;
		}
	}
	return Total;
}

float URTSBodyPartComponent::GetMovementPenalty() const
{
	// Calculate penalty from leg damage
	float LeftLegHealth = GetBodyPartHealthPercent(ERTSBodyPart::LeftLeg);
	float RightLegHealth = GetBodyPartHealthPercent(ERTSBodyPart::RightLeg);

	// Average leg health, with extra penalty if one is destroyed
	float AvgHealth = (LeftLegHealth + RightLegHealth) * 0.5f;
	
	// Check for destroyed legs
	FRTSBodyPartData LeftData = GetBodyPartData(ERTSBodyPart::LeftLeg);
	FRTSBodyPartData RightData = GetBodyPartData(ERTSBodyPart::RightLeg);
	
	if (LeftData.bIsDestroyed || RightData.bIsDestroyed)
	{
		AvgHealth *= 0.5f; // 50% extra penalty for destroyed leg
	}

	// Movement penalty: 100% health = 1.0 (no penalty), 0% = 0.3 (70% penalty)
	return FMath::Lerp(0.3f, 1.0f, AvgHealth);
}

float URTSBodyPartComponent::GetCombatPenalty() const
{
	// Calculate penalty from arm damage
	float LeftArmHealth = GetBodyPartHealthPercent(ERTSBodyPart::LeftArm);
	float RightArmHealth = GetBodyPartHealthPercent(ERTSBodyPart::RightArm);

	// Right arm more important for combat
	float WeightedHealth = (LeftArmHealth * 0.3f + RightArmHealth * 0.7f);

	// Check for destroyed arms
	FRTSBodyPartData RightData = GetBodyPartData(ERTSBodyPart::RightArm);
	if (RightData.bIsDestroyed)
	{
		WeightedHealth *= 0.3f; // Huge penalty for destroyed weapon arm
	}

	// Combat penalty: 100% health = 1.0, 0% = 0.2
	return FMath::Lerp(0.2f, 1.0f, WeightedHealth);
}

// ============================================
// INTERNAL PROCESSING
// ============================================

void URTSBodyPartComponent::ProcessBleeding(float DeltaTime)
{
	for (FRTSBodyPartData& Part : BodyParts)
	{
		if (Part.bIsBleeding && Part.BleedRate > 0.0f)
		{
			float BleedDamage = Part.BleedRate * DeltaTime;
			Part.CurrentHealth = FMath::Max(0.0f, Part.CurrentHealth - BleedDamage);

			// Also drain main health (via chest)
			int32 ChestIndex = GetBodyPartIndex(ERTSBodyPart::Chest);
			if (ChestIndex != INDEX_NONE)
			{
				BodyParts[ChestIndex].CurrentHealth = FMath::Max(0.0f, BodyParts[ChestIndex].CurrentHealth - (BleedDamage * 0.5f));
			}

			// Check death from blood loss
			CheckDeathConditions(Part.BodyPart);

			// Gradually reduce bleed rate (clotting)
			Part.BleedRate = FMath::Max(0.0f, Part.BleedRate - (0.01f * DeltaTime));
			if (Part.BleedRate <= 0.01f)
			{
				StopBleeding(Part.BodyPart);
			}
		}
	}
}

void URTSBodyPartComponent::ProcessKORecovery(float DeltaTime)
{
	KOTimer += DeltaTime;

	// Check if chest has enough health to wake up
	float ChestHealth = GetBodyPartHealthPercent(ERTSBodyPart::Chest);
	float HeadHealth = GetBodyPartHealthPercent(ERTSBodyPart::Head);

	// Need at least 10% chest and head health, and KO timer expired
	if (KOTimer >= KORecoveryTime && ChestHealth > 0.1f && HeadHealth > 0.1f)
	{
		HandleRecovery();
	}
}

void URTSBodyPartComponent::ProcessNaturalHealing(float DeltaTime)
{
	// Only heal if not bleeding
	if (IsAnyPartBleeding())
	{
		return;
	}

	float HealAmount = NaturalHealingRate * DeltaTime;
	
	for (FRTSBodyPartData& Part : BodyParts)
	{
		if (!Part.bIsDestroyed && Part.CurrentHealth < Part.MaxHealth)
		{
			Part.CurrentHealth = FMath::Min(Part.MaxHealth, Part.CurrentHealth + HealAmount);
		}
	}
}

void URTSBodyPartComponent::CheckKOConditions(ERTSBodyPart DamagedPart)
{
	if (bIsKnockedOut || bIsDead)
	{
		return;
	}

	// KO conditions:
	// 1. Head health below 25%
	// 2. Chest health below 10%

	float HeadHealth = GetBodyPartHealthPercent(ERTSBodyPart::Head);
	float ChestHealth = GetBodyPartHealthPercent(ERTSBodyPart::Chest);

	if (HeadHealth < 0.25f || ChestHealth < 0.10f)
	{
		HandleKnockOut(DamagedPart);
	}
}

void URTSBodyPartComponent::CheckDeathConditions(ERTSBodyPart DamagedPart)
{
	if (bIsDead)
	{
		return;
	}

	// Death conditions:
	// 1. Chest health = 0
	// 2. Head destroyed
	// 3. Blood loss (all parts at 0)

	FRTSBodyPartData ChestData = GetBodyPartData(ERTSBodyPart::Chest);
	FRTSBodyPartData HeadData = GetBodyPartData(ERTSBodyPart::Head);

	if (ChestData.CurrentHealth <= 0.0f || HeadData.bIsDestroyed)
	{
		HandleDeath(DamagedPart);
	}
}

void URTSBodyPartComponent::StartBleeding(ERTSBodyPart BodyPart, float BleedRate)
{
	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index == INDEX_NONE)
	{
		return;
	}

	FRTSBodyPartData& PartData = BodyParts[Index];
	
	bool WasBleeding = PartData.bIsBleeding;
	PartData.bIsBleeding = true;
	PartData.BleedRate = FMath::Max(PartData.BleedRate, BleedRate); // Stack with higher rate

	if (!WasBleeding)
	{
		OnBleedingChanged.Broadcast(BodyPart, true);
	}
}

void URTSBodyPartComponent::StopBleeding(ERTSBodyPart BodyPart)
{
	int32 Index = GetBodyPartIndex(BodyPart);
	if (Index == INDEX_NONE)
	{
		return;
	}

	FRTSBodyPartData& PartData = BodyParts[Index];
	
	if (PartData.bIsBleeding)
	{
		PartData.bIsBleeding = false;
		PartData.BleedRate = 0.0f;
		OnBleedingChanged.Broadcast(BodyPart, false);
	}
}

int32 URTSBodyPartComponent::GetBodyPartIndex(ERTSBodyPart BodyPart) const
{
	for (int32 i = 0; i < BodyParts.Num(); i++)
	{
		if (BodyParts[i].BodyPart == BodyPart)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

void URTSBodyPartComponent::HandleDeath(ERTSBodyPart CausingPart)
{
	bIsDead = true;
	bIsKnockedOut = false;

	// Notify owner
	if (AActor* Owner = GetOwner())
	{
		// Could trigger death animation, ragdoll, etc.
	}

	UE_LOG(LogTemp, Log, TEXT("Character died from damage to %d"), (int32)CausingPart);
}

void URTSBodyPartComponent::HandleKnockOut(ERTSBodyPart CausingPart)
{
	bIsKnockedOut = true;
	KOTimer = 0.0f;

	OnKnockedOut.Broadcast(CausingPart);

	UE_LOG(LogTemp, Log, TEXT("Character knocked out from damage to %d"), (int32)CausingPart);
}

void URTSBodyPartComponent::HandleRecovery()
{
	bIsKnockedOut = false;
	KOTimer = 0.0f;

	OnRecovered.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Character recovered from KO"));
}

