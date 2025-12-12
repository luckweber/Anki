// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSSelectionComponent.h"
#include "Components/DecalComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Actor.h"

URTSSelectionComponent::URTSSelectionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);
}

void URTSSelectionComponent::BeginPlay()
{
	Super::BeginPlay();
	
	CreateSelectionDecal();
	UpdateSelectionVisuals();
}

void URTSSelectionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void URTSSelectionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(URTSSelectionComponent, OwningPlayerID);
}

// ============================================
// SELECTION STATE
// ============================================

void URTSSelectionComponent::Select()
{
	if (!bIsSelectable || bIsSelected)
	{
		return;
	}

	bIsSelected = true;
	UpdateSelectionVisuals();
	OnSelectionChanged.Broadcast(true);
}

void URTSSelectionComponent::Deselect()
{
	if (!bIsSelected)
	{
		return;
	}

	bIsSelected = false;
	UpdateSelectionVisuals();
	OnSelectionChanged.Broadcast(false);
}

void URTSSelectionComponent::ToggleSelection()
{
	if (bIsSelected)
	{
		Deselect();
	}
	else
	{
		Select();
	}
}

void URTSSelectionComponent::SetSelectable(bool bNewSelectable)
{
	bIsSelectable = bNewSelectable;
	
	if (!bIsSelectable && bIsSelected)
	{
		Deselect();
	}
}

// ============================================
// OWNERSHIP
// ============================================

void URTSSelectionComponent::SetOwningPlayer(int32 PlayerID)
{
	OwningPlayerID = PlayerID;
}

// ============================================
// HOVER
// ============================================

void URTSSelectionComponent::SetHovered(bool bNewHovered)
{
	if (bIsHovered == bNewHovered)
	{
		return;
	}

	bIsHovered = bNewHovered;
	UpdateSelectionVisuals();
}

// ============================================
// VISUALS
// ============================================

void URTSSelectionComponent::CreateSelectionDecal()
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	// Create decal component
	SelectionDecal = NewObject<UDecalComponent>(Owner, TEXT("SelectionDecal"));
	if (SelectionDecal)
	{
		SelectionDecal->SetupAttachment(Owner->GetRootComponent());
		SelectionDecal->RegisterComponent();
		
		// Configure decal
		SelectionDecal->SetRelativeRotation(FRotator(-90.0f, 0.0f, 0.0f));
		SelectionDecal->DecalSize = FVector(SelectionDecalSize, SelectionDecalSize, SelectionDecalSize);
		
		if (SelectionDecalMaterial)
		{
			SelectionDecal->SetDecalMaterial(SelectionDecalMaterial);
		}
		
		SelectionDecal->SetVisibility(false);
	}
}

void URTSSelectionComponent::UpdateSelectionVisuals()
{
	if (!SelectionDecal)
	{
		return;
	}

	// Show/hide decal based on state
	bool bShowDecal = bIsSelected || bIsHovered;
	SelectionDecal->SetVisibility(bShowDecal);

	// Set color based on state
	if (bIsSelected)
	{
		// Could set material parameter for color here
		// SelectionDecal->SetVectorParameterValueOnMaterials("Color", FVector(SelectedColor));
	}
	else if (bIsHovered)
	{
		// SelectionDecal->SetVectorParameterValueOnMaterials("Color", FVector(HoveredColor));
	}
}

