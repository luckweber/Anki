// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "RTSFactionTypes.generated.h"

/**
 * ERTSFactionRelation
 * 
 * Relation status between two factions.
 */
UENUM(BlueprintType)
enum class ERTSFactionRelation : uint8
{
	Neutral     UMETA(DisplayName = "Neutral"),
	Friendly    UMETA(DisplayName = "Friendly"),
	Allied      UMETA(DisplayName = "Allied"),
	Hostile     UMETA(DisplayName = "Hostile"),
	AtWar       UMETA(DisplayName = "At War")
};

/**
 * FRTSFactionInfo
 * 
 * Information about a faction.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSFactionInfo
{
	GENERATED_BODY()

	FRTSFactionInfo()
		: FactionID(0)
		, FactionName(TEXT("Unknown"))
		, FactionColor(FLinearColor::Gray)
		, bIsPlayerFaction(false)
		, bCanBeAttacked(true)
		, bCanTrade(true)
	{
	}

	/** Unique faction identifier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	int32 FactionID;

	/** Display name of the faction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FString FactionName;

	/** Faction description/lore */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FText FactionDescription;

	/** Color for UI and unit tinting */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FLinearColor FactionColor;

	/** Is this a player-controlled faction? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	bool bIsPlayerFaction;

	/** Can this faction be attacked? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	bool bCanBeAttacked;

	/** Can trade with this faction? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	bool bCanTrade;

	/** Faction icon/emblem */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	UTexture2D* FactionIcon;
};

/**
 * FRTSFactionReputation
 * 
 * Reputation data between player and a faction.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSFactionReputation
{
	GENERATED_BODY()

	FRTSFactionReputation()
		: FactionID(0)
		, ReputationValue(0)
	{
	}

	/** Faction this reputation is for */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reputation")
	int32 FactionID;

	/** Reputation value (-100 to 100) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reputation")
	int32 ReputationValue;

	/** Get relation based on reputation */
	ERTSFactionRelation GetRelation() const
	{
		if (ReputationValue >= 75) return ERTSFactionRelation::Allied;
		if (ReputationValue >= 25) return ERTSFactionRelation::Friendly;
		if (ReputationValue >= -25) return ERTSFactionRelation::Neutral;
		if (ReputationValue >= -75) return ERTSFactionRelation::Hostile;
		return ERTSFactionRelation::AtWar;
	}
};

/**
 * FRTSFactionRelationship
 * 
 * Relationship between two factions.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSFactionRelationship
{
	GENERATED_BODY()

	FRTSFactionRelationship()
		: FactionA(0)
		, FactionB(0)
		, Relation(ERTSFactionRelation::Neutral)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	int32 FactionA;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	int32 FactionB;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	ERTSFactionRelation Relation;
};

// Well-known faction IDs
namespace RTSFactions
{
	constexpr int32 None = 0;
	constexpr int32 Player1 = 1;
	constexpr int32 Player2 = 2;
	constexpr int32 Player3 = 3;
	constexpr int32 Player4 = 4;
	constexpr int32 Bandits = 100;
	constexpr int32 Traders = 101;
	constexpr int32 Wildlife = 102;
	constexpr int32 Slavers = 103;
	constexpr int32 HolyNation = 104;
	constexpr int32 Shek = 105;
	constexpr int32 Hivers = 106;
	constexpr int32 Skeletons = 107;
}

