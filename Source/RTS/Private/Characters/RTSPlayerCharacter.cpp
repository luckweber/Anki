// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/RTSPlayerCharacter.h"
#include "Core/RTSPlayerState.h"
#include "Components/RTSSelectionComponent.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "Player/RTSPlayerController.h"

ARTSPlayerCharacter::ARTSPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bIsPlayerControllable = true;
	bUsePlayerStateASC = true;
}

void ARTSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Player characters should be selectable
	if (SelectionComponent)
	{
		SelectionComponent->SetSelectable(true);
	}
}

void ARTSPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// If using PlayerState ASC, initialize from PlayerState
	if (bUsePlayerStateASC && HasAuthority())
	{
		if (ARTSPlayerState* PS = GetPlayerState<ARTSPlayerState>())
		{
			// Initialize ASC from PlayerState
			if (AbilitySystemComponent && PS->GetRTSAbilitySystemComponent())
			{
				AbilitySystemComponent->InitAbilityActorInfo(PS, this);
			}
		}
	}
}

bool ARTSPlayerCharacter::IsPlayerSelected() const
{
	if (SelectionComponent)
	{
		return SelectionComponent->IsSelected();
	}
	return false;
}

void ARTSPlayerCharacter::SetPlayerControllable(bool bControllable)
{
	bIsPlayerControllable = bControllable;
	
	if (SelectionComponent)
	{
		SelectionComponent->SetSelectable(bControllable);
	}
}

ARTSPlayerState* ARTSPlayerCharacter::GetOwningPlayerState() const
{
	return GetPlayerState<ARTSPlayerState>();
}

