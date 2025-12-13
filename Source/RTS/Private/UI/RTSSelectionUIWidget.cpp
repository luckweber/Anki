// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSSelectionUIWidget.h"
#include "Player/RTSPlayerController.h"
#include "Characters/RTSCharacterBase.h"
#include "UI/RTSUnitStatusWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/UniformGridPanel.h"

URTSSelectionUIWidget::URTSSelectionUIWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PlayerController = nullptr;
	TimeSinceUpdate = 0.0f;
}

void URTSSelectionUIWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PlayerController = Cast<ARTSPlayerController>(GetOwningPlayer());

	// Bind button handlers
	if (MoveButton)
	{
		MoveButton->OnClicked.AddDynamic(this, &URTSSelectionUIWidget::OnMoveButtonClicked);
	}

	if (AttackButton)
	{
		AttackButton->OnClicked.AddDynamic(this, &URTSSelectionUIWidget::OnAttackButtonClicked);
	}

	if (StopButton)
	{
		StopButton->OnClicked.AddDynamic(this, &URTSSelectionUIWidget::OnStopButtonClicked);
	}

	if (HoldPositionButton)
	{
		HoldPositionButton->OnClicked.AddDynamic(this, &URTSSelectionUIWidget::OnHoldPositionButtonClicked);
	}

	if (PatrolButton)
	{
		PatrolButton->OnClicked.AddDynamic(this, &URTSSelectionUIWidget::OnPatrolButtonClicked);
	}
}

void URTSSelectionUIWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceUpdate += InDeltaTime;
	if (TimeSinceUpdate >= UpdateInterval)
	{
		TimeSinceUpdate = 0.0f;
		UpdateCommandButtons();
	}
}

void URTSSelectionUIWidget::UpdateSelection(const TArray<ARTSCharacterBase*>& SelectedUnitsIn)
{
	SelectedUnits = SelectedUnitsIn;

	if (SelectedUnits.Num() == 0)
	{
		ClearSelection();
		return;
	}

	// Update unit count
	if (UnitCountText)
	{
		FString CountText = FString::Printf(TEXT("%d Unit(s) Selected"), SelectedUnits.Num());
		UnitCountText->SetText(FText::FromString(CountText));
	}

	// Single vs multiple selection
	if (SelectedUnits.Num() == 1)
	{
		UpdateSingleSelection(SelectedUnits[0]);
	}
	else
	{
		UpdateMultipleSelection(SelectedUnits);
	}

	UpdateCommandButtons();
}

void URTSSelectionUIWidget::ClearSelection()
{
	SelectedUnits.Empty();

	if (UnitCountText)
	{
		UnitCountText->SetText(FText::GetEmpty());
	}

	if (UnitNameText)
	{
		UnitNameText->SetText(FText::GetEmpty());
	}

	if (UnitStatusWidget)
	{
		UnitStatusWidget->SetCharacter(nullptr);
	}

	SetSelectionVisible(false);
}

void URTSSelectionUIWidget::SetSelectionVisible(bool bVisible)
{
	SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void URTSSelectionUIWidget::OnMoveButtonClicked()
{
	if (!PlayerController || SelectedUnits.Num() == 0)
	{
		return;
	}

	// Enter move command mode
	// PlayerController->SetCommandMode(ERTSCommandMode::Move);
	UE_LOG(LogTemp, Log, TEXT("Move command clicked"));
}

void URTSSelectionUIWidget::OnAttackButtonClicked()
{
	if (!PlayerController || SelectedUnits.Num() == 0)
	{
		return;
	}

	// Enter attack command mode
	// PlayerController->SetCommandMode(ERTSCommandMode::Attack);
	UE_LOG(LogTemp, Log, TEXT("Attack command clicked"));
}

void URTSSelectionUIWidget::OnStopButtonClicked()
{
	if (!PlayerController || SelectedUnits.Num() == 0)
	{
		return;
	}

	// Stop all selected units
	for (ARTSCharacterBase* Unit : SelectedUnits)
	{
		if (Unit)
		{
			// Unit->CommandStop();
		}
	}
}

void URTSSelectionUIWidget::OnHoldPositionButtonClicked()
{
	if (!PlayerController || SelectedUnits.Num() == 0)
	{
		return;
	}

	// Hold position for all selected units
	for (ARTSCharacterBase* Unit : SelectedUnits)
	{
		if (Unit)
		{
			// Unit->CommandHoldPosition();
		}
	}
}

void URTSSelectionUIWidget::OnPatrolButtonClicked()
{
	if (!PlayerController || SelectedUnits.Num() == 0)
	{
		return;
	}

	// Enter patrol command mode
	// PlayerController->SetCommandMode(ERTSCommandMode::Patrol);
	UE_LOG(LogTemp, Log, TEXT("Patrol command clicked"));
}

void URTSSelectionUIWidget::UpdateSingleSelection(ARTSCharacterBase* Unit)
{
	if (!Unit)
	{
		return;
	}

	// Update name
	if (UnitNameText)
	{
		UnitNameText->SetText(FText::FromString(Unit->GetName()));
	}

	// Update portrait (would load from character data)
	if (UnitPortrait)
	{
		// UnitPortrait->SetBrushFromTexture(Unit->GetPortraitTexture());
	}

	// Update status widget
	if (UnitStatusWidget)
	{
		UnitStatusWidget->SetCharacter(Unit);
	}

	// Hide grid for single selection
	if (UnitGrid)
	{
		UnitGrid->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void URTSSelectionUIWidget::UpdateMultipleSelection(const TArray<ARTSCharacterBase*>& Units)
{
	// Hide single selection elements
	if (UnitNameText)
	{
		UnitNameText->SetText(FText::GetEmpty());
	}

	if (UnitStatusWidget)
	{
		UnitStatusWidget->SetCharacter(nullptr);
	}

	// Show grid
	if (UnitGrid)
	{
		UnitGrid->SetVisibility(ESlateVisibility::Visible);
		UnitGrid->ClearChildren();

		// Add unit icons to grid (limited)
		int32 UnitsToShow = FMath::Min(Units.Num(), MaxGridUnits);
		for (int32 i = 0; i < UnitsToShow; i++)
		{
			if (Units[i])
			{
				// Create unit icon widget
				// Would create UImage or custom widget for each unit
			}
		}
	}
}

void URTSSelectionUIWidget::UpdateCommandButtons()
{
	// Enable/disable buttons based on selection
	bool bHasSelection = SelectedUnits.Num() > 0;

	if (MoveButton)
	{
		MoveButton->SetIsEnabled(bHasSelection);
	}

	if (AttackButton)
	{
		AttackButton->SetIsEnabled(bHasSelection);
	}

	if (StopButton)
	{
		StopButton->SetIsEnabled(bHasSelection);
	}

	if (HoldPositionButton)
	{
		HoldPositionButton->SetIsEnabled(bHasSelection);
	}

	if (PatrolButton)
	{
		PatrolButton->SetIsEnabled(bHasSelection);
	}
}

