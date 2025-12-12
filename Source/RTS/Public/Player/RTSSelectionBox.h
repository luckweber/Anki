// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RTSSelectionBox.generated.h"

/**
 * URTSSelectionBox
 * 
 * UI Widget that displays the selection box when dragging to select units.
 * Draws a rectangle from start point to current mouse position.
 */
UCLASS()
class RTS_API URTSSelectionBox : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Start drawing the selection box */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void StartSelection(FVector2D StartPosition);

	/** Update the selection box end position */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void UpdateSelection(FVector2D CurrentPosition);

	/** End selection and hide the box */
	UFUNCTION(BlueprintCallable, Category = "RTS|Selection")
	void EndSelection();

	/** Get the selection rectangle in screen space */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	FBox2D GetSelectionRect() const;

	/** Is selection currently active? */
	UFUNCTION(BlueprintPure, Category = "RTS|Selection")
	bool IsSelecting() const { return bIsSelecting; }

protected:
	virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

	/** Color of the selection box border */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection")
	FLinearColor BoxBorderColor = FLinearColor(0.0f, 1.0f, 0.0f, 1.0f);

	/** Color of the selection box fill */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection")
	FLinearColor BoxFillColor = FLinearColor(0.0f, 1.0f, 0.0f, 0.2f);

	/** Border thickness */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Selection")
	float BorderThickness = 2.0f;

private:
	/** Selection start position */
	FVector2D SelectionStart;

	/** Selection end position */
	FVector2D SelectionEnd;

	/** Is selection active */
	bool bIsSelecting = false;
};

