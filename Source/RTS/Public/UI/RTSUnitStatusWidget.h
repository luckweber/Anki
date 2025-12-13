// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Needs/RTSNeedsTypes.h"
#include "RTSUnitStatusWidget.generated.h"

class ARTSCharacterBase;
class URTSNeedsComponent;

/**
 * URTSUnitStatusWidget
 * 
 * Widget for displaying unit status icons and bars (hunger, fatigue, morale, etc.)
 * Used in unit info panel or HUD.
 */
UCLASS()
class RTS_API URTSUnitStatusWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URTSUnitStatusWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Set the character to display status for */
	UFUNCTION(BlueprintCallable, Category = "RTS|Status")
	void SetCharacter(ARTSCharacterBase* InCharacter);

	/** Update all status displays */
	UFUNCTION(BlueprintCallable, Category = "RTS|Status")
	void UpdateStatus();

protected:
	/** Character this widget represents */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Status")
	ARTSCharacterBase* Character;

	/** Needs component reference */
	UPROPERTY(BlueprintReadOnly, Category = "RTS|Status")
	URTSNeedsComponent* NeedsComponent;

	// ============================================
	// HUNGER
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UProgressBar* HungerBar;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* HungerIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UTextBlock* HungerText;

	// ============================================
	// FATIGUE
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UProgressBar* FatigueBar;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* FatigueIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UTextBlock* FatigueText;

	// ============================================
	// MORALE
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UProgressBar* MoraleBar;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* MoraleIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UTextBlock* MoraleText;

	// ============================================
	// BLOOD
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UProgressBar* BloodBar;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* BloodIcon;

	// ============================================
	// STATUS ICONS
	// ============================================

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* BleedingIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* KOIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* StarvingIcon;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "RTS|Status")
	UImage* ExhaustedIcon;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Update interval in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Status", meta = (ClampMin = "0.1"))
	float UpdateInterval = 0.5f;

	/** Show hunger bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Status")
	bool bShowHunger = true;

	/** Show fatigue bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Status")
	bool bShowFatigue = true;

	/** Show morale bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Status")
	bool bShowMorale = true;

	/** Show blood bar? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Status")
	bool bShowBlood = true;

private:
	float TimeSinceUpdate = 0.0f;

	void UpdateHunger();
	void UpdateFatigue();
	void UpdateMorale();
	void UpdateBlood();
	void UpdateStatusIcons();
};

