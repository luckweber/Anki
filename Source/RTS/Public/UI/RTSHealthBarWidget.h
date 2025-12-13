// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "RTSHealthBarWidget.generated.h"

class ARTSCharacterBase;
class UProgressBar;
class UTextBlock;
class UImage;

/**
 * URTSHealthBarWidget
 * 
 * Widget for displaying unit health bar above character.
 * World-space widget that follows the unit.
 */
UCLASS()
class RTS_API URTSHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSHealthBarWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Set the character this health bar represents */
	UFUNCTION(BlueprintCallable, Category = "RTS|HealthBar")
	void SetCharacter(ARTSCharacterBase* InCharacter);

	/** Update health bar values */
	UFUNCTION(BlueprintCallable, Category = "RTS|HealthBar")
	void UpdateHealth(float CurrentHealth, float MaxHealth);

	/** Update stamina bar values */
	UFUNCTION(BlueprintCallable, Category = "RTS|HealthBar")
	void UpdateStamina(float CurrentStamina, float MaxStamina);

	/** Show/hide health bar */
	void SetHealthBarVisibility(bool bVisible);

	/** Set health bar color based on health percent */
	UFUNCTION(BlueprintCallable, Category = "RTS|HealthBar")
	void SetHealthColor(float HealthPercent);

	/** Show damage number */
	UFUNCTION(BlueprintCallable, Category = "RTS|HealthBar")
	void ShowDamageNumber(float Damage, bool bIsCritical = false);

protected:
	/** Character this widget represents */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|HealthBar")
	ARTSCharacterBase* Character;

	/** Health progress bar */
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	/** Stamina progress bar (optional) */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|HealthBar")
	UProgressBar* StaminaBar;

	/** Health text (optional) */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|HealthBar")
	UTextBlock* HealthText;

	/** Character name text */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|HealthBar")
	UTextBlock* NameText;

	/** Background image */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|HealthBar")
	UImage* BackgroundImage;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Show health bar when damaged? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	bool bShowWhenDamaged = true;

	/** Show health bar when selected? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	bool bShowWhenSelected = true;

	/** Always show health bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	bool bAlwaysShow = false;

	/** Health threshold to show bar (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar", meta = (ClampMin = "0", ClampMax = "1"))
	float ShowHealthThreshold = 0.95f;

	/** Show stamina bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	bool bShowStamina = false;

	/** Health bar colors */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	FLinearColor HealthyColor = FLinearColor::Green;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	FLinearColor DamagedColor = FLinearColor::Yellow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar")
	FLinearColor CriticalColor = FLinearColor::Red;

	/** Fade out time when hiding */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|HealthBar", meta = (ClampMin = "0"))
	float FadeOutTime = 2.0f;

private:
	/** Current opacity for fade */
	float CurrentOpacity = 1.0f;

	/** Time since last update */
	float TimeSinceUpdate = 0.0f;

	/** Update visibility based on conditions */
	void UpdateVisibility();
};

