// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RTSPlayerController.h"
#include "Player/RTSCameraManager.h"
#include "Characters/RTSCharacterBase.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogRTSController);

ARTSPlayerController::ARTSPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	SelectPressTime = 0.0f;
	bIsSelectHeld = false;
}

void ARTSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Add input mapping context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ARTSPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Select action
		if (SelectAction)
		{
			EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Started, this, &ARTSPlayerController::OnSelectPressed);
			EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Completed, this, &ARTSPlayerController::OnSelectReleased);
		}

		// Command action (right-click)
		if (CommandAction)
		{
			EnhancedInputComponent->BindAction(CommandAction, ETriggerEvent::Started, this, &ARTSPlayerController::OnCommandPressed);
		}
	}
}

void ARTSPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	UE_LOG(LogRTSController, Log, TEXT("Possessed pawn: %s"), *GetNameSafe(InPawn));
}

// ============================================
// INPUT HANDLERS
// ============================================

void ARTSPlayerController::OnSelectPressed()
{
	SelectPressTime = GetWorld()->GetTimeSeconds();
	GetMousePosition(SelectPressLocation.X, SelectPressLocation.Y);
	bIsSelectHeld = true;

	// Get what's under cursor
	FHitResult HitResult;
	if (GetHitResultAtCursor(HitResult))
	{
		// Check if we clicked on a unit
		if (ARTSCharacterBase* ClickedUnit = Cast<ARTSCharacterBase>(HitResult.GetActor()))
		{
			// TODO: Check if unit belongs to this player
			if (IsInputKeyDown(EKeys::LeftShift))
			{
				// Add to selection
				AddUnitToSelection(ClickedUnit);
			}
			else
			{
				// Replace selection
				SelectUnit(ClickedUnit);
			}
		}
		else if (!IsInputKeyDown(EKeys::LeftShift))
		{
			// Clicked on nothing - clear selection
			ClearSelection();
		}
	}
}

void ARTSPlayerController::OnSelectReleased()
{
	bIsSelectHeld = false;
	
	// TODO: Implement box selection if dragged
	float HoldTime = GetWorld()->GetTimeSeconds() - SelectPressTime;
	if (HoldTime > 0.2f)
	{
		// Was a drag - implement box selection here
	}
}

void ARTSPlayerController::OnCommandPressed()
{
	if (SelectedUnits.Num() == 0)
	{
		return;
	}

	FHitResult HitResult;
	if (GetHitResultAtCursor(HitResult))
	{
		// Check if we clicked on an enemy
		if (ARTSCharacterBase* TargetUnit = Cast<ARTSCharacterBase>(HitResult.GetActor()))
		{
			// TODO: Check if target is enemy
			CommandAttackTarget(TargetUnit);
		}
		else
		{
			// Move to location
			CommandMoveToLocation(HitResult.Location);
			
			// Spawn click FX
			if (ClickFX)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					this, ClickFX, HitResult.Location,
					FRotator::ZeroRotator, FVector(1.0f),
					true, true, ENCPoolMethod::None, true
				);
			}
		}
	}
}

// ============================================
// SELECTION
// ============================================

void ARTSPlayerController::SelectUnit(ARTSCharacterBase* Unit)
{
	ClearSelection();
	
	if (Unit && Unit->IsAlive())
	{
		SelectedUnits.Add(Unit);
		// TODO: Notify unit it's selected (for UI highlight)
		UE_LOG(LogRTSController, Log, TEXT("Selected unit: %s"), *Unit->GetName());
	}
}

void ARTSPlayerController::AddUnitToSelection(ARTSCharacterBase* Unit)
{
	if (Unit && Unit->IsAlive() && !SelectedUnits.Contains(Unit))
	{
		SelectedUnits.Add(Unit);
		UE_LOG(LogRTSController, Log, TEXT("Added to selection: %s"), *Unit->GetName());
	}
}

