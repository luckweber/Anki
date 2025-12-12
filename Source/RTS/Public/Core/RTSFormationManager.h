// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "RTSFormationManager.generated.h"

/**
 * ERTSFormationType
 * 
 * Types of formations available for unit groups.
 */
UENUM(BlueprintType)
enum class ERTSFormation : uint8
{
	None        UMETA(DisplayName = "None - Free Movement"),
	Line        UMETA(DisplayName = "Line Formation"),
	Column      UMETA(DisplayName = "Column Formation"),
	Wedge       UMETA(DisplayName = "Wedge/V Formation"),
	Box         UMETA(DisplayName = "Box Formation"),
	Circle      UMETA(DisplayName = "Circle Formation"),
	Staggered   UMETA(DisplayName = "Staggered Formation")
};

/**
 * URTSFormationManager
 * 
 * Static utility class for calculating formation positions.
 * Used by Squad Manager and Player Controller for group movement.
 */
UCLASS(BlueprintType)
class RTS_API URTSFormationManager : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Calculate positions for units in a formation.
	 * 
	 * @param Formation Type of formation
	 * @param Center Center point of the formation
	 * @param Forward Direction the formation faces
	 * @param UnitCount Number of units
	 * @param Spacing Distance between units
	 * @return Array of positions for each unit
	 */
	UFUNCTION(BlueprintCallable, Category = "RTS|Formation")
	static TArray<FVector> CalculateFormation(
		ERTSFormation Formation,
		FVector Center,
		FVector Forward,
		int32 UnitCount,
		float Spacing = 150.0f
	);

	// Individual formation calculators
	static TArray<FVector> CalculateLineFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);
	static TArray<FVector> CalculateColumnFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);
	static TArray<FVector> CalculateWedgeFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);
	static TArray<FVector> CalculateBoxFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);
	static TArray<FVector> CalculateCircleFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);
	static TArray<FVector> CalculateStaggeredFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing);

	/**
	 * Get the right vector perpendicular to forward (on XY plane).
	 */
	UFUNCTION(BlueprintPure, Category = "RTS|Formation")
	static FVector GetRightVector(FVector Forward);
};

