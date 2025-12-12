// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSFormationManager.h"

TArray<FVector> URTSFormationManager::CalculateFormation(
	ERTSFormation Formation,
	FVector Center,
	FVector Forward,
	int32 UnitCount,
	float Spacing)
{
	// Normalize forward on XY plane
	Forward.Z = 0;
	if (!Forward.Normalize())
	{
		Forward = FVector::ForwardVector;
	}

	switch (Formation)
	{
		case ERTSFormation::Line:
			return CalculateLineFormation(Center, Forward, UnitCount, Spacing);
		case ERTSFormation::Column:
			return CalculateColumnFormation(Center, Forward, UnitCount, Spacing);
		case ERTSFormation::Wedge:
			return CalculateWedgeFormation(Center, Forward, UnitCount, Spacing);
		case ERTSFormation::Box:
			return CalculateBoxFormation(Center, Forward, UnitCount, Spacing);
		case ERTSFormation::Circle:
			return CalculateCircleFormation(Center, Forward, UnitCount, Spacing);
		case ERTSFormation::Staggered:
			return CalculateStaggeredFormation(Center, Forward, UnitCount, Spacing);
		default:
			// None - all units go to center
			TArray<FVector> Positions;
			for (int32 i = 0; i < UnitCount; i++)
			{
				Positions.Add(Center);
			}
			return Positions;
	}
}

FVector URTSFormationManager::GetRightVector(FVector Forward)
{
	Forward.Z = 0;
	Forward.Normalize();
	return FVector::CrossProduct(FVector::UpVector, Forward);
}

// ============================================
// LINE FORMATION
// ============================================
// Units spread horizontally perpendicular to movement direction
//     1   2   3   4   5
//           ^
//        Forward

TArray<FVector> URTSFormationManager::CalculateLineFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;
	FVector Right = GetRightVector(Forward);

	float TotalWidth = (UnitCount - 1) * Spacing;
	FVector StartPos = Center - Right * (TotalWidth * 0.5f);

	for (int32 i = 0; i < UnitCount; i++)
	{
		Positions.Add(StartPos + Right * (i * Spacing));
	}

	return Positions;
}

// ============================================
// COLUMN FORMATION
// ============================================
// Units in a single file behind the leader
//     1
//     2
//     3
//     4
//     ^
//  Forward

TArray<FVector> URTSFormationManager::CalculateColumnFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;

	for (int32 i = 0; i < UnitCount; i++)
	{
		// First unit at center, others behind
		Positions.Add(Center - Forward * (i * Spacing));
	}

	return Positions;
}

// ============================================
// WEDGE FORMATION
// ============================================
// V-shape with leader at front
//       1
//     2   3
//   4       5
//       ^
//    Forward

TArray<FVector> URTSFormationManager::CalculateWedgeFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;
	FVector Right = GetRightVector(Forward);

	// Leader at front
	Positions.Add(Center);

	int32 Row = 1;
	int32 UnitsPlaced = 1;

	while (UnitsPlaced < UnitCount)
	{
		// Each row has 2 units (left and right)
		FVector RowCenter = Center - Forward * (Row * Spacing);
		
		// Left unit
		if (UnitsPlaced < UnitCount)
		{
			Positions.Add(RowCenter - Right * (Row * Spacing * 0.7f));
			UnitsPlaced++;
		}
		
		// Right unit
		if (UnitsPlaced < UnitCount)
		{
			Positions.Add(RowCenter + Right * (Row * Spacing * 0.7f));
			UnitsPlaced++;
		}

		Row++;
	}

	return Positions;
}

// ============================================
// BOX FORMATION
// ============================================
// Rectangular grid
//   1  2  3
//   4  5  6
//   7  8  9
//      ^
//   Forward

TArray<FVector> URTSFormationManager::CalculateBoxFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;
	FVector Right = GetRightVector(Forward);

	// Calculate grid dimensions
	int32 Columns = FMath::CeilToInt(FMath::Sqrt((float)UnitCount));
	int32 Rows = FMath::CeilToInt((float)UnitCount / Columns);

	// Calculate offsets to center the grid
	float WidthOffset = (Columns - 1) * Spacing * 0.5f;
	float DepthOffset = (Rows - 1) * Spacing * 0.5f;

	int32 UnitIndex = 0;
	for (int32 Row = 0; Row < Rows && UnitIndex < UnitCount; Row++)
	{
		for (int32 Col = 0; Col < Columns && UnitIndex < UnitCount; Col++)
		{
			FVector Offset = Right * (Col * Spacing - WidthOffset) 
			               - Forward * (Row * Spacing - DepthOffset);
			Positions.Add(Center + Offset);
			UnitIndex++;
		}
	}

	return Positions;
}

// ============================================
// CIRCLE FORMATION
// ============================================
// Units arranged in a circle facing outward

TArray<FVector> URTSFormationManager::CalculateCircleFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;

	if (UnitCount <= 0)
	{
		return Positions;
	}

	if (UnitCount == 1)
	{
		Positions.Add(Center);
		return Positions;
	}

	// Calculate radius based on spacing and unit count
	float Circumference = UnitCount * Spacing;
	float Radius = Circumference / (2 * PI);

	float AngleStep = 360.0f / UnitCount;

	for (int32 i = 0; i < UnitCount; i++)
	{
		float Angle = FMath::DegreesToRadians(i * AngleStep);
		FVector Offset(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0);
		Positions.Add(Center + Offset);
	}

	return Positions;
}

// ============================================
// STAGGERED FORMATION
// ============================================
// Checkerboard pattern for better coverage
//   1     3     5
//     2     4
//   6     8    10
//     7     9
//         ^
//      Forward

TArray<FVector> URTSFormationManager::CalculateStaggeredFormation(FVector Center, FVector Forward, int32 UnitCount, float Spacing)
{
	TArray<FVector> Positions;
	FVector Right = GetRightVector(Forward);

	int32 Columns = FMath::CeilToInt(FMath::Sqrt((float)UnitCount * 1.5f));
	int32 Rows = FMath::CeilToInt((float)UnitCount / Columns);

	float WidthOffset = (Columns - 1) * Spacing * 0.5f;
	float DepthOffset = (Rows - 1) * Spacing * 0.5f;

	int32 UnitIndex = 0;
	for (int32 Row = 0; Row < Rows * 2 && UnitIndex < UnitCount; Row++)
	{
		bool bOddRow = (Row % 2 == 1);
		float RowOffset = bOddRow ? Spacing * 0.5f : 0.0f;
		int32 ColsInRow = bOddRow ? Columns - 1 : Columns;
		float CurrentWidthOffset = bOddRow ? (ColsInRow - 1) * Spacing * 0.5f : WidthOffset;

		for (int32 Col = 0; Col < ColsInRow && UnitIndex < UnitCount; Col++)
		{
			FVector Offset = Right * (Col * Spacing - CurrentWidthOffset + RowOffset)
			               - Forward * ((Row / 2) * Spacing - DepthOffset);
			Positions.Add(Center + Offset);
			UnitIndex++;
		}
	}

	return Positions;
}

