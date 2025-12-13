// Copyright Epic Games, Inc. All Rights Reserved.

#include "Items/RTSItemTypes.h"

FRTSItemStats FRTSItemStats::ApplyQuality(ERTSItemQuality Quality) const
{
	float Multiplier = GetQualityMultiplier(Quality);
	
	FRTSItemStats Result = *this;
	Result.CutDamage *= Multiplier;
	Result.BluntDamage *= Multiplier;
	Result.CutResistance *= Multiplier;
	Result.BluntResistance *= Multiplier;
	Result.AttackBonus *= Multiplier;
	Result.DefenseBonus *= Multiplier;
	Result.DodgeBonus *= Multiplier;
	Result.StrengthBonus *= Multiplier;
	Result.DexterityBonus *= Multiplier;
	Result.ToughnessBonus *= Multiplier;
	Result.AthleticsBonus *= Multiplier;
	// Don't scale attack speed, range, or weight
	
	return Result;
}

float FRTSItemStats::GetQualityMultiplier(ERTSItemQuality Quality)
{
	switch (Quality)
	{
		case ERTSItemQuality::Ruined:     return 0.5f;
		case ERTSItemQuality::Poor:       return 0.75f;
		case ERTSItemQuality::Standard:   return 1.0f;
		case ERTSItemQuality::Good:       return 1.25f;
		case ERTSItemQuality::Excellent:  return 1.5f;
		case ERTSItemQuality::Masterwork: return 1.75f;
		case ERTSItemQuality::Legendary:  return 2.0f;
		default:                          return 1.0f;
	}
}

