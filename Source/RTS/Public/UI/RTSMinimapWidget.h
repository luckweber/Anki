// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "RTSMinimapWidget.generated.h"

class ARTSCharacterBase;
class ARTSPlayerController;
class UImage;
class UCanvasPanel;

/**
 * URTSMinimapWidget
 * 
 * Minimap widget showing world overview, units, and camera position.
 */
UCLASS()
class RTS_API URTSMinimapWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSMinimapWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Set world bounds for minimap */
	UFUNCTION(BlueprintCallable, Category = "RTS|Minimap")
	void SetWorldBounds(FVector2D MinBounds, FVector2D MaxBounds);

	/** Update unit positions on minimap */
	UFUNCTION(BlueprintCallable, Category = "RTS|Minimap")
	void UpdateUnitPositions();

	/** Update camera position indicator */
	UFUNCTION(BlueprintCallable, Category = "RTS|Minimap")
	void UpdateCameraPosition();

	/** Handle minimap click (move camera) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Minimap")
	void OnMinimapClicked(FVector2D ClickPosition);

	/** Show/hide minimap */
	UFUNCTION(BlueprintCallable, Category = "RTS|Minimap")
	void SetMinimapVisible(bool bVisible);

protected:
	/** Minimap background image */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Minimap")
	UImage* MinimapBackground;

	/** Canvas for unit icons */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Minimap")
	UCanvasPanel* UnitCanvas;

	/** Camera view indicator */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Minimap")
	UImage* CameraViewIndicator;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Minimap size in pixels */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap", meta = (ClampMin = "100"))
	float MinimapSize = 200.0f;

	/** World bounds (min) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	FVector2D WorldMinBounds = FVector2D(-5000.0f, -5000.0f);

	/** World bounds (max) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	FVector2D WorldMaxBounds = FVector2D(5000.0f, 5000.0f);

	/** Show friendly units? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	bool bShowFriendlyUnits = true;

	/** Show enemy units? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	bool bShowEnemyUnits = true;

	/** Show buildings? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	bool bShowBuildings = true;

	/** Update interval in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap", meta = (ClampMin = "0.1"))
	float UpdateInterval = 0.1f;

	/** Unit icon size */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap", meta = (ClampMin = "4"))
	float UnitIconSize = 8.0f;

	/** Friendly unit color */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	FLinearColor FriendlyUnitColor = FLinearColor::Green;

	/** Enemy unit color */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	FLinearColor EnemyUnitColor = FLinearColor::Red;

	/** Building color */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Minimap")
	FLinearColor BuildingColor = FLinearColor::Blue;

private:
	/** Player controller reference */
	UPROPERTY()
	ARTSPlayerController* PlayerController;

	/** Time since last update */
	float TimeSinceUpdate = 0.0f;

	/** Unit icon widgets (pooled) */
	UPROPERTY()
	TMap<ARTSCharacterBase*, UImage*> UnitIcons;

	/** Convert world position to minimap position */
	FVector2D WorldToMinimap(FVector WorldPosition) const;

	/** Create or get unit icon */
	UImage* GetOrCreateUnitIcon(ARTSCharacterBase* Unit);

	/** Remove unit icon */
	void RemoveUnitIcon(ARTSCharacterBase* Unit);
};

