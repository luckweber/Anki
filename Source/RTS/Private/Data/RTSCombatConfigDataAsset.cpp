// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSCombatConfigDataAsset.h"

URTSCombatConfigDataAsset::URTSCombatConfigDataAsset()
{
	// Initialize default damage type configs
	{
		FRTSDamageTypeConfig Cut;
		Cut.DamageType = ERTSDamageType::Cut;
		Cut.DamageMultiplier = 1.0f;
		Cut.ArmorPenetration = 0.0f;
		Cut.bCausesBleeding = true;
		Cut.BleedingDamage = 1.0f;
		Cut.BleedingDuration = 10.0f;
		DamageTypeConfigs.Add(Cut);
	}
	{
		FRTSDamageTypeConfig Blunt;
		Blunt.DamageType = ERTSDamageType::Blunt;
		Blunt.DamageMultiplier = 0.9f;
		Blunt.ArmorPenetration = 0.2f;
		Blunt.bCausesBleeding = false;
		Blunt.KOChanceBonus = 0.1f;
		DamageTypeConfigs.Add(Blunt);
	}
	{
		FRTSDamageTypeConfig Pierce;
		Pierce.DamageType = ERTSDamageType::Pierce;
		Pierce.DamageMultiplier = 1.1f;
		Pierce.ArmorPenetration = 0.4f;
		Pierce.bCausesBleeding = true;
		Pierce.BleedingDamage = 1.5f;
		Pierce.BleedingDuration = 8.0f;
		DamageTypeConfigs.Add(Pierce);
	}

	// Initialize default body part configs
	{
		FRTSBodyPartConfig Head;
		Head.BodyPart = ERTSBodyPart::Head;
		Head.DamageMultiplier = 2.0f;
		Head.HPPercent = 0.5f;
		Head.KOThreshold = 0.25f;
		Head.bFatalIfDestroyed = true;
		BodyPartConfigs.Add(Head);
	}
	{
		FRTSBodyPartConfig Chest;
		Chest.BodyPart = ERTSBodyPart::Chest;
		Chest.DamageMultiplier = 1.0f;
		Chest.HPPercent = 1.0f;
		Chest.KOThreshold = 0.1f;
		Chest.bFatalIfDestroyed = true;
		BodyPartConfigs.Add(Chest);
	}
	{
		FRTSBodyPartConfig Stomach;
		Stomach.BodyPart = ERTSBodyPart::Stomach;
		Stomach.DamageMultiplier = 1.2f;
		Stomach.HPPercent = 0.7f;
		Stomach.bFatalIfDestroyed = false;
		BodyPartConfigs.Add(Stomach);
	}
	{
		FRTSBodyPartConfig LeftArm;
		LeftArm.BodyPart = ERTSBodyPart::LeftArm;
		LeftArm.DamageMultiplier = 0.75f;
		LeftArm.HPPercent = 0.5f;
		LeftArm.bFatalIfDestroyed = false;
		LeftArm.CombatPenalty = 0.3f;
		BodyPartConfigs.Add(LeftArm);
	}
	{
		FRTSBodyPartConfig RightArm;
		RightArm.BodyPart = ERTSBodyPart::RightArm;
		RightArm.DamageMultiplier = 0.75f;
		RightArm.HPPercent = 0.5f;
		RightArm.bFatalIfDestroyed = false;
		RightArm.CombatPenalty = 0.5f;
		BodyPartConfigs.Add(RightArm);
	}
	{
		FRTSBodyPartConfig LeftLeg;
		LeftLeg.BodyPart = ERTSBodyPart::LeftLeg;
		LeftLeg.DamageMultiplier = 0.75f;
		LeftLeg.HPPercent = 0.6f;
		LeftLeg.bFatalIfDestroyed = false;
		LeftLeg.MovementPenalty = 0.3f;
		BodyPartConfigs.Add(LeftLeg);
	}
	{
		FRTSBodyPartConfig RightLeg;
		RightLeg.BodyPart = ERTSBodyPart::RightLeg;
		RightLeg.DamageMultiplier = 0.75f;
		RightLeg.HPPercent = 0.6f;
		RightLeg.bFatalIfDestroyed = false;
		RightLeg.MovementPenalty = 0.3f;
		BodyPartConfigs.Add(RightLeg);
	}
}

FRTSDamageTypeConfig URTSCombatConfigDataAsset::GetDamageTypeConfig(ERTSDamageType Type) const
{
	for (const FRTSDamageTypeConfig& Config : DamageTypeConfigs)
	{
		if (Config.DamageType == Type)
		{
			return Config;
		}
	}
	
	// Return default
	FRTSDamageTypeConfig Default;
	Default.DamageType = Type;
	return Default;
}

FRTSBodyPartConfig URTSCombatConfigDataAsset::GetBodyPartConfig(ERTSBodyPart Part) const
{
	for (const FRTSBodyPartConfig& Config : BodyPartConfigs)
	{
		if (Config.BodyPart == Part)
		{
			return Config;
		}
	}
	
	// Return default
	FRTSBodyPartConfig Default;
	Default.BodyPart = Part;
	return Default;
}

FPrimaryAssetId URTSCombatConfigDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSCombatConfig"), GetFName());
}

