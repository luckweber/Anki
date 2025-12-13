// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSBodyPartComponent.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimationAsset.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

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
	InitializeBoneMapping();
	SetupLeaderPoseComponents();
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

void URTSBodyPartComponent::InitializeBoneMapping()
{
	// Only initialize if mapping is empty (allows manual override in Blueprint/Editor)
	if (BoneToBodyPartMap.Num() > 0)
	{
		return;
	}

	// Default bone name mappings (common Unreal Engine skeleton names)
	// These can be overridden in Blueprint or Editor
	
	// Head bones
	BoneToBodyPartMap.Add(TEXT("head"), ERTSBodyPart::Head);
	BoneToBodyPartMap.Add(TEXT("skull"), ERTSBodyPart::Head);
	BoneToBodyPartMap.Add(TEXT("head_01"), ERTSBodyPart::Head);
	
	// Chest/Upper spine bones
	BoneToBodyPartMap.Add(TEXT("spine_01"), ERTSBodyPart::Chest);
	BoneToBodyPartMap.Add(TEXT("spine1"), ERTSBodyPart::Chest);
	BoneToBodyPartMap.Add(TEXT("spine_1"), ERTSBodyPart::Chest);
	BoneToBodyPartMap.Add(TEXT("chest"), ERTSBodyPart::Chest);
	
	// Stomach/Lower spine bones
	BoneToBodyPartMap.Add(TEXT("spine_02"), ERTSBodyPart::Stomach);
	BoneToBodyPartMap.Add(TEXT("spine2"), ERTSBodyPart::Stomach);
	BoneToBodyPartMap.Add(TEXT("spine_2"), ERTSBodyPart::Stomach);
	BoneToBodyPartMap.Add(TEXT("spine_03"), ERTSBodyPart::Stomach);
	BoneToBodyPartMap.Add(TEXT("spine3"), ERTSBodyPart::Stomach);
	BoneToBodyPartMap.Add(TEXT("stomach"), ERTSBodyPart::Stomach);
	
	// Left arm bones
	BoneToBodyPartMap.Add(TEXT("upperarm_l"), ERTSBodyPart::LeftArm);
	BoneToBodyPartMap.Add(TEXT("lowerarm_l"), ERTSBodyPart::LeftArm);
	BoneToBodyPartMap.Add(TEXT("hand_l"), ERTSBodyPart::LeftArm);
	BoneToBodyPartMap.Add(TEXT("clavicle_l"), ERTSBodyPart::LeftArm);
	
	// Right arm bones
	BoneToBodyPartMap.Add(TEXT("upperarm_r"), ERTSBodyPart::RightArm);
	BoneToBodyPartMap.Add(TEXT("lowerarm_r"), ERTSBodyPart::RightArm);
	BoneToBodyPartMap.Add(TEXT("hand_r"), ERTSBodyPart::RightArm);
	BoneToBodyPartMap.Add(TEXT("clavicle_r"), ERTSBodyPart::RightArm);
	
	// Left leg bones
	BoneToBodyPartMap.Add(TEXT("thigh_l"), ERTSBodyPart::LeftLeg);
	BoneToBodyPartMap.Add(TEXT("calf_l"), ERTSBodyPart::LeftLeg);
	BoneToBodyPartMap.Add(TEXT("foot_l"), ERTSBodyPart::LeftLeg);
	
	// Right leg bones
	BoneToBodyPartMap.Add(TEXT("thigh_r"), ERTSBodyPart::RightLeg);
	BoneToBodyPartMap.Add(TEXT("calf_r"), ERTSBodyPart::RightLeg);
	BoneToBodyPartMap.Add(TEXT("foot_r"), ERTSBodyPart::RightLeg);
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
		
		// Hide the body part mesh if using modular approach
		SetBodyPartMeshVisibility(BodyPart, false);
		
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

// ============================================
// SKELETAL MESH MAPPING
// ============================================

USkeletalMeshComponent* URTSBodyPartComponent::GetSkeletalMeshComponent() const
{
	if (AActor* Owner = GetOwner())
	{
		// Try to get skeletal mesh component from character
		if (ACharacter* Character = Cast<ACharacter>(Owner))
		{
			return Character->GetMesh();
		}
		
		// Try to find any skeletal mesh component
		return Owner->FindComponentByClass<USkeletalMeshComponent>();
	}
	
	return nullptr;
}

ERTSBodyPart URTSBodyPartComponent::GetBodyPartFromBoneName(FName BoneName) const
{
	// Check if we have a mapping for this bone
	if (BoneToBodyPartMap.Contains(BoneName))
	{
		return BoneToBodyPartMap[BoneName];
	}
	
	// Fallback: Try to match common bone name patterns
	FString BoneNameStr = BoneName.ToString().ToLower();
	
	if (BoneNameStr.Contains(TEXT("head")) || BoneNameStr.Contains(TEXT("skull")))
	{
		return ERTSBodyPart::Head;
	}
	else if (BoneNameStr.Contains(TEXT("spine")) || BoneNameStr.Contains(TEXT("chest")) || BoneNameStr.Contains(TEXT("torso")))
	{
		// Check if it's upper or lower spine
		if (BoneNameStr.Contains(TEXT("spine_01")) || BoneNameStr.Contains(TEXT("spine1")) || BoneNameStr.Contains(TEXT("upper")))
		{
			return ERTSBodyPart::Chest;
		}
		else if (BoneNameStr.Contains(TEXT("spine_02")) || BoneNameStr.Contains(TEXT("spine2")) || BoneNameStr.Contains(TEXT("lower")))
		{
			return ERTSBodyPart::Stomach;
		}
		return ERTSBodyPart::Chest; // Default to chest
	}
	else if (BoneNameStr.Contains(TEXT("stomach")) || BoneNameStr.Contains(TEXT("abdomen")))
	{
		return ERTSBodyPart::Stomach;
	}
	else if (BoneNameStr.Contains(TEXT("arm_l")) || BoneNameStr.Contains(TEXT("leftarm")) || BoneNameStr.Contains(TEXT("l_arm")))
	{
		return ERTSBodyPart::LeftArm;
	}
	else if (BoneNameStr.Contains(TEXT("arm_r")) || BoneNameStr.Contains(TEXT("rightarm")) || BoneNameStr.Contains(TEXT("r_arm")))
	{
		return ERTSBodyPart::RightArm;
	}
	else if (BoneNameStr.Contains(TEXT("leg_l")) || BoneNameStr.Contains(TEXT("leftleg")) || BoneNameStr.Contains(TEXT("l_leg")))
	{
		return ERTSBodyPart::LeftLeg;
	}
	else if (BoneNameStr.Contains(TEXT("leg_r")) || BoneNameStr.Contains(TEXT("rightleg")) || BoneNameStr.Contains(TEXT("r_leg")))
	{
		return ERTSBodyPart::RightLeg;
	}
	
	// Default to chest if no match found
	return ERTSBodyPart::Chest;
}

ERTSBodyPart URTSBodyPartComponent::GetBodyPartFromHitLocation(const FVector& HitLocation, const FVector& HitDirection) const
{
	// First, try to use modular body part meshes (best approach)
	// Check which body part mesh was hit
	ERTSBodyPart ClosestBodyPart = ERTSBodyPart::None;
	float ClosestDistance = MAX_FLT;
	
	for (const auto& Pair : BodyPartMeshComponents)
	{
		ERTSBodyPart BodyPart = Pair.Key;
		USkeletalMeshComponent* BodyPartMesh = Pair.Value;
		
		if (BodyPartMesh && BodyPartMesh->IsVisible())
		{
			// Get mesh bounds
			FBoxSphereBounds Bounds = BodyPartMesh->CalcBounds(BodyPartMesh->GetComponentTransform());
			float Distance = FVector::Dist(HitLocation, Bounds.Origin);
			
			// Check if hit is within bounds
			if (Bounds.GetBox().IsInside(HitLocation) || Distance < Bounds.SphereRadius)
			{
				if (Distance < ClosestDistance)
				{
					ClosestDistance = Distance;
					ClosestBodyPart = BodyPart;
				}
			}
		}
	}
	
	if (ClosestBodyPart != ERTSBodyPart::None)
	{
		return ClosestBodyPart;
	}
	
	// Fallback: Use main skeletal mesh bone detection
	USkeletalMeshComponent* SkeletalMesh = GetSkeletalMeshComponent();
	if (!SkeletalMesh || !SkeletalMesh->GetSkeletalMeshAsset())
	{
		// No skeletal mesh, use height-based fallback
		float ActorHeight = GetOwner() ? GetOwner()->GetActorLocation().Z : 0.0f;
		float HitHeight = HitLocation.Z;
		float HeightDiff = HitHeight - ActorHeight;
		
		if (HeightDiff > 50.0f) return ERTSBodyPart::Head;
		else if (HeightDiff > 0.0f) return ERTSBodyPart::Chest;
		else if (HeightDiff > -30.0f) return ERTSBodyPart::Stomach;
		else return (FMath::RandBool() ? ERTSBodyPart::LeftLeg : ERTSBodyPart::RightLeg);
	}
	
	// Find closest bone to hit location
	FName ClosestBoneName = NAME_None;
	float ClosestBoneDistance = MAX_FLT;
	
	// Get all bone names from skeletal mesh
	const USkeletalMesh* Mesh = SkeletalMesh->GetSkeletalMeshAsset();
	if (Mesh)
	{
		const FReferenceSkeleton& RefSkeleton = Mesh->GetRefSkeleton();
		
		for (int32 BoneIndex = 0; BoneIndex < RefSkeleton.GetNum(); ++BoneIndex)
		{
			FName BoneName = RefSkeleton.GetBoneName(BoneIndex);
			FVector BoneWorldLocation = SkeletalMesh->GetBoneLocation(BoneName, EBoneSpaces::WorldSpace);
			
			float Distance = FVector::Dist(HitLocation, BoneWorldLocation);
			if (Distance < ClosestBoneDistance)
			{
				ClosestBoneDistance = Distance;
				ClosestBoneName = BoneName;
			}
		}
	}
	
	// If we found a bone, map it to a body part
	if (ClosestBoneName != NAME_None)
	{
		return GetBodyPartFromBoneName(ClosestBoneName);
	}
	
	// Fallback: Use height-based detection
	float ActorHeight = GetOwner() ? GetOwner()->GetActorLocation().Z : 0.0f;
	float HitHeight = HitLocation.Z;
	float HeightDiff = HitHeight - ActorHeight;
	
	// Estimate body part based on height (relative to character)
	// This is a simple fallback - bone-based detection is preferred
	if (HeightDiff > 50.0f) // Upper body
	{
		return ERTSBodyPart::Head;
	}
	else if (HeightDiff > 0.0f) // Mid body
	{
		return ERTSBodyPart::Chest;
	}
	else if (HeightDiff > -30.0f) // Lower mid body
	{
		return ERTSBodyPart::Stomach;
	}
		else // Lower body
	{
		// Randomly choose left or right leg
		return (FMath::RandBool() ? ERTSBodyPart::LeftLeg : ERTSBodyPart::RightLeg);
	}
}

USkeletalMeshComponent* URTSBodyPartComponent::GetBodyPartMeshComponent(ERTSBodyPart BodyPart) const
{
	if (BodyPartMeshComponents.Contains(BodyPart))
	{
		return BodyPartMeshComponents[BodyPart];
	}
	return nullptr;
}

void URTSBodyPartComponent::SetBodyPartMeshComponent(ERTSBodyPart BodyPart, USkeletalMeshComponent* MeshComponent)
{
	if (MeshComponent)
	{
		BodyPartMeshComponents.Add(BodyPart, MeshComponent);
		// Setup Leader Pose Component if we have a main mesh
		SetupLeaderPoseComponents();
	}
	else
	{
		BodyPartMeshComponents.Remove(BodyPart);
	}
}

void URTSBodyPartComponent::SetBodyPartMeshVisibility(ERTSBodyPart BodyPart, bool bVisible)
{
	if (USkeletalMeshComponent* MeshComp = GetBodyPartMeshComponent(BodyPart))
	{
		MeshComp->SetVisibility(bVisible);
		MeshComp->SetHiddenInGame(!bVisible);
	}
}

void URTSBodyPartComponent::SetupLeaderPoseComponents()
{
	// Get the main skeletal mesh (from Character's GetMesh())
	USkeletalMeshComponent* MainMesh = GetSkeletalMeshComponent();
	if (!MainMesh)
	{
		return;
	}

	// Setup each body part mesh to follow the main mesh's pose
	for (auto& Pair : BodyPartMeshComponents)
	{
		ERTSBodyPart BodyPart = Pair.Key;
		USkeletalMeshComponent* BodyPartMesh = Pair.Value;
		
		if (BodyPartMesh && BodyPartMesh != MainMesh)
		{
			// First, attach the body part mesh as a child of the main mesh
			// This ensures proper hierarchy and positioning
			// Always re-attach to ensure correct parent (even if already attached elsewhere)
			BodyPartMesh->AttachToComponent(
				MainMesh,
				FAttachmentTransformRules::SnapToTargetNotIncludingScale
			);
			
			// Set the main mesh as the leader pose component
			// This synchronizes animations between all body parts
			BodyPartMesh->SetLeaderPoseComponent(MainMesh);
		}
	}
}

