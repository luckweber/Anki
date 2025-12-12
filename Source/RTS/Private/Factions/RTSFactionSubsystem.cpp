// Copyright Epic Games, Inc. All Rights Reserved.

#include "Factions/RTSFactionSubsystem.h"

void URTSFactionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	InitializeDefaultFactions();
}

void URTSFactionSubsystem::Deinitialize()
{
	Factions.Empty();
	FactionRelations.Empty();
	PlayerReputations.Empty();
	Super::Deinitialize();
}

void URTSFactionSubsystem::InitializeDefaultFactions()
{
	// Player factions
	for (int32 i = 1; i <= 4; i++)
	{
		FRTSFactionInfo PlayerFaction;
		PlayerFaction.FactionID = i;
		PlayerFaction.FactionName = FString::Printf(TEXT("Player %d"), i);
		PlayerFaction.bIsPlayerFaction = true;
		
		// Different colors for each player
		switch (i)
		{
			case 1: PlayerFaction.FactionColor = FLinearColor::Blue; break;
			case 2: PlayerFaction.FactionColor = FLinearColor::Red; break;
			case 3: PlayerFaction.FactionColor = FLinearColor::Green; break;
			case 4: PlayerFaction.FactionColor = FLinearColor::Yellow; break;
		}
		
		RegisterFaction(PlayerFaction);
	}

	// Bandits
	{
		FRTSFactionInfo Faction;
		Faction.FactionID = RTSFactions::Bandits;
		Faction.FactionName = TEXT("Bandits");
		Faction.FactionColor = FLinearColor(0.5f, 0.3f, 0.1f);
		Faction.bCanTrade = false;
		RegisterFaction(Faction);
	}

	// Traders
	{
		FRTSFactionInfo Faction;
		Faction.FactionID = RTSFactions::Traders;
		Faction.FactionName = TEXT("Traders Guild");
		Faction.FactionColor = FLinearColor(0.8f, 0.7f, 0.2f);
		Faction.bCanTrade = true;
		RegisterFaction(Faction);
	}

	// Wildlife
	{
		FRTSFactionInfo Faction;
		Faction.FactionID = RTSFactions::Wildlife;
		Faction.FactionName = TEXT("Wildlife");
		Faction.FactionColor = FLinearColor(0.3f, 0.6f, 0.3f);
		Faction.bCanTrade = false;
		RegisterFaction(Faction);
	}

	// Setup default relationships
	// Bandits hostile to everyone except wildlife
	for (int32 i = 1; i <= 4; i++)
	{
		SetFactionRelation(RTSFactions::Bandits, i, ERTSFactionRelation::Hostile);
	}
	SetFactionRelation(RTSFactions::Bandits, RTSFactions::Traders, ERTSFactionRelation::Hostile);

	// Traders friendly to players
	for (int32 i = 1; i <= 4; i++)
	{
		SetFactionRelation(RTSFactions::Traders, i, ERTSFactionRelation::Friendly);
	}

	// Wildlife neutral to everyone
	// (default is neutral, so no need to set)
}

// ============================================
// FACTION MANAGEMENT
// ============================================

void URTSFactionSubsystem::RegisterFaction(const FRTSFactionInfo& FactionInfo)
{
	Factions.Add(FactionInfo.FactionID, FactionInfo);
	UE_LOG(LogTemp, Log, TEXT("Registered faction: %s (ID: %d)"), *FactionInfo.FactionName, FactionInfo.FactionID);
}

FRTSFactionInfo URTSFactionSubsystem::GetFactionInfo(int32 FactionID) const
{
	const FRTSFactionInfo* Info = Factions.Find(FactionID);
	return Info ? *Info : FRTSFactionInfo();
}

TArray<FRTSFactionInfo> URTSFactionSubsystem::GetAllFactions() const
{
	TArray<FRTSFactionInfo> Result;
	Factions.GenerateValueArray(Result);
	return Result;
}

bool URTSFactionSubsystem::DoesFactionExist(int32 FactionID) const
{
	return Factions.Contains(FactionID);
}

// ============================================
// RELATIONSHIPS
// ============================================

