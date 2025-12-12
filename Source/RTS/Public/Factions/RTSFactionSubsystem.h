// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "RTSFactionTypes.h"
#include "RTSFactionSubsystem.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnReputationChanged, int32, PlayerFactionID, int32, TargetFactionID, int32, NewReputation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnRelationChanged, int32, FactionA, int32, FactionB, ERTSFactionRelation, NewRelation);

/**
 * URTSFactionSubsystem
 * 
 * World subsystem that manages all factions, their relationships, and reputation.
 * Access via GetWorld()->GetSubsystem<URTSFactionSubsystem>()
 */
UCLASS()
class RTS_API URTSFactionSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ============================================
	// FACTION MANAGEMENT
	// ============================================

	/** Register a new faction */
	UFUNCTION(BlueprintCallable, Category = "RTS|Factions")
	void RegisterFaction(const FRTSFactionInfo& FactionInfo);

	/** Get faction info by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	FRTSFactionInfo GetFactionInfo(int32 FactionID) const;

	/** Get all registered factions */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	TArray<FRTSFactionInfo> GetAllFactions() const;

	/** Check if faction exists */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	bool DoesFactionExist(int32 FactionID) const;

	// ============================================
	// RELATIONSHIPS
	// ============================================

	/** Set relationship between two factions */
	UFUNCTION(BlueprintCallable, Category = "RTS|Factions")
	void SetFactionRelation(int32 FactionA, int32 FactionB, ERTSFactionRelation Relation);

	/** Get relationship between two factions */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	ERTSFactionRelation GetFactionRelation(int32 FactionA, int32 FactionB) const;

	/** Are these factions hostile to each other? */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	bool AreFactionsHostile(int32 FactionA, int32 FactionB) const;

	/** Are these factions allied? */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	bool AreFactionsAllied(int32 FactionA, int32 FactionB) const;

	/** Can faction A attack faction B? */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	bool CanAttack(int32 AttackerFaction, int32 TargetFaction) const;

	// ============================================
	// REPUTATION
	// ============================================

	/** Set reputation between player faction and another faction */
	UFUNCTION(BlueprintCallable, Category = "RTS|Factions")
	void SetReputation(int32 PlayerFactionID, int32 TargetFactionID, int32 Reputation);

	/** Modify reputation (add/subtract) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Factions")
	void ModifyReputation(int32 PlayerFactionID, int32 TargetFactionID, int32 Delta);

	/** Get reputation value */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	int32 GetReputation(int32 PlayerFactionID, int32 TargetFactionID) const;

	/** Get relation based on reputation */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions")
	ERTSFactionRelation GetReputationRelation(int32 PlayerFactionID, int32 TargetFactionID) const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Factions")
	FOnReputationChanged OnReputationChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Factions")
	FOnRelationChanged OnRelationChanged;

	// ============================================
	// STATIC HELPERS
	// ============================================

	/** Get faction subsystem from world */
	UFUNCTION(BlueprintPure, Category = "RTS|Factions", meta = (WorldContext = "WorldContextObject"))
	static URTSFactionSubsystem* GetFactionSubsystem(UObject* WorldContextObject);

protected:
	/** Initialize default factions */
	void InitializeDefaultFactions();

	/** Get unique key for faction pair */
	int64 GetFactionPairKey(int32 FactionA, int32 FactionB) const;

private:
	/** All registered factions */
	UPROPERTY()
	TMap<int32, FRTSFactionInfo> Factions;

	/** Relationships between factions */
	UPROPERTY()
	TMap<int64, ERTSFactionRelation> FactionRelations;

	/** Player reputation with factions */
	UPROPERTY()
	TMap<int64, int32> PlayerReputations;
};

