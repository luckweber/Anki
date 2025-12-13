// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "RTSWidgetComponent.generated.h"

class UUserWidget;

/**
 * URTSWidgetComponent
 * 
 * Component for attaching UI widgets to actors in 3D space.
 * Used for health bars above units.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	URTSWidgetComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Set widget class and initialize */
	UFUNCTION(BlueprintCallable, Category = "RTS|Widget")
	void SetWidgetClass(TSubclassOf<UUserWidget> InWidgetClass);

	/** Update widget visibility based on conditions */
	UFUNCTION(BlueprintCallable, Category = "RTS|Widget")
	void UpdateVisibility();

	/** Show widget */
	UFUNCTION(BlueprintCallable, Category = "RTS|Widget")
	void ShowWidget();

	/** Hide widget */
	UFUNCTION(BlueprintCallable, Category = "RTS|Widget")
	void HideWidget();

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Show when selected? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget")
	bool bShowWhenSelected = true;

	/** Show when damaged? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget")
	bool bShowWhenDamaged = true;

	/** Always show? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget")
	bool bAlwaysShow = false;

	/** Health threshold to show (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget", meta = (ClampMin = "0", ClampMax = "1"))
	float ShowHealthThreshold = 0.95f;

	/** Fade out time when hiding */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget", meta = (ClampMin = "0"))
	float FadeOutTime = 2.0f;

	/** Widget size in world units */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget", meta = (ClampMin = "1"))
	FVector2D WidgetSize = FVector2D(100.0f, 20.0f);

	/** Offset above actor */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Widget")
	FVector WidgetOffset = FVector(0.0f, 0.0f, 150.0f);

protected:
	/** Current opacity */
	float CurrentOpacity = 1.0f;

	/** Update widget position */
	void UpdateWidgetPosition();
};

