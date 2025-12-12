// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Factions/RTSFactionTypes.h"
#include "RTSFactionComponent.generated.h"

class URTSFactionSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFactionChanged, int32, OldFaction, int32, NewFaction);

/**
 * URTSFactionComponent
 * 
 * Component that assigns an actor to a faction.
 * Used for determining friend/foe relationships.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSFactionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSFactionComponent();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// FACTION
	// ============================================

	/** Get this actor's faction ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	int32 GetFactionID() const { return FactionID; }

	/** Set this actor's faction */
	UFUNCTION(BlueprintCallable, Category = "RTS|Faction")
	void SetFactionID(int32 NewFactionID);

	/** Get faction info */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	FRTSFactionInfo GetFactionInfo() const;

	/** Get faction color for UI/tinting */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	FLinearColor GetFactionColor() const;

	// ============================================
	// RELATIONSHIPS
	// ============================================

	/** Check if another actor is hostile */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	bool IsHostileTo(AActor* OtherActor) const;

	/** Check if another actor is friendly */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	bool IsFriendlyTo(AActor* OtherActor) const;

	/** Check if another actor is allied (same faction or formal alliance) */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	bool IsAlliedWith(AActor* OtherActor) const;

	/** Check if another actor is neutral */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	bool IsNeutralTo(AActor* OtherActor) const;

	/** Get relation to another actor */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	ERTSFactionRelation GetRelationTo(AActor* OtherActor) const;

	/** Can this actor attack another? */
	UFUNCTION(BlueprintPure, Category = "RTS|Faction")
	bool CanAttack(AActor* OtherActor) const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Faction")
	FOnFactionChanged OnFactionChanged;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Starting faction ID */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Faction")
	int32 DefaultFactionID = RTSFactions::None;

protected:
	/** Get the faction subsystem */
	URTSFactionSubsystem* GetFactionSubsystem() const;

	/** Get faction component from another actor */
	static URTSFactionComponent* GetFactionComponent(AActor* Actor);

private:
	/** Current faction ID */
	UPROPERTY(ReplicatedUsing = OnRep_FactionID)
	int32 FactionID;

	UFUNCTION()
	void OnRep_FactionID();
};

