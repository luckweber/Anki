// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RTSSquadManager.generated.h"

class ARTSCharacterBase;

/**
 * FRTSSquad
 * 
 * Represents a group of units that can be assigned to a control group.
 */
USTRUCT(BlueprintType)
struct FRTSSquad
{
	GENERATED_BODY()

	/** Units in this squad */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Squad")
	TArray<ARTSCharacterBase*> Members;

	/** Squad name/identifier */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|Squad")
	FString SquadName;

	/** Is this squad active? */
	bool IsValid() const { return Members.Num() > 0; }

	/** Get center position of squad */
	FVector GetCenterPosition() const;

	/** Remove dead/invalid members */
	void CleanupMembers();
};

/**
 * URTSSquadManager
 * 
 * Manages control groups (squads) for the player.
 * Allows assigning units to number keys (1-9) for quick selection.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSSquadManager : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSSquadManager();

	// ============================================
	// SQUAD MANAGEMENT
	// ============================================

	/** Assign units to a control group (0-9) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Squad")
	void AssignToControlGroup(int32 GroupIndex, const TArray<ARTSCharacterBase*>& Units);

	/** Add units to existing control group */
	UFUNCTION(BlueprintCallable, Category = "RTS|Squad")
	void AddToControlGroup(int32 GroupIndex, const TArray<ARTSCharacterBase*>& Units);

	/** Get units in a control group */
	UFUNCTION(BlueprintCallable, Category = "RTS|Squad")
	TArray<ARTSCharacterBase*> GetControlGroup(int32 GroupIndex) const;

	/** Clear a control group */
	UFUNCTION(BlueprintCallable, Category = "RTS|Squad")
	void ClearControlGroup(int32 GroupIndex);

	/** Check if control group has units */
	UFUNCTION(BlueprintPure, Category = "RTS|Squad")
	bool HasControlGroup(int32 GroupIndex) const;

	// ============================================
	// FORMATION
	// ============================================

	/** Calculate positions for units in a formation */
	UFUNCTION(BlueprintCallable, Category = "RTS|Squad")
	TArray<FVector> CalculateFormationPositions(FVector Center, FVector Forward, int32 UnitCount, float Spacing = 150.0f);

	/** Get formation position for a specific unit */
	UFUNCTION(BlueprintPure, Category = "RTS|Squad")
	FVector GetFormationPosition(int32 UnitIndex, FVector Center, FVector Forward, int32 TotalUnits, float Spacing = 150.0f);

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Maximum number of control groups */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS|Squad")
	int32 MaxControlGroups = 10;

	/** Default spacing between units in formation */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Squad")
	float DefaultFormationSpacing = 150.0f;

protected:
	virtual void BeginPlay() override;

private:
	/** Control groups (0-9) */
	UPROPERTY()
	TArray<FRTSSquad> ControlGroups;

	/** Cleanup invalid references in all groups */
	void CleanupAllGroups();
};

// ============================================
// FORMATION TYPES
// ============================================

UENUM(BlueprintType)
enum class ERTSFormationType : uint8
{
	Line        UMETA(DisplayName = "Line"),
	Column      UMETA(DisplayName = "Column"),
	Wedge       UMETA(DisplayName = "Wedge"),
	Box         UMETA(DisplayName = "Box"),
	Circle      UMETA(DisplayName = "Circle"),
	Scattered   UMETA(DisplayName = "Scattered")
};

