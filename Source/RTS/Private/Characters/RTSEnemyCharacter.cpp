// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/RTSEnemyCharacter.h"
#include "AI/RTSAIController.h"
#include "Components/RTSSelectionComponent.h"

ARTSEnemyCharacter::ARTSEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bIsHostile = true;
	bAutoAggro = true;
	RTSAIControllerClass = ARTSAIController::StaticClass();
}

void ARTSEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Enemy characters are typically not selectable by default
	// But can be made selectable for debugging or special cases
	if (SelectionComponent)
	{
		SelectionComponent->SetSelectable(false);
	}
}

void ARTSEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// Ensure we have an AI Controller
	if (HasAuthority())
	{
		if (!GetController() || !Cast<ARTSAIController>(GetController()))
		{
			if (RTSAIControllerClass)
			{
				// Spawn and possess with AI Controller
				FActorSpawnParameters SpawnParams;
				SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				
				ARTSAIController* AIController = GetWorld()->SpawnActor<ARTSAIController>(
					RTSAIControllerClass,
					GetActorLocation(),
					GetActorRotation(),
					SpawnParams
				);

				if (AIController)
				{
					AIController->Possess(this);
				}
			}
		}
	}
}

void ARTSEnemyCharacter::SetHostile(bool bHostile)
{
	bIsHostile = bHostile;
}

ARTSAIController* ARTSEnemyCharacter::GetRTSAIController() const
{
	return Cast<ARTSAIController>(GetController());
}

