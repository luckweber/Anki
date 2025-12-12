// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSFactionComponent.h"
#include "Factions/RTSFactionSubsystem.h"
#include "Net/UnrealNetwork.h"

URTSFactionComponent::URTSFactionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	FactionID = RTSFactions::None;
}

void URTSFactionComponent::BeginPlay()
{
	Super::BeginPlay();

	// Set default faction if specified
	if (DefaultFactionID != RTSFactions::None)
	{
		SetFactionID(DefaultFactionID);
	}
}

void URTSFactionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(URTSFactionComponent, FactionID);
}

// ============================================
// FACTION
// ============================================

void URTSFactionComponent::SetFactionID(int32 NewFactionID)
{
	if (FactionID != NewFactionID)
	{
		int32 OldFaction = FactionID;
		FactionID = NewFactionID;
		OnFactionChanged.Broadcast(OldFaction, NewFactionID);
	}
}

FRTSFactionInfo URTSFactionComponent::GetFactionInfo() const
{
	if (URTSFactionSubsystem* Subsystem = GetFactionSubsystem())
	{
		return Subsystem->GetFactionInfo(FactionID);
	}
	return FRTSFactionInfo();
}

FLinearColor URTSFactionComponent::GetFactionColor() const
{
	return GetFactionInfo().FactionColor;
}

// ============================================
// RELATIONSHIPS
// ============================================

bool URTSFactionComponent::IsHostileTo(AActor* OtherActor) const
{
	ERTSFactionRelation Relation = GetRelationTo(OtherActor);
	return Relation == ERTSFactionRelation::Hostile || Relation == ERTSFactionRelation::AtWar;
}

bool URTSFactionComponent::IsFriendlyTo(AActor* OtherActor) const
{
	ERTSFactionRelation Relation = GetRelationTo(OtherActor);
	return Relation == ERTSFactionRelation::Friendly || Relation == ERTSFactionRelation::Allied;
}

bool URTSFactionComponent::IsAlliedWith(AActor* OtherActor) const
{
	ERTSFactionRelation Relation = GetRelationTo(OtherActor);
	return Relation == ERTSFactionRelation::Allied;
}

bool URTSFactionComponent::IsNeutralTo(AActor* OtherActor) const
{
	return GetRelationTo(OtherActor) == ERTSFactionRelation::Neutral;
}

ERTSFactionRelation URTSFactionComponent::GetRelationTo(AActor* OtherActor) const
{
	if (!OtherActor)
	{
		return ERTSFactionRelation::Neutral;
	}

	URTSFactionComponent* OtherFaction = GetFactionComponent(OtherActor);
	if (!OtherFaction)
	{
		return ERTSFactionRelation::Neutral;
	}

	// Same faction = allied
	if (FactionID == OtherFaction->GetFactionID())
	{
		return ERTSFactionRelation::Allied;
	}

	// Query subsystem for relationship
	if (URTSFactionSubsystem* Subsystem = GetFactionSubsystem())
	{
		return Subsystem->GetFactionRelation(FactionID, OtherFaction->GetFactionID());
	}

	return ERTSFactionRelation::Neutral;
}

bool URTSFactionComponent::CanAttack(AActor* OtherActor) const
{
	if (!OtherActor || OtherActor == GetOwner())
	{
		return false;
	}

	URTSFactionComponent* OtherFaction = GetFactionComponent(OtherActor);
	if (!OtherFaction)
	{
		return true; // Can attack non-faction actors
	}

	// Can't attack own faction
	if (FactionID == OtherFaction->GetFactionID())
	{
		return false;
	}

	// Check if hostile
	return IsHostileTo(OtherActor);
}

// ============================================
// HELPERS
// ============================================

URTSFactionSubsystem* URTSFactionComponent::GetFactionSubsystem() const
{
	return URTSFactionSubsystem::GetFactionSubsystem(GetOwner());
}

URTSFactionComponent* URTSFactionComponent::GetFactionComponent(AActor* Actor)
{
	if (!Actor)
	{
		return nullptr;
	}
	return Actor->FindComponentByClass<URTSFactionComponent>();
}

void URTSFactionComponent::OnRep_FactionID()
{
	// Faction changed on client - can update visuals here
}

