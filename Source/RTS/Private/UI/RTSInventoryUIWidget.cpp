// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSInventoryUIWidget.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSInventoryComponent.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Data/RTSItemDataAsset.h"

// ============================================
// URTSInventorySlotWidget
// ============================================

URTSInventorySlotWidget::URTSInventorySlotWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SlotIndex = -1;
}

void URTSInventorySlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SlotButton)
	{
		SlotButton->OnClicked.AddDynamic(this, &URTSInventorySlotWidget::OnSlotButtonClicked);
		// Right click would need custom button or mouse event
	}
}

void URTSInventorySlotWidget::SetSlotData(int32 InSlotIndex, const FRTSItemInstance& InItem)
{
	SlotIndex = InSlotIndex;
	Item = InItem;

	if (Item.IsValid() && Item.ItemData)
	{
		// Set icon
		if (ItemIcon)
		{
			// ItemIcon->SetBrushFromTexture(Item.ItemData->Icon.LoadSynchronous());
			ItemIcon->SetVisibility(ESlateVisibility::Visible);
		}

		// Set stack count
		if (StackCountText)
		{
			if (Item.StackCount > 1)
			{
				StackCountText->SetText(FText::AsNumber(Item.StackCount));
				StackCountText->SetVisibility(ESlateVisibility::Visible);
			}
			else
			{
				StackCountText->SetVisibility(ESlateVisibility::Collapsed);
			}
		}
	}
	else
	{
		ClearSlot();
	}
}

void URTSInventorySlotWidget::ClearSlot()
{
	SlotIndex = -1;
	Item = FRTSItemInstance();

	if (ItemIcon)
	{
		ItemIcon->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (StackCountText)
	{
		StackCountText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void URTSInventorySlotWidget::OnSlotButtonClicked()
{
	OnSlotClicked.Broadcast(SlotIndex);
}

void URTSInventorySlotWidget::OnSlotButtonRightClicked()
{
	OnSlotRightClicked.Broadcast(SlotIndex);
}

// ============================================
// URTSInventoryUIWidget
// ============================================

URTSInventoryUIWidget::URTSInventoryUIWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Character = nullptr;
	InventoryComponent = nullptr;
	SelectedSlotIndex = -1;
	TimeSinceUpdate = 0.0f;
}

void URTSInventoryUIWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(this, &URTSInventoryUIWidget::OnCloseButtonClicked);
	}

	CreateSlotWidgets();
}

void URTSInventoryUIWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceUpdate += InDeltaTime;
	if (TimeSinceUpdate >= UpdateInterval)
	{
		TimeSinceUpdate = 0.0f;
		UpdateInventory();
	}
}

void URTSInventoryUIWidget::SetCharacter(ARTSCharacterBase* InCharacter)
{
	Character = InCharacter;
	InventoryComponent = InCharacter ? InCharacter->FindComponentByClass<URTSInventoryComponent>() : nullptr;
	UpdateInventory();
}

void URTSInventoryUIWidget::UpdateInventory()
{
	if (!InventoryComponent || !InventoryGrid)
	{
		return;
	}

	// Update all slots
	TArray<FRTSInventorySlot> Slots = InventoryComponent->GetAllSlots();
	int32 SlotCount = Slots.Num();

	for (int32 i = 0; i < SlotWidgets.Num() && i < SlotCount; i++)
	{
		UpdateSlotWidget(i);
	}

	// Update weight and value
	if (WeightText)
	{
		float Weight = InventoryComponent->GetTotalWeight();
		FString WeightString = FString::Printf(TEXT("Weight: %.1f"), Weight);
		WeightText->SetText(FText::FromString(WeightString));
	}

	if (ValueText)
	{
		int32 Value = InventoryComponent->GetTotalValue();
		FString ValueString = FString::Printf(TEXT("Value: %d Cats"), Value);
		ValueText->SetText(FText::FromString(ValueString));
	}
}

void URTSInventoryUIWidget::SetInventoryVisible(bool bVisible)
{
	SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void URTSInventoryUIWidget::OnSlotClicked(int32 SlotIndex)
{
	SelectedSlotIndex = SlotIndex;
	
	// Handle slot selection (could equip item, show tooltip, etc.)
	UE_LOG(LogTemp, Log, TEXT("Inventory slot %d clicked"), SlotIndex);
}

void URTSInventoryUIWidget::OnSlotRightClicked(int32 SlotIndex)
{
	// Handle right click (could use item, drop item, etc.)
	UE_LOG(LogTemp, Log, TEXT("Inventory slot %d right clicked"), SlotIndex);
}

void URTSInventoryUIWidget::OnCloseButtonClicked()
{
	SetInventoryVisible(false);
}

void URTSInventoryUIWidget::CreateSlotWidgets()
{
	if (!InventoryGrid || !SlotWidgetClass)
	{
		return;
	}

	// Clear existing
	InventoryGrid->ClearChildren();
	SlotWidgets.Empty();

	// Create slots (assuming max 20 slots, 5 per row = 4 rows)
	int32 MaxSlots = 20;
	for (int32 i = 0; i < MaxSlots; i++)
	{
		URTSInventorySlotWidget* SlotWidget = CreateWidget<URTSInventorySlotWidget>(this, SlotWidgetClass);
		if (SlotWidget)
		{
			SlotWidget->OnSlotClicked.AddDynamic(this, &URTSInventoryUIWidget::OnSlotClicked);
			SlotWidget->OnSlotRightClicked.AddDynamic(this, &URTSInventoryUIWidget::OnSlotRightClicked);
			
			int32 Row = i / SlotsPerRow;
			int32 Column = i % SlotsPerRow;
			InventoryGrid->AddChildToUniformGrid(SlotWidget, Row, Column);
			
			SlotWidgets.Add(SlotWidget);
		}
	}
}

void URTSInventoryUIWidget::UpdateSlotWidget(int32 SlotIndex)
{
	if (!InventoryComponent || !SlotWidgets.IsValidIndex(SlotIndex))
	{
		return;
	}

	FRTSItemInstance Item = InventoryComponent->GetItemAtSlot(SlotIndex);
	SlotWidgets[SlotIndex]->SetSlotData(SlotIndex, Item);
}

