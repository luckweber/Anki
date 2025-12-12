// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSPlayerState.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "GAS/RTSAttributeSet.h"
#include "Net/UnrealNetwork.h"

ARTSPlayerState::ARTSPlayerState()
{
	// Create Ability System Component
	AbilitySystemComponent = CreateDefaultSubobject<URTSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	
	// Use Mixed replication mode for player-controlled characters
	// This provides a balance between network efficiency and responsiveness
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// Create Attribute Set
	AttributeSet = CreateDefaultSubobject<URTSAttributeSet>(TEXT("AttributeSet"));

	// Default values
	FactionID = 0;
	DisplayName = TEXT("Player");
	PlayerColor = FLinearColor::Blue;
	UnitCount = 0;

	// Net update frequency for smooth replication
	NetUpdateFrequency = 100.0f;
}

void ARTSPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARTSPlayerState, FactionID);
	DOREPLIFETIME(ARTSPlayerState, DisplayName);
	DOREPLIFETIME(ARTSPlayerState, PlayerColor);
	DOREPLIFETIME(ARTSPlayerState, UnitCount);
}

void ARTSPlayerState::BeginPlay()
{
	Super::BeginPlay();

	// Initialize ASC with PlayerState as owner
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, GetPawn());
	}
}

UAbilitySystemComponent* ARTSPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ARTSPlayerState::SetFactionID(int32 NewFactionID)
{
	if (HasAuthority())
	{
		FactionID = NewFactionID;
	}
}

void ARTSPlayerState::SetPlayerColor(FLinearColor NewColor)
{
	if (HasAuthority())
	{
		PlayerColor = NewColor;
	}
}

