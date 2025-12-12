// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSFactionDataAsset.h"

URTSFactionDataAsset::URTSFactionDataAsset()
{
	FactionID = 0;
	FactionName = NAME_None;
	DisplayName = FText::FromString(TEXT("Unknown Faction"));
}

ERTSFactionRelation URTSFactionDataAsset::GetRelationFromReputation(int32 Reputation) const
{
	if (Reputation >= AlliedThreshold)
	{
		return ERTSFactionRelation::Allied;
	}
	if (Reputation >= FriendlyThreshold)
	{
		return ERTSFactionRelation::Friendly;
	}
	if (Reputation >= HostileThreshold)
	{
		return ERTSFactionRelation::Neutral;
	}
	if (Reputation >= AtWarThreshold)
	{
		return ERTSFactionRelation::Hostile;
	}
	return ERTSFactionRelation::AtWar;
}

FRTSFactionInfo URTSFactionDataAsset::ToFactionInfo() const
{
	FRTSFactionInfo Info;
	Info.FactionID = FactionID;
	Info.FactionName = FactionName.ToString();
	Info.FactionDescription = Description;
	Info.FactionColor = PrimaryColor;
	Info.bIsPlayerFaction = bIsPlayerFaction;
	Info.bCanBeAttacked = bCanBeAttacked;
	Info.bCanTrade = bCanTrade;
	
	// Load icon if set
	if (!FactionIcon.IsNull())
	{
		Info.FactionIcon = FactionIcon.LoadSynchronous();
	}
	
	return Info;
}

FPrimaryAssetId URTSFactionDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSFaction"), FactionName);
}

