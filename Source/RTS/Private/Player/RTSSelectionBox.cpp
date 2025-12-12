// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RTSSelectionBox.h"
#include "Rendering/DrawElements.h"
#include "Styling/SlateBrush.h"
#include "Framework/Application/SlateApplication.h"
#include "Layout/Geometry.h"

void URTSSelectionBox::StartSelection(FVector2D StartPosition)
{
	SelectionStart = StartPosition;
	SelectionEnd = StartPosition;
	bIsSelecting = true;
	SetVisibility(ESlateVisibility::HitTestInvisible);
}

void URTSSelectionBox::UpdateSelection(FVector2D CurrentPosition)
{
	if (bIsSelecting)
	{
		SelectionEnd = CurrentPosition;
	}
}

void URTSSelectionBox::EndSelection()
{
	bIsSelecting = false;
	SetVisibility(ESlateVisibility::Collapsed);
}

FBox2D URTSSelectionBox::GetSelectionRect() const
{
	FVector2D Min(
		FMath::Min(SelectionStart.X, SelectionEnd.X),
		FMath::Min(SelectionStart.Y, SelectionEnd.Y)
	);
	FVector2D Max(
		FMath::Max(SelectionStart.X, SelectionEnd.X),
		FMath::Max(SelectionStart.Y, SelectionEnd.Y)
	);
	return FBox2D(Min, Max);
}

int32 URTSSelectionBox::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	int32 MaxLayerId = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

	if (!bIsSelecting)
	{
		return MaxLayerId;
	}

	// Calculate box corners
	FVector2D TopLeft(
		FMath::Min(SelectionStart.X, SelectionEnd.X),
		FMath::Min(SelectionStart.Y, SelectionEnd.Y)
	);
	FVector2D BottomRight(
		FMath::Max(SelectionStart.X, SelectionEnd.X),
		FMath::Max(SelectionStart.Y, SelectionEnd.Y)
	);
	FVector2D Size = BottomRight - TopLeft;

	// Create a simple brush for drawing
	FSlateBrush BoxBrush;
	BoxBrush.TintColor = BoxFillColor;
	
	// Draw filled rectangle using slate drawing (new API)
	FVector2f LocalSize = FVector2f(Size);
	FVector2f Translation = FVector2f(TopLeft);
	FSlateLayoutTransform LayoutTransform = FSlateLayoutTransform(Translation);
	FPaintGeometry PaintGeometry = AllottedGeometry.ToPaintGeometry(LocalSize, LayoutTransform);
	FSlateDrawElement::MakeBox(
		OutDrawElements,
		MaxLayerId++,
		PaintGeometry,
		&BoxBrush,
		ESlateDrawEffect::None,
		BoxFillColor
	);

	// Draw border lines using slate drawing
	FLinearColor BorderColor = BoxBorderColor;
	float Thickness = BorderThickness;
	
	// Top
	FSlateDrawElement::MakeLines(
		OutDrawElements,
		MaxLayerId++,
		AllottedGeometry.ToPaintGeometry(),
		TArray<FVector2D>{ TopLeft, FVector2D(BottomRight.X, TopLeft.Y) },
		ESlateDrawEffect::None,
		BorderColor,
		false,
		Thickness
	);
	// Bottom
	FSlateDrawElement::MakeLines(
		OutDrawElements,
		MaxLayerId++,
		AllottedGeometry.ToPaintGeometry(),
		TArray<FVector2D>{ FVector2D(TopLeft.X, BottomRight.Y), BottomRight },
		ESlateDrawEffect::None,
		BorderColor,
		false,
		Thickness
	);
	// Left
	FSlateDrawElement::MakeLines(
		OutDrawElements,
		MaxLayerId++,
		AllottedGeometry.ToPaintGeometry(),
		TArray<FVector2D>{ TopLeft, FVector2D(TopLeft.X, BottomRight.Y) },
		ESlateDrawEffect::None,
		BorderColor,
		false,
		Thickness
	);
	// Right
	FSlateDrawElement::MakeLines(
		OutDrawElements,
		MaxLayerId++,
		AllottedGeometry.ToPaintGeometry(),
		TArray<FVector2D>{ FVector2D(BottomRight.X, TopLeft.Y), BottomRight },
		ESlateDrawEffect::None,
		BorderColor,
		false,
		Thickness
	);

	return MaxLayerId;
}