void ARTSPlayerController::ClearSelection()
{
	// TODO: Notify units they're deselected
	SelectedUnits.Empty();
	UE_LOG(LogRTSController, Log, TEXT("Selection cleared"));
}

bool ARTSPlayerController::IsUnitSelected(ARTSCharacterBase* Unit) const
{
	return SelectedUnits.Contains(Unit);
}

// ============================================
// COMMANDS
// ============================================

void ARTSPlayerController::CommandMoveToLocation(FVector Location)
{
	if (SelectedUnits.Num() == 0)
	{
		return;
	}

	// Send to server
	if (HasAuthority())
	{
		// We are the server
		for (ARTSCharacterBase* Unit : SelectedUnits)
		{
			if (Unit && Unit->IsAlive())
			{
				UAIBlueprintHelperLibrary::SimpleMoveToLocation(Unit->GetController(), Location);
			}
		}
	}
	else
	{
		// Send RPC to server
		ServerMoveUnitsToLocation(SelectedUnits, Location);
	}

	UE_LOG(LogRTSController, Log, TEXT("Move command to: %s"), *Location.ToString());
}

void ARTSPlayerController::CommandAttackTarget(AActor* Target)
{
	if (SelectedUnits.Num() == 0 || !Target)
	{
		return;
	}

	if (HasAuthority())
	{
		// Server: execute attack
		for (ARTSCharacterBase* Unit : SelectedUnits)
		{
			if (Unit && Unit->IsAlive())
			{
				// Move towards target and attack
				UAIBlueprintHelperLibrary::SimpleMoveToActor(Unit->GetController(), Target);
				// TODO: Set attack target on AI controller
			}
		}
	}
	else
	{
		ServerAttackTarget(SelectedUnits, Target);
	}

	UE_LOG(LogRTSController, Log, TEXT("Attack command on: %s"), *Target->GetName());
}

void ARTSPlayerController::CommandStop()
{
	for (ARTSCharacterBase* Unit : SelectedUnits)
	{
		if (Unit && Unit->IsAlive())
		{
			if (AController* UnitController = Unit->GetController())
			{
				UnitController->StopMovement();
			}
		}
	}
}

// ============================================
// SERVER RPCS
// ============================================

void ARTSPlayerController::ServerMoveUnitsToLocation_Implementation(const TArray<ARTSCharacterBase*>& Units, FVector Location)
{
	for (ARTSCharacterBase* Unit : Units)
	{
		if (Unit && Unit->IsAlive())
		{
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(Unit->GetController(), Location);
		}
	}
}

void ARTSPlayerController::ServerAttackTarget_Implementation(const TArray<ARTSCharacterBase*>& Units, AActor* Target)
{
	for (ARTSCharacterBase* Unit : Units)
	{
		if (Unit && Unit->IsAlive())
		{
			UAIBlueprintHelperLibrary::SimpleMoveToActor(Unit->GetController(), Target);
		}
	}
}

// ============================================
// CAMERA
// ============================================

ARTSCameraManager* ARTSPlayerController::GetCameraManager() const
{
	return Cast<ARTSCameraManager>(GetPawn());
}

void ARTSPlayerController::FocusCameraOnSelection()
{
	if (SelectedUnits.Num() == 0)
	{
		return;
	}

	// Calculate center of selected units
	FVector Center = FVector::ZeroVector;
	for (ARTSCharacterBase* Unit : SelectedUnits)
	{
		if (Unit)
		{
			Center += Unit->GetActorLocation();
		}
	}
	Center /= SelectedUnits.Num();

	// Move camera to center
	if (ARTSCameraManager* Camera = GetCameraManager())
	{
		Camera->MoveCameraTo(Center);
	}
}

// ============================================
// HELPERS
// ============================================

bool ARTSPlayerController::GetHitResultAtCursor(FHitResult& OutHit) const
{
	return GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, OutHit);
}
