// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSItemDataAsset.h"

URTSItemDataAsset::URTSItemDataAsset()
{
	ItemID = NAME_None;
	DisplayName = FText::FromString(TEXT("Unknown Item"));
}

FRTSItemInstance URTSItemDataAsset::CreateInstance(ERTSItemQuality Quality, int32 StackCount) const
{
	FRTSItemInstance Instance;
	Instance.ItemID = ItemID;
	Instance.ItemData = const_cast<URTSItemDataAsset*>(this);
	Instance.Quality = Quality;
	Instance.StackCount = bIsStackable ? FMath::Clamp(StackCount, 1, MaxStackSize) : 1;
	Instance.MaxDurability = bHasDurability ? MaxDurability : 100.0f;
	Instance.CurrentDurability = Instance.MaxDurability;
	
	return Instance;
}

FRTSItemStats URTSItemDataAsset::GetStatsForQuality(ERTSItemQuality Quality) const
{
	return BaseStats.ApplyQuality(Quality);
}

int32 URTSItemDataAsset::GetValueForInstance(const FRTSItemInstance& Instance) const
{
	float QualityMult = FRTSItemStats::GetQualityMultiplier(Instance.Quality);
	float DurabilityMult = Instance.GetDurabilityPercent();
	
	// Value = Base * Quality * Durability * StackCount
	int32 Value = FMath::CeilToInt(BaseValue * QualityMult * DurabilityMult) * Instance.StackCount;
	
	return FMath::Max(1, Value);
}

FPrimaryAssetId URTSItemDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSItem"), ItemID);
}

