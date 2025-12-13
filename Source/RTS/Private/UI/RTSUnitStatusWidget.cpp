// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSUnitStatusWidget.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSNeedsComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"

URTSUnitStatusWidget::URTSUnitStatusWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Character = nullptr;
	NeedsComponent = nullptr;
	TimeSinceUpdate = 0.0f;
}

void URTSUnitStatusWidget::NativeConstruct()
{
	Super::NativeConstruct();
	UpdateStatus();
}

void URTSUnitStatusWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceUpdate += InDeltaTime;
	if (TimeSinceUpdate >= UpdateInterval)
	{
		TimeSinceUpdate = 0.0f;
		UpdateStatus();
	}
}

void URTSUnitStatusWidget::SetCharacter(ARTSCharacterBase* InCharacter)
{
	Character = InCharacter;
	NeedsComponent = InCharacter ? InCharacter->FindComponentByClass<URTSNeedsComponent>() : nullptr;
	UpdateStatus();
}

void URTSUnitStatusWidget::UpdateStatus()
{
	if (!NeedsComponent)
	{
		return;
	}

	UpdateHunger();
	UpdateFatigue();
	UpdateMorale();
	UpdateBlood();
	UpdateStatusIcons();
}

void URTSUnitStatusWidget::UpdateHunger()
{
	if (!bShowHunger || !NeedsComponent)
	{
		if (HungerBar) HungerBar->SetVisibility(ESlateVisibility::Collapsed);
		if (HungerIcon) HungerIcon->SetVisibility(ESlateVisibility::Collapsed);
		if (HungerText) HungerText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	float HungerPercent = NeedsComponent->GetHungerPercent() / 100.0f;
	
	if (HungerBar)
	{
		HungerBar->SetPercent(HungerPercent);
		HungerBar->SetVisibility(ESlateVisibility::Visible);
	}

	if (HungerText)
	{
		FString Text = FString::Printf(TEXT("%.0f%%"), NeedsComponent->GetHungerPercent());
		HungerText->SetText(FText::FromString(Text));
		HungerText->SetVisibility(ESlateVisibility::Visible);
	}

	if (HungerIcon)
	{
		HungerIcon->SetVisibility(ESlateVisibility::Visible);
	}
}

void URTSUnitStatusWidget::UpdateFatigue()
{
	if (!bShowFatigue || !NeedsComponent)
	{
		if (FatigueBar) FatigueBar->SetVisibility(ESlateVisibility::Collapsed);
		if (FatigueIcon) FatigueIcon->SetVisibility(ESlateVisibility::Collapsed);
		if (FatigueText) FatigueText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	float FatiguePercent = NeedsComponent->GetFatiguePercent() / 100.0f;
	
	if (FatigueBar)
	{
		FatigueBar->SetPercent(FatiguePercent);
		FatigueBar->SetVisibility(ESlateVisibility::Visible);
	}

	if (FatigueText)
	{
		FString Text = FString::Printf(TEXT("%.0f%%"), NeedsComponent->GetFatiguePercent());
		FatigueText->SetText(FText::FromString(Text));
		FatigueText->SetVisibility(ESlateVisibility::Visible);
	}

	if (FatigueIcon)
	{
		FatigueIcon->SetVisibility(ESlateVisibility::Visible);
	}
}

void URTSUnitStatusWidget::UpdateMorale()
{
	if (!bShowMorale || !NeedsComponent)
	{
		if (MoraleBar) MoraleBar->SetVisibility(ESlateVisibility::Collapsed);
		if (MoraleIcon) MoraleIcon->SetVisibility(ESlateVisibility::Collapsed);
		if (MoraleText) MoraleText->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	float MoralePercent = NeedsComponent->GetMoralePercent() / 100.0f;
	ERTSMoodState Mood = NeedsComponent->GetMoodState();
	
	if (MoraleBar)
	{
		MoraleBar->SetPercent(MoralePercent);
		
		// Color based on mood
		FLinearColor Color;
		switch (Mood)
		{
			case ERTSMoodState::Ecstatic:
			case ERTSMoodState::Happy:
				Color = FLinearColor::Green;
				break;
			case ERTSMoodState::Content:
			case ERTSMoodState::Neutral:
				Color = FLinearColor::Yellow;
				break;
			case ERTSMoodState::Unhappy:
			case ERTSMoodState::Miserable:
			case ERTSMoodState::BrokenSpirit:
				Color = FLinearColor::Red;
				break;
			default:
				Color = FLinearColor::White;
		}
		MoraleBar->SetFillColorAndOpacity(Color);
		MoraleBar->SetVisibility(ESlateVisibility::Visible);
	}

	if (MoraleText)
	{
		FString MoodName = UEnum::GetValueAsString(Mood);
		MoodName.RemoveFromStart(TEXT("ERTSMoodState::"));
		MoraleText->SetText(FText::FromString(MoodName));
		MoraleText->SetVisibility(ESlateVisibility::Visible);
	}

	if (MoraleIcon)
	{
		MoraleIcon->SetVisibility(ESlateVisibility::Visible);
	}
}

void URTSUnitStatusWidget::UpdateBlood()
{
	if (!bShowBlood || !NeedsComponent)
	{
		if (BloodBar) BloodBar->SetVisibility(ESlateVisibility::Collapsed);
		if (BloodIcon) BloodIcon->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	float BloodPercent = NeedsComponent->GetBloodPercent() / 100.0f;
	
	if (BloodBar)
	{
		BloodBar->SetPercent(BloodPercent);
		
		// Red color for blood
		FLinearColor Color = FLinearColor::Red;
		Color.A = 0.8f;
		BloodBar->SetFillColorAndOpacity(Color);
		BloodBar->SetVisibility(ESlateVisibility::Visible);
	}

	if (BloodIcon)
	{
		BloodIcon->SetVisibility(ESlateVisibility::Visible);
	}
}

void URTSUnitStatusWidget::UpdateStatusIcons()
{
	if (!Character)
	{
		return;
	}

	// Bleeding icon
	if (BleedingIcon)
	{
		// Check if character is bleeding (would check body part component)
		bool bIsBleeding = false; // TODO: Check RTSBodyPartComponent
		BleedingIcon->SetVisibility(bIsBleeding ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	// KO icon
	if (KOIcon)
	{
		bool bIsKO = !Character->IsAlive() || Character->GetHealth() <= 0.0f;
		KOIcon->SetVisibility(bIsKO ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	// Starving icon
	if (StarvingIcon && NeedsComponent)
	{
		bool bIsStarving = NeedsComponent->IsStarving();
		StarvingIcon->SetVisibility(bIsStarving ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	// Exhausted icon
	if (ExhaustedIcon && NeedsComponent)
	{
		bool bIsExhausted = NeedsComponent->IsExhausted();
		ExhaustedIcon->SetVisibility(bIsExhausted ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

