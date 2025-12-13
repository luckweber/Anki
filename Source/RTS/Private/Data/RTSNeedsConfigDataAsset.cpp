// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSNeedsConfigDataAsset.h"

FRTSNeedConfig URTSNeedsConfigDataAsset::GetNeedConfig(ERTSNeedType NeedType) const
{
	for (const FRTSNeedConfig& Config : NeedConfigs)
	{
		if (Config.NeedType == NeedType)
		{
			return Config;
		}
	}
	return FRTSNeedConfig();
}

FRTSMoodConfig URTSNeedsConfigDataAsset::GetMoodConfig(ERTSMoodState MoodState) const
{
	for (const FRTSMoodConfig& Config : MoodConfigs)
	{
		if (Config.MoodState == MoodState)
		{
			return Config;
		}
	}
	return FRTSMoodConfig();
}

TSubclassOf<UGameplayEffect> URTSNeedsConfigDataAsset::GetNeedStateEffect(ERTSNeedType NeedType, ERTSNeedState State) const
{
	for (const FRTSNeedConfig& Config : NeedConfigs)
	{
		if (Config.NeedType == NeedType)
		{
			for (const FRTSNeedStateEffect& Effect : Config.StateEffects)
			{
				if (Effect.TriggerState == State)
				{
					return Effect.Effect;
				}
			}
		}
	}
	return nullptr;
}

FPrimaryAssetId URTSNeedsConfigDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSNeedsConfig"), GetFName());
}