void URTSFactionSubsystem::SetFactionRelation(int32 FactionA, int32 FactionB, ERTSFactionRelation Relation)
{
	if (FactionA == FactionB)
	{
		return; // Can't set relation with self
	}

	int64 Key = GetFactionPairKey(FactionA, FactionB);
	ERTSFactionRelation OldRelation = GetFactionRelation(FactionA, FactionB);
	
	FactionRelations.Add(Key, Relation);

	if (OldRelation != Relation)
	{
		OnRelationChanged.Broadcast(FactionA, FactionB, Relation);
	}
}

ERTSFactionRelation URTSFactionSubsystem::GetFactionRelation(int32 FactionA, int32 FactionB) const
{
	if (FactionA == FactionB)
	{
		return ERTSFactionRelation::Allied; // Same faction = allied
	}

	int64 Key = GetFactionPairKey(FactionA, FactionB);
	const ERTSFactionRelation* Relation = FactionRelations.Find(Key);
	
	return Relation ? *Relation : ERTSFactionRelation::Neutral;
}

bool URTSFactionSubsystem::AreFactionsHostile(int32 FactionA, int32 FactionB) const
{
	ERTSFactionRelation Relation = GetFactionRelation(FactionA, FactionB);
	return Relation == ERTSFactionRelation::Hostile || Relation == ERTSFactionRelation::AtWar;
}

bool URTSFactionSubsystem::AreFactionsAllied(int32 FactionA, int32 FactionB) const
{
	ERTSFactionRelation Relation = GetFactionRelation(FactionA, FactionB);
	return Relation == ERTSFactionRelation::Allied || FactionA == FactionB;
}

bool URTSFactionSubsystem::CanAttack(int32 AttackerFaction, int32 TargetFaction) const
{
	if (AttackerFaction == TargetFaction)
	{
		return false; // Can't attack own faction
	}

	// Check if target faction can be attacked
	FRTSFactionInfo TargetInfo = GetFactionInfo(TargetFaction);
	if (!TargetInfo.bCanBeAttacked)
	{
		return false;
	}

	// Can attack if hostile or at war
	return AreFactionsHostile(AttackerFaction, TargetFaction);
}

// ============================================
// REPUTATION
// ============================================

void URTSFactionSubsystem::SetReputation(int32 PlayerFactionID, int32 TargetFactionID, int32 Reputation)
{
	int64 Key = GetFactionPairKey(PlayerFactionID, TargetFactionID);
	int32 ClampedRep = FMath::Clamp(Reputation, -100, 100);
	
	PlayerReputations.Add(Key, ClampedRep);
	OnReputationChanged.Broadcast(PlayerFactionID, TargetFactionID, ClampedRep);

	// Update relationship based on reputation
	FRTSFactionReputation RepData;
	RepData.ReputationValue = ClampedRep;
	SetFactionRelation(PlayerFactionID, TargetFactionID, RepData.GetRelation());
}

void URTSFactionSubsystem::ModifyReputation(int32 PlayerFactionID, int32 TargetFactionID, int32 Delta)
{
	int32 CurrentRep = GetReputation(PlayerFactionID, TargetFactionID);
	SetReputation(PlayerFactionID, TargetFactionID, CurrentRep + Delta);
}

int32 URTSFactionSubsystem::GetReputation(int32 PlayerFactionID, int32 TargetFactionID) const
{
	int64 Key = GetFactionPairKey(PlayerFactionID, TargetFactionID);
	const int32* Rep = PlayerReputations.Find(Key);
	return Rep ? *Rep : 0;
}

ERTSFactionRelation URTSFactionSubsystem::GetReputationRelation(int32 PlayerFactionID, int32 TargetFactionID) const
{
	FRTSFactionReputation RepData;
	RepData.ReputationValue = GetReputation(PlayerFactionID, TargetFactionID);
	return RepData.GetRelation();
}

// ============================================
// HELPERS
// ============================================

URTSFactionSubsystem* URTSFactionSubsystem::GetFactionSubsystem(UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}

	UWorld* World = WorldContextObject->GetWorld();
	if (!World)
	{
		return nullptr;
	}

	return World->GetSubsystem<URTSFactionSubsystem>();
}

int64 URTSFactionSubsystem::GetFactionPairKey(int32 FactionA, int32 FactionB) const
{
	// Always use smaller ID first for consistent key
	int32 First = FMath::Min(FactionA, FactionB);
	int32 Second = FMath::Max(FactionA, FactionB);
	return ((int64)First << 32) | (int64)Second;
}

