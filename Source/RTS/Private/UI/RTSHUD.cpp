// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSHUD.h"
#include "UI/RTSSelectionUIWidget.h"
#include "UI/RTSMinimapWidget.h"
#include "UI/RTSInventoryUIWidget.h"
#include "UI/RTSHealthBarWidget.h"
#include "Player/RTSPlayerController.h"
#include "Characters/RTSCharacterBase.h"
#include "Kismet/GameplayStatics.h"

ARTSHUD::ARTSHUD()
{
	PrimaryActorTick.bCanEverTick = true;
	SelectionUIWidget = nullptr;
	MinimapWidget = nullptr;
	InventoryUIWidget = nullptr;
	TimeSinceHealthBarUpdate = 0.0f;
}

void ARTSHUD::BeginPlay()
{
	Super::BeginPlay();
	InitializeWidgets();
}

void ARTSHUD::DrawHUD()
{
	Super::DrawHUD();

	// Draw selection box if dragging
	// This would be handled by RTSSelectionBox widget
}

void ARTSHUD::InitializeWidgets()
{
	if (!GetOwningPlayerController())
	{
		return;
	}

	// Create Selection UI
	if (SelectionUIClass)
	{
		SelectionUIWidget = CreateWidget<URTSSelectionUIWidget>(GetOwningPlayerController(), SelectionUIClass);
		if (SelectionUIWidget)
		{
			SelectionUIWidget->AddToViewport();
			SelectionUIWidget->SetSelectionVisible(false);
		}
	}

	// Create Minimap
	if (MinimapWidgetClass)
	{
		MinimapWidget = CreateWidget<URTSMinimapWidget>(GetOwningPlayerController(), MinimapWidgetClass);
		if (MinimapWidget)
		{
			MinimapWidget->AddToViewport();
		}
	}

	// Create Inventory UI
	if (InventoryUIClass)
	{
		InventoryUIWidget = CreateWidget<URTSInventoryUIWidget>(GetOwningPlayerController(), InventoryUIClass);
		if (InventoryUIWidget)
		{
			InventoryUIWidget->AddToViewport();
			InventoryUIWidget->SetInventoryVisible(false);
		}
	}
}

void ARTSHUD::SetSelectionUIVisible(bool bVisible)
{
	if (SelectionUIWidget)
	{
		SelectionUIWidget->SetSelectionVisible(bVisible);
	}
}

void ARTSHUD::SetMinimapVisible(bool bVisible)
{
	if (MinimapWidget)
	{
		MinimapWidget->SetMinimapVisible(bVisible);
	}
}

void ARTSHUD::ToggleInventoryUI(ARTSCharacterBase* Character)
{
	if (!InventoryUIWidget)
	{
		return;
	}

	bool bCurrentlyVisible = InventoryUIWidget->GetVisibility() == ESlateVisibility::Visible;
	
	if (bCurrentlyVisible)
	{
		InventoryUIWidget->SetInventoryVisible(false);
	}
	else
	{
		InventoryUIWidget->SetCharacter(Character);
		InventoryUIWidget->SetInventoryVisible(true);
	}
}

void ARTSHUD::UpdateSelection(const TArray<ARTSCharacterBase*>& SelectedUnits)
{
	if (SelectionUIWidget)
	{
		SelectionUIWidget->UpdateSelection(SelectedUnits);
		SetSelectionUIVisible(SelectedUnits.Num() > 0);
	}
}

URTSHealthBarWidget* ARTSHUD::CreateHealthBar(ARTSCharacterBase* Unit)
{
	if (!Unit || !HealthBarWidgetClass)
	{
		return nullptr;
	}

	// Check if health bar already exists
	if (URTSHealthBarWidget** ExistingBar = HealthBars.Find(Unit))
	{
		return *ExistingBar;
	}

	// Create new health bar
	URTSHealthBarWidget* HealthBar = CreateWidget<URTSHealthBarWidget>(GetOwningPlayerController(), HealthBarWidgetClass);
	if (HealthBar)
	{
		HealthBar->SetCharacter(Unit);
		HealthBar->AddToViewport();
		HealthBars.Add(Unit, HealthBar);
	}

	return HealthBar;
}

void ARTSHUD::RemoveHealthBar(ARTSCharacterBase* Unit)
{
	if (URTSHealthBarWidget** HealthBar = HealthBars.Find(Unit))
	{
		if (*HealthBar)
		{
			(*HealthBar)->RemoveFromParent();
		}
		HealthBars.Remove(Unit);
	}
}

void ARTSHUD::UpdateHealthBars()
{
	// Update existing health bars
	for (auto& Pair : HealthBars)
	{
		if (!Pair.Key || !Pair.Value)
		{
			continue;
		}

		// Health bar updates itself in tick
		// Could add manual update here if needed
	}

	// Clean up health bars for units that no longer exist
	TArray<ARTSCharacterBase*> UnitsToRemove;
	for (auto& Pair : HealthBars)
	{
		if (!Pair.Key || !IsValid(Pair.Key))
		{
			UnitsToRemove.Add(Pair.Key);
		}
	}

	for (ARTSCharacterBase* Unit : UnitsToRemove)
	{
		RemoveHealthBar(Unit);
	}
}

