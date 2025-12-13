// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSHealthBarWidget.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSSelectionComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Blueprint/WidgetTree.h"

URTSHealthBarWidget::URTSHealthBarWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Character = nullptr;
	CurrentOpacity = 1.0f;
	TimeSinceUpdate = 0.0f;
}

void URTSHealthBarWidget::NativeConstruct()
{
	Super::NativeConstruct();
	UpdateVisibility();
}

void URTSHealthBarWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!Character)
	{
		return;
	}

	TimeSinceUpdate += InDeltaTime;

	// Update health/stamina from character
	if (TimeSinceUpdate >= 0.1f) // Update every 0.1 seconds
	{
		TimeSinceUpdate = 0.0f;
		
		float Health = Character->GetHealth();
		float MaxHealth = Character->GetMaxHealth();
		UpdateHealth(Health, MaxHealth);

		if (bShowStamina && StaminaBar)
		{
			float Stamina = Character->GetStamina();
			float MaxStamina = Character->GetMaxStamina();
			UpdateStamina(Stamina, MaxStamina);
		}
	}

	UpdateVisibility();
}

void URTSHealthBarWidget::SetCharacter(ARTSCharacterBase* InCharacter)
{
	Character = InCharacter;
	
	if (Character && NameText)
	{
		NameText->SetText(FText::FromString(Character->GetName()));
	}
}

void URTSHealthBarWidget::UpdateHealth(float CurrentHealth, float MaxHealth)
{
	if (!HealthBar || MaxHealth <= 0.0f)
	{
		return;
	}

	float HealthPercent = CurrentHealth / MaxHealth;
	HealthBar->SetPercent(HealthPercent);
	SetHealthColor(HealthPercent);

	if (HealthText)
	{
		FString HealthString = FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth);
		HealthText->SetText(FText::FromString(HealthString));
	}
}

void URTSHealthBarWidget::UpdateStamina(float CurrentStamina, float MaxStamina)
{
	if (!StaminaBar || MaxStamina <= 0.0f)
	{
		return;
	}

	float StaminaPercent = CurrentStamina / MaxStamina;
	StaminaBar->SetPercent(StaminaPercent);
}

void URTSHealthBarWidget::SetHealthBarVisibility(bool bVisible)
{
	if (bVisible)
	{
		CurrentOpacity = 1.0f;
		SetRenderOpacity(1.0f);
	}
	else
	{
		CurrentOpacity = 0.0f;
		SetRenderOpacity(0.0f);
	}
}

void URTSHealthBarWidget::SetHealthColor(float HealthPercent)
{
	if (!HealthBar)
	{
		return;
	}

	FLinearColor Color;
	if (HealthPercent >= 0.6f)
	{
		Color = HealthyColor;
	}
	else if (HealthPercent >= 0.3f)
	{
		Color = DamagedColor;
	}
	else
	{
		Color = CriticalColor;
	}

	HealthBar->SetFillColorAndOpacity(Color);
}

void URTSHealthBarWidget::ShowDamageNumber(float Damage, bool bIsCritical)
{
	// This would spawn a floating damage number widget
	// Implementation depends on your damage number system
	UE_LOG(LogTemp, Log, TEXT("Damage: %.0f (Critical: %d)"), Damage, bIsCritical);
}

void URTSHealthBarWidget::UpdateVisibility()
{
	if (!Character)
	{
		SetHealthBarVisibility(false);
		return;
	}

	bool bShouldShow = false;

	if (bAlwaysShow)
	{
		bShouldShow = true;
	}
	else if (bShowWhenSelected)
	{
		URTSSelectionComponent* SelectionComp = Character->FindComponentByClass<URTSSelectionComponent>();
		if (SelectionComp && SelectionComp->IsSelected())
		{
			bShouldShow = true;
		}
	}

	if (!bShouldShow && bShowWhenDamaged)
	{
		float HealthPercent = Character->GetHealthPercent();
		if (HealthPercent < ShowHealthThreshold)
		{
			bShouldShow = true;
		}
	}

	// Fade in/out
	if (bShouldShow)
	{
		CurrentOpacity = FMath::Min(1.0f, CurrentOpacity + 0.1f);
	}
	else
	{
		CurrentOpacity = FMath::Max(0.0f, CurrentOpacity - (1.0f / FadeOutTime) * 0.016f);
	}

	SetRenderOpacity(CurrentOpacity);
}

