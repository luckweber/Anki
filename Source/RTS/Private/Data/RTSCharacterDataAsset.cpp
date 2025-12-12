// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSCharacterDataAsset.h"

URTSCharacterDataAsset::URTSCharacterDataAsset()
{
	CharacterID = NAME_None;
	DisplayName = FText::FromString(TEXT("Unknown Character"));
}

FRTSBaseStats URTSCharacterDataAsset::GetRandomizedStats() const
{
	FRTSBaseStats RandomizedStats = BaseStats;
	
	if (StatRandomization > 0.0f)
	{
		auto Randomize = [this](float Value) -> float
		{
			float Range = Value * StatRandomization;
			return Value + FMath::RandRange(-Range, Range);
		};

		RandomizedStats.BaseHealth = Randomize(BaseStats.BaseHealth);
		RandomizedStats.BaseStamina = Randomize(BaseStats.BaseStamina);
		RandomizedStats.Strength = Randomize(BaseStats.Strength);
		RandomizedStats.Toughness = Randomize(BaseStats.Toughness);
		RandomizedStats.Dexterity = Randomize(BaseStats.Dexterity);
		RandomizedStats.Athletics = Randomize(BaseStats.Athletics);
		RandomizedStats.MeleeAttack = Randomize(BaseStats.MeleeAttack);
		RandomizedStats.MeleeDefense = Randomize(BaseStats.MeleeDefense);
		RandomizedStats.Dodge = Randomize(BaseStats.Dodge);
	}

	return RandomizedStats;
}

FRTSBaseStats URTSCharacterDataAsset::ApplyRaceBonuses(const FRTSBaseStats& Stats) const
{
	FRTSBaseStats ModifiedStats = Stats;
	
	ModifiedStats.BaseHealth *= RaceBonuses.HealthMultiplier;
	ModifiedStats.BaseStamina *= RaceBonuses.StaminaMultiplier;
	ModifiedStats.Strength *= RaceBonuses.StrengthMultiplier;
	
	return ModifiedStats;
}

FPrimaryAssetId URTSCharacterDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSCharacter"), CharacterID);
}

