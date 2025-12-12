// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSGameState.h"
#include "Net/UnrealNetwork.h"

ARTSGameState::ARTSGameState()
{
	PrimaryActorTick.bCanEverTick = true;
	
	MatchTime = 0.0f;
	bIsGamePaused = false;
}

void ARTSGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARTSGameState, MatchTime);
	DOREPLIFETIME(ARTSGameState, bIsGamePaused);
}

void ARTSGameState::BeginPlay()
{
	Super::BeginPlay();

	MatchTime = 0.0f;
}

void ARTSGameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Only server updates match time
	if (HasAuthority() && !bIsGamePaused)
	{
		MatchTime += DeltaSeconds;
	}
}

void ARTSGameState::SetGamePaused(bool bPaused)
{
	if (HasAuthority())
	{
		bIsGamePaused = bPaused;
	}
}


