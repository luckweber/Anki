// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSWidgetComponent.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSSelectionComponent.h"
#include "UI/RTSHealthBarWidget.h"

URTSWidgetComponent::URTSWidgetComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetWidgetSpace(EWidgetSpace::Screen);
	SetDrawSize(WidgetSize);
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CurrentOpacity = 1.0f;
}

void URTSWidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	UpdateVisibility();
}

void URTSWidgetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	UpdateWidgetPosition();
	UpdateVisibility();
}

void URTSWidgetComponent::SetWidgetClass(TSubclassOf<UUserWidget> InWidgetClass)
{
	Super::SetWidgetClass(InWidgetClass);
	UpdateVisibility();
}

void URTSWidgetComponent::UpdateVisibility()
{
	ARTSCharacterBase* Character = Cast<ARTSCharacterBase>(GetOwner());
	if (!Character)
	{
		HideWidget();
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
		ShowWidget();
	}
	else
	{
		CurrentOpacity = FMath::Max(0.0f, CurrentOpacity - (1.0f / FadeOutTime) * 0.016f);
		if (CurrentOpacity <= 0.0f)
		{
			HideWidget();
		}
	}

	// Set opacity on the widget
	if (UUserWidget* UserWidget = GetWidget())
	{
		UserWidget->SetRenderOpacity(CurrentOpacity);
	}
}

void URTSWidgetComponent::ShowWidget()
{
	SetVisibility(true);
}

void URTSWidgetComponent::HideWidget()
{
	SetVisibility(false);
}

void URTSWidgetComponent::UpdateWidgetPosition()
{
	// Position widget above actor
	FVector WorldLocation = GetOwner()->GetActorLocation() + WidgetOffset;
	SetWorldLocation(WorldLocation);
}

