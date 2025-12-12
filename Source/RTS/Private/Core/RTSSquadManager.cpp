// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSSquadManager.h"
#include "Characters/RTSCharacterBase.h"

// ============================================
// FRTSSquad
// ============================================

FVector FRTSSquad::GetCenterPosition() const
{
	if (Members.Num() == 0)
	{
		return FVector::ZeroVector;
	}

	FVector Center = FVector::ZeroVector;
	int32 ValidCount = 0;

	for (ARTSCharacterBase* Member : Members)
	{
		if (Member && Member->IsAlive())
		{
			Center += Member->GetActorLocation();
			ValidCount++;
		}
	}

	return ValidCount > 0 ? Center / ValidCount : FVector::ZeroVector;
}

void FRTSSquad::CleanupMembers()
{
	Members.RemoveAll([](ARTSCharacterBase* Member)
	{
		return !Member || !Member->IsAlive();
	});
}

// ============================================
// URTSSquadManager
// ============================================

URTSSquadManager::URTSSquadManager()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void URTSSquadManager::BeginPlay()
{
	Super::BeginPlay();

	// Initialize control groups
	ControlGroups.SetNum(MaxControlGroups);
}

// ============================================
// SQUAD MANAGEMENT
// ============================================

void URTSSquadManager::AssignToControlGroup(int32 GroupIndex, const TArray<ARTSCharacterBase*>& Units)
{
	if (GroupIndex < 0 || GroupIndex >= MaxControlGroups)
	{
		return;
	}

	ControlGroups[GroupIndex].Members = Units;
	ControlGroups[GroupIndex].SquadName = FString::Printf(TEXT("Group %d"), GroupIndex + 1);
	ControlGroups[GroupIndex].CleanupMembers();

	UE_LOG(LogTemp, Log, TEXT("Assigned %d units to control group %d"), Units.Num(), GroupIndex);
}

void URTSSquadManager::AddToControlGroup(int32 GroupIndex, const TArray<ARTSCharacterBase*>& Units)
{
	if (GroupIndex < 0 || GroupIndex >= MaxControlGroups)
	{
		return;
	}

	for (ARTSCharacterBase* Unit : Units)
	{
		if (Unit && !ControlGroups[GroupIndex].Members.Contains(Unit))
		{
			ControlGroups[GroupIndex].Members.Add(Unit);
		}
	}

	ControlGroups[GroupIndex].CleanupMembers();
}

TArray<ARTSCharacterBase*> URTSSquadManager::GetControlGroup(int32 GroupIndex) const
{
	if (GroupIndex < 0 || GroupIndex >= MaxControlGroups)
	{
		return TArray<ARTSCharacterBase*>();
	}

	// Return copy with only valid members
	TArray<ARTSCharacterBase*> ValidMembers;
	for (ARTSCharacterBase* Member : ControlGroups[GroupIndex].Members)
	{
		if (Member && Member->IsAlive())
		{
			ValidMembers.Add(Member);
		}
	}

	return ValidMembers;
}

void URTSSquadManager::ClearControlGroup(int32 GroupIndex)
{
	if (GroupIndex < 0 || GroupIndex >= MaxControlGroups)
	{
		return;
	}

	ControlGroups[GroupIndex].Members.Empty();
}

bool URTSSquadManager::HasControlGroup(int32 GroupIndex) const
{
	if (GroupIndex < 0 || GroupIndex >= MaxControlGroups)
	{
		return false;
	}

	// Check if any members are still valid
	for (ARTSCharacterBase* Member : ControlGroups[GroupIndex].Members)
	{
		if (Member && Member->IsAlive())
		{
			return true;
		}
	}

	return false;
}

// ============================================
// FORMATION
// ============================================

TArray<FVector> URTSSquadManager::CalculateFormationPositions(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;
	
	if (UnitCount <= 0)
	{
		return Positions;
	}

	// Normalize forward direction
	Forward.Z = 0;
	Forward.Normalize();
	
	// Calculate right vector
	FVector Right = FVector::CrossProduct(FVector::UpVector, Forward);

	// Calculate grid dimensions (try to make roughly square)
	int32 Columns = FMath::CeilToInt(FMath::Sqrt((float)UnitCount));
	int32 Rows = FMath::CeilToInt((float)UnitCount / Columns);

	// Calculate starting offset to center the formation
	float WidthOffset = (Columns - 1) * Spacing * 0.5f;
	float DepthOffset = (Rows - 1) * Spacing * 0.5f;

	int32 UnitIndex = 0;
	for (int32 Row = 0; Row < Rows && UnitIndex < UnitCount; Row++)
	{
		for (int32 Col = 0; Col < Columns && UnitIndex < UnitCount; Col++)
		{
			FVector Offset = Right * (Col * Spacing - WidthOffset) - Forward * (Row * Spacing - DepthOffset);
			Positions.Add(Center + Offset);
			UnitIndex++;
		}
	}

	return Positions;
}

FVector URTSSquadManager::GetFormationPosition(int32 UnitIndex, FVector Center, FVector Forward, int32 TotalUnits, float Spacing)
{
	TArray<FVector> AllPositions = CalculateFormationPositions(Center, Forward, TotalUnits, Spacing);
	
	if (UnitIndex >= 0 && UnitIndex < AllPositions.Num())
	{
		return AllPositions[UnitIndex];
	}

	return Center;
}

void URTSSquadManager::CleanupAllGroups()
{
	for (FRTSSquad& Squad : ControlGroups)
	{
		Squad.CleanupMembers();
	}
}

