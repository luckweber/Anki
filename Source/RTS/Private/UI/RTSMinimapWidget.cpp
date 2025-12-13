// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/RTSMinimapWidget.h"
#include "Player/RTSPlayerController.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSFactionComponent.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Kismet/GameplayStatics.h"

URTSMinimapWidget::URTSMinimapWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PlayerController = nullptr;
	TimeSinceUpdate = 0.0f;
}

void URTSMinimapWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PlayerController = Cast<ARTSPlayerController>(GetOwningPlayer());
}

void URTSMinimapWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceUpdate += InDeltaTime;
	if (TimeSinceUpdate >= UpdateInterval)
	{
		TimeSinceUpdate = 0.0f;
		UpdateUnitPositions();
		UpdateCameraPosition();
	}
}

void URTSMinimapWidget::SetWorldBounds(FVector2D MinBounds, FVector2D MaxBounds)
{
	WorldMinBounds = MinBounds;
	WorldMaxBounds = MaxBounds;
}

void URTSMinimapWidget::UpdateUnitPositions()
{
	if (!UnitCanvas || !PlayerController)
	{
		return;
	}

	// Get all units in world
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ARTSCharacterBase::StaticClass(), FoundActors);

	// Track which units are still alive
	TSet<ARTSCharacterBase*> CurrentUnits;

	for (AActor* Actor : FoundActors)
	{
		ARTSCharacterBase* Unit = Cast<ARTSCharacterBase>(Actor);
		if (!Unit || !Unit->IsAlive())
		{
			continue;
		}

		CurrentUnits.Add(Unit);

		// Check if should show
		URTSFactionComponent* FactionComp = Unit->FindComponentByClass<URTSFactionComponent>();
		if (!FactionComp)
		{
			continue;
		}

		bool bIsFriendly = false; // TODO: Check faction relation
		bool bShouldShow = (bIsFriendly && bShowFriendlyUnits) || (!bIsFriendly && bShowEnemyUnits);

		if (!bShouldShow)
		{
			continue;
		}

		// Get or create icon
		UImage* Icon = GetOrCreateUnitIcon(Unit);
		if (Icon)
		{
			// Update position
			FVector2D MinimapPos = WorldToMinimap(Unit->GetActorLocation());
			
			if (UCanvasPanelSlot* IconSlot = Cast<UCanvasPanelSlot>(Icon->Slot))
			{
				IconSlot->SetPosition(MinimapPos);
				
				// Set color
				FLinearColor Color = bIsFriendly ? FriendlyUnitColor : EnemyUnitColor;
				Icon->SetColorAndOpacity(Color);
			}
		}
	}

	// Remove icons for units that no longer exist
	TArray<ARTSCharacterBase*> UnitsToRemove;
	for (auto& Pair : UnitIcons)
	{
		if (!CurrentUnits.Contains(Pair.Key))
		{
			UnitsToRemove.Add(Pair.Key);
		}
	}

	for (ARTSCharacterBase* Unit : UnitsToRemove)
	{
		RemoveUnitIcon(Unit);
	}
}

void URTSMinimapWidget::UpdateCameraPosition()
{
	if (!CameraViewIndicator || !PlayerController)
	{
		return;
	}

	// Get camera location
	FVector CameraLocation = PlayerController->GetPawn() ? PlayerController->GetPawn()->GetActorLocation() : FVector::ZeroVector;
	FVector2D MinimapPos = WorldToMinimap(CameraLocation);

	if (UCanvasPanelSlot* CameraSlot = Cast<UCanvasPanelSlot>(CameraViewIndicator->Slot))
	{
		CameraSlot->SetPosition(MinimapPos);
	}
}

void URTSMinimapWidget::OnMinimapClicked(FVector2D ClickPosition)
{
	if (!PlayerController)
	{
		return;
	}

	// Convert minimap position to world position
	FVector2D NormalizedPos = ClickPosition / MinimapSize;
	FVector2D WorldPos2D = FMath::Lerp(WorldMinBounds, WorldMaxBounds, NormalizedPos);
	FVector WorldPos = FVector(WorldPos2D.X, WorldPos2D.Y, 0.0f);

	// Move camera to position
	// TODO: Implement camera movement command
	UE_LOG(LogTemp, Log, TEXT("Minimap clicked at world position: %s"), *WorldPos.ToString());
}

void URTSMinimapWidget::SetMinimapVisible(bool bVisible)
{
	SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

FVector2D URTSMinimapWidget::WorldToMinimap(FVector WorldPosition) const
{
	FVector2D WorldPos2D(WorldPosition.X, WorldPosition.Y);
	
	// Normalize to 0-1
	FVector2D Normalized = FVector2D(
		(WorldPos2D.X - WorldMinBounds.X) / (WorldMaxBounds.X - WorldMinBounds.X),
		(WorldPos2D.Y - WorldMinBounds.Y) / (WorldMaxBounds.Y - WorldMinBounds.Y)
	);

	// Clamp
	Normalized.X = FMath::Clamp(Normalized.X, 0.0f, 1.0f);
	Normalized.Y = FMath::Clamp(Normalized.Y, 0.0f, 1.0f);

	// Convert to minimap pixel position
	FVector2D MinimapPos = Normalized * MinimapSize;

	return MinimapPos;
}

UImage* URTSMinimapWidget::GetOrCreateUnitIcon(ARTSCharacterBase* Unit)
{
	if (!Unit || !UnitCanvas)
	{
		return nullptr;
	}

	// Check if icon already exists
	if (UImage** ExistingIcon = UnitIcons.Find(Unit))
	{
		return *ExistingIcon;
	}

	// Create new icon
	UImage* Icon = NewObject<UImage>(UnitCanvas);
	Icon->SetBrushFromTexture(nullptr); // Would use actual icon texture
	
	// Add to canvas
	UCanvasPanelSlot* NewSlot = UnitCanvas->AddChildToCanvas(Icon);
	NewSlot->SetSize(FVector2D(UnitIconSize, UnitIconSize));
	NewSlot->SetAlignment(FVector2D(0.5f, 0.5f));

	UnitIcons.Add(Unit, Icon);
	return Icon;
}

void URTSMinimapWidget::RemoveUnitIcon(ARTSCharacterBase* Unit)
{
	if (UImage** Icon = UnitIcons.Find(Unit))
	{
		if (*Icon && UnitCanvas)
		{
			UnitCanvas->RemoveChild(*Icon);
		}
		UnitIcons.Remove(Unit);
	}
}

