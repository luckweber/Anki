// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RTSPlayerController.h"
#include "Player/RTSCameraManager.h"
#include "Characters/RTSCharacterBase.h"
#include "AI/RTSAIController.h"
#include "UI/RTSHUD.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"

DEFINE_LOG_CATEGORY(LogRTSController);

ARTSPlayerController::ARTSPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	// Initialize selection state
	SelectPressTime = 0.0f;
	bIsSelectHeld = false;
	
	// Initialize command state (prevent spam)
	LastCommandTime = 0.0f;
	LastCommandLocation = FVector::ZeroVector;
}

void ARTSPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogRTSController, Log, TEXT("RTSPlayerController BeginPlay"));

	// Set input mode to Game and UI (RTS style - cursor visible, can click world and UI)
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
	SetShowMouseCursor(true);
	
	UE_LOG(LogRTSController, Log, TEXT("Input Mode set to GameAndUI, Mouse Cursor: %s"), 
		GetMouseCursor() != EMouseCursor::None ? TEXT("VISIBLE") : TEXT("HIDDEN"));

	// Add input mapping context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			UE_LOG(LogRTSController, Log, TEXT("Added Input Mapping Context: %s"), *DefaultMappingContext->GetName());
		}
		else
		{
			UE_LOG(LogRTSController, Error, TEXT("DefaultMappingContext is NULL! Configure it in Blueprint."));
		}
	}
	else
	{
		UE_LOG(LogRTSController, Error, TEXT("Failed to get EnhancedInputLocalPlayerSubsystem!"));
	}
	
	// Verify Input Actions
	if (!SelectAction)
	{
		UE_LOG(LogRTSController, Error, TEXT("SelectAction is NULL! Configure it in Blueprint."));
	}
	if (!CommandAction)
	{
		UE_LOG(LogRTSController, Error, TEXT("CommandAction is NULL! Configure it in Blueprint."));
	}
}

void ARTSPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UE_LOG(LogRTSController, Log, TEXT("SetupInputComponent called"));

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		UE_LOG(LogRTSController, Log, TEXT("EnhancedInputComponent found"));
		
		// Select action
		if (SelectAction)
		{
			EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Started, this, &ARTSPlayerController::OnSelectPressed);
			EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Completed, this, &ARTSPlayerController::OnSelectReleased);
			UE_LOG(LogRTSController, Log, TEXT("SelectAction bound: %s"), *SelectAction->GetName());
		}
		else
		{
			UE_LOG(LogRTSController, Error, TEXT("SelectAction is NULL! Cannot bind."));
		}

		// Command action (right-click)
		if (CommandAction)
		{
			EnhancedInputComponent->BindAction(CommandAction, ETriggerEvent::Started, this, &ARTSPlayerController::OnCommandPressed);
			UE_LOG(LogRTSController, Log, TEXT("CommandAction bound: %s"), *CommandAction->GetName());
		}
		else
		{
			UE_LOG(LogRTSController, Error, TEXT("CommandAction is NULL! Cannot bind."));
		}
	}
	else
	{
		UE_LOG(LogRTSController, Error, TEXT("InputComponent is not EnhancedInputComponent! Enhanced Input may not be enabled."));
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
	UE_LOG(LogRTSController, Warning, TEXT("=== OnSelectPressed CALLED ==="));
	
	SelectPressTime = GetWorld()->GetTimeSeconds();
	GetMousePosition(SelectPressLocation.X, SelectPressLocation.Y);
	bIsSelectHeld = true;

	UE_LOG(LogRTSController, Log, TEXT("Mouse Position: X=%.2f, Y=%.2f"), SelectPressLocation.X, SelectPressLocation.Y);

	// Get what's under cursor
	FHitResult HitResult;
	bool bHit = GetHitResultAtCursor(HitResult);
	
	UE_LOG(LogRTSController, Log, TEXT("GetHitResultAtCursor: %s"), bHit ? TEXT("SUCCESS") : TEXT("FAILED"));
	
	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		UE_LOG(LogRTSController, Log, TEXT("Hit Actor: %s (Class: %s)"), 
			*GetNameSafe(HitActor), 
			HitActor ? *HitActor->GetClass()->GetName() : TEXT("NULL"));
		
		// Check if we clicked on a unit
		if (ARTSCharacterBase* ClickedUnit = Cast<ARTSCharacterBase>(HitActor))
		{
			UE_LOG(LogRTSController, Log, TEXT("Clicked on RTSCharacterBase: %s"), *ClickedUnit->GetName());
			
			// NO FX when clicking on character - only show FX for ground clicks (commands)
			// This prevents visual clutter and postprocess effects when selecting units
			
			// TODO: Check if unit belongs to this player
			if (IsInputKeyDown(EKeys::LeftShift))
			{
				// Add to selection
				UE_LOG(LogRTSController, Log, TEXT("Adding to selection (Shift held)"));
				AddUnitToSelection(ClickedUnit);
			}
			else
			{
				// Replace selection
				UE_LOG(LogRTSController, Log, TEXT("Selecting unit (replacing selection)"));
				SelectUnit(ClickedUnit);
			}
		}
		else
		{
			UE_LOG(LogRTSController, Log, TEXT("Hit actor is not RTSCharacterBase (Type: %s)"), 
				HitActor ? *HitActor->GetClass()->GetName() : TEXT("NULL"));
			
			// Spawn click FX at hit location (for ground clicks)
			if (ClickFX)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					this, ClickFX, HitResult.Location,
					FRotator::ZeroRotator, FVector(1.0f),
					true, true, ENCPoolMethod::None, true
				);
			}
			
			if (!IsInputKeyDown(EKeys::LeftShift))
			{
				// Clicked on nothing - clear selection
				UE_LOG(LogRTSController, Log, TEXT("Clearing selection (clicked on non-unit)"));
				ClearSelection();
			}
		}
	}
	else
	{
		UE_LOG(LogRTSController, Warning, TEXT("No hit result! Check collision channels and collision enabled on actors."));
		
		if (!IsInputKeyDown(EKeys::LeftShift))
		{
			// Clicked on nothing - clear selection
			ClearSelection();
		}
	}
	
	UE_LOG(LogRTSController, Warning, TEXT("=== OnSelectPressed END ==="));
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
	UE_LOG(LogRTSController, Warning, TEXT("=== OnCommandPressed CALLED ==="));
	
	if (SelectedUnits.Num() == 0)
	{
		UE_LOG(LogRTSController, Log, TEXT("No units selected, ignoring command"));
		return;
	}

	// Kenshi-style: Check if Shift is held for command queueing
	bool bQueueCommand = IsInputKeyDown(EKeys::LeftShift) || IsInputKeyDown(EKeys::RightShift);

	// Prevent command spam - only allow commands at minimum interval
	// BUT: Allow queueing commands even if recent (queue doesn't interrupt)
	float CurrentTime = GetWorld()->GetTimeSeconds();
	if (!bQueueCommand && (CurrentTime - LastCommandTime < MinCommandInterval))
	{
		UE_LOG(LogRTSController, Log, TEXT("Command ignored - too soon after last command (%.2f < %.2f)"), 
			CurrentTime - LastCommandTime, MinCommandInterval);
		return;
	}

	UE_LOG(LogRTSController, Log, TEXT("Command issued to %d selected units (Queue: %s)"), 
		SelectedUnits.Num(), bQueueCommand ? TEXT("Yes") : TEXT("No"));

	FHitResult HitResult;
	bool bHit = GetHitResultAtCursor(HitResult);
	
	UE_LOG(LogRTSController, Log, TEXT("GetHitResultAtCursor: %s"), bHit ? TEXT("SUCCESS") : TEXT("FAILED"));
	
	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		UE_LOG(LogRTSController, Log, TEXT("Hit Actor: %s (Class: %s)"), 
			*GetNameSafe(HitActor), 
			HitActor ? *HitActor->GetClass()->GetName() : TEXT("NULL"));
		
		// Check if we clicked on an enemy
		if (ARTSCharacterBase* TargetUnit = Cast<ARTSCharacterBase>(HitActor))
		{
			UE_LOG(LogRTSController, Log, TEXT("Command: Attack target %s (Queue: %s)"), 
				*TargetUnit->GetName(), bQueueCommand ? TEXT("Yes") : TEXT("No"));
			// TODO: Check if target is enemy
			CommandAttackTarget(TargetUnit, bQueueCommand);
			LastCommandTime = CurrentTime;
		}
		else
		{
			// Move to location
			FVector CommandLocation = HitResult.Location;
			
			// Prevent duplicate commands to same location (only if not queueing)
			if (!bQueueCommand)
			{
				float DistanceToLastCommand = FVector::Dist(CommandLocation, LastCommandLocation);
				if (DistanceToLastCommand < MinCommandDistance)
				{
					UE_LOG(LogRTSController, Log, TEXT("Command ignored - too close to last command location (%.2f < %.2f)"), 
						DistanceToLastCommand, MinCommandDistance);
					return;
				}
			}
			
			UE_LOG(LogRTSController, Log, TEXT("Command: Move to location %s (Queue: %s)"), 
				*CommandLocation.ToString(), bQueueCommand ? TEXT("Yes") : TEXT("No"));
			CommandMoveToLocation(CommandLocation, bQueueCommand);
			
			// Update last command location (only if not queueing)
			if (!bQueueCommand)
			{
				LastCommandLocation = CommandLocation;
			}
			LastCommandTime = CurrentTime;
			
			// Spawn click FX
			if (ClickFX)
			{
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(
					this, ClickFX, CommandLocation,
					FRotator::ZeroRotator, FVector(1.0f),
					true, true, ENCPoolMethod::None, true
				);
				UE_LOG(LogRTSController, Log, TEXT("Spawned click FX at location"));
			}
			else
			{
				UE_LOG(LogRTSController, Warning, TEXT("ClickFX is NULL! Configure it in Blueprint."));
			}
		}
	}
	else
	{
		UE_LOG(LogRTSController, Warning, TEXT("No hit result for command!"));
	}
	
	UE_LOG(LogRTSController, Warning, TEXT("=== OnCommandPressed END ==="));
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
		
		// Update HUD
		if (ARTSHUD* RTSHUD = GetRTSHUD())
		{
			RTSHUD->UpdateSelection(SelectedUnits);
		}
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
	
	// Update HUD
	if (ARTSHUD* RTSHUD = GetRTSHUD())
	{
		RTSHUD->UpdateSelection(SelectedUnits);
	}
}

bool ARTSPlayerController::IsUnitSelected(ARTSCharacterBase* Unit) const
{
	return SelectedUnits.Contains(Unit);
}

// ============================================
// COMMANDS
// ============================================

void ARTSPlayerController::CommandMoveToLocation(FVector Location, bool bQueue)
{
	UE_LOG(LogRTSController, Warning, TEXT("=== CommandMoveToLocation CALLED ==="));
	UE_LOG(LogRTSController, Log, TEXT("Target Location: %s, Queue: %s"), 
		*Location.ToString(), bQueue ? TEXT("Yes") : TEXT("No"));
	UE_LOG(LogRTSController, Log, TEXT("Selected Units Count: %d"), SelectedUnits.Num());
	
	if (SelectedUnits.Num() == 0)
	{
		UE_LOG(LogRTSController, Warning, TEXT("No units selected! Cannot move."));
		return;
	}

	// Always send to server via RPC for proper replication
	// Even if we're the server, using RPC ensures proper authority handling
	if (HasAuthority())
	{
		UE_LOG(LogRTSController, Log, TEXT("We are the server, executing move directly"));
		// We are the server - execute directly
		for (ARTSCharacterBase* Unit : SelectedUnits)
		{
			if (Unit && Unit->IsAlive())
			{
				AController* UnitController = Unit->GetController();
				if (UnitController && UnitController->HasAuthority())
				{
					// Kenshi-style: Use AIController's CommandMoveTo with queue support
					if (ARTSAIController* AIController = Cast<ARTSAIController>(UnitController))
					{
						UE_LOG(LogRTSController, Log, TEXT("Moving unit %s to %s (Queue: %s)"), 
							*Unit->GetName(), 
							*Location.ToString(),
							bQueue ? TEXT("Yes") : TEXT("No"));
						
						// Use AIController's CommandMoveTo which handles queueing
						AIController->CommandMoveTo(Location, bQueue);
					}
					else
					{
						// Fallback for non-RTS controllers
						UE_LOG(LogRTSController, Log, TEXT("Moving unit %s to %s (Fallback, no queue)"), 
							*Unit->GetName(), *Location.ToString());
						UAIBlueprintHelperLibrary::SimpleMoveToLocation(UnitController, Location);
					}
				}
				else
				{
					UE_LOG(LogRTSController, Error, TEXT("Unit %s has no Controller or controller has no authority! Cannot move."), *Unit->GetName());
				}
			}
			else
			{
				UE_LOG(LogRTSController, Warning, TEXT("Unit is NULL or dead: %s"), Unit ? *Unit->GetName() : TEXT("NULL"));
			}
		}
	}
	else
	{
		UE_LOG(LogRTSController, Log, TEXT("We are a client, sending RPC to server"));
		// Send RPC to server - this ensures movement is executed on server and replicated
		ServerMoveUnitsToLocation(SelectedUnits, Location, bQueue);
	}

	UE_LOG(LogRTSController, Warning, TEXT("=== CommandMoveToLocation END ==="));
}

void ARTSPlayerController::CommandAttackTarget(AActor* Target, bool bQueue)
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
				// Kenshi-style: Use AIController's CommandAttack with queue support
				if (ARTSAIController* AIController = Cast<ARTSAIController>(Unit->GetController()))
				{
					AIController->CommandAttack(Target, bQueue);
				}
				else
				{
					// Fallback for non-RTS controllers
					UAIBlueprintHelperLibrary::SimpleMoveToActor(Unit->GetController(), Target);
				}
			}
		}
	}
	else
	{
		ServerAttackTarget(SelectedUnits, Target, bQueue);
	}

	UE_LOG(LogRTSController, Log, TEXT("Attack command on: %s (Queue: %s)"), 
		*Target->GetName(), bQueue ? TEXT("Yes") : TEXT("No"));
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

void ARTSPlayerController::ServerMoveUnitsToLocation_Implementation(const TArray<ARTSCharacterBase*>& Units, FVector Location, bool bQueue)
{
	UE_LOG(LogRTSController, Warning, TEXT("=== ServerMoveUnitsToLocation CALLED ==="));
	UE_LOG(LogRTSController, Log, TEXT("Moving %d units to %s (HasAuthority: %s, Queue: %s)"), 
		Units.Num(), 
		*Location.ToString(),
		HasAuthority() ? TEXT("Yes") : TEXT("No"),
		bQueue ? TEXT("Yes") : TEXT("No"));
	
	// Ensure we're on the server
	if (!HasAuthority())
	{
		UE_LOG(LogRTSController, Error, TEXT("ServerMoveUnitsToLocation called but not on server!"));
		return;
	}
	
	for (ARTSCharacterBase* Unit : Units)
	{
		if (Unit && Unit->IsAlive())
		{
			AController* UnitController = Unit->GetController();
			if (UnitController && UnitController->HasAuthority())
			{
				// Kenshi-style: Use AIController's CommandMoveTo with queue support
				if (ARTSAIController* AIController = Cast<ARTSAIController>(UnitController))
				{
					UE_LOG(LogRTSController, Log, TEXT("Server: Moving unit %s to %s (Queue: %s)"), 
						*Unit->GetName(), 
						*Location.ToString(),
						bQueue ? TEXT("Yes") : TEXT("No"));
					
					// Use AIController's CommandMoveTo which handles queueing
					AIController->CommandMoveTo(Location, bQueue);
				}
				else
				{
					// Fallback for non-RTS controllers
					UE_LOG(LogRTSController, Log, TEXT("Server: Moving unit %s to %s (Fallback, no queue)"), 
						*Unit->GetName(), *Location.ToString());
					UAIBlueprintHelperLibrary::SimpleMoveToLocation(UnitController, Location);
				}
			}
			else
			{
				UE_LOG(LogRTSController, Error, TEXT("Server: Unit %s has no Controller or controller has no authority! Cannot move."), *Unit->GetName());
			}
		}
		else
		{
			UE_LOG(LogRTSController, Warning, TEXT("Server: Unit is NULL or dead"));
		}
	}
	
	UE_LOG(LogRTSController, Warning, TEXT("=== ServerMoveUnitsToLocation END ==="));
}

void ARTSPlayerController::ServerAttackTarget_Implementation(const TArray<ARTSCharacterBase*>& Units, AActor* Target, bool bQueue)
{
	UE_LOG(LogRTSController, Log, TEXT("ServerAttackTarget: %d units attacking %s (Queue: %s)"), 
		Units.Num(), *Target->GetName(), bQueue ? TEXT("Yes") : TEXT("No"));
	
	for (ARTSCharacterBase* Unit : Units)
	{
		if (Unit && Unit->IsAlive())
		{
			// Kenshi-style: Use AIController's CommandAttack with queue support
			if (ARTSAIController* AIController = Cast<ARTSAIController>(Unit->GetController()))
			{
				AIController->CommandAttack(Target, bQueue);
			}
			else
			{
				// Fallback for non-RTS controllers
				UAIBlueprintHelperLibrary::SimpleMoveToActor(Unit->GetController(), Target);
			}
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
	// IMPORTANT: Try Pawn channel FIRST (for characters) - this prioritizes characters over ground
	// This ensures we detect characters even if they're standing on the ground
	if (GetHitResultUnderCursor(ECollisionChannel::ECC_Pawn, true, OutHit))
	{
		// Check if it's actually a character (not just any pawn)
		if (Cast<ARTSCharacterBase>(OutHit.GetActor()))
		{
			return true;
		}
	}
	
	// Try WorldDynamic (for characters and other dynamic objects)
	if (GetHitResultUnderCursor(ECollisionChannel::ECC_WorldDynamic, true, OutHit))
	{
		// Check if it's a character
		if (Cast<ARTSCharacterBase>(OutHit.GetActor()))
		{
			return true;
		}
	}
	
	// Try Visibility channel (general purpose)
	if (GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, OutHit))
	{
		// If it's a character, return it
		if (Cast<ARTSCharacterBase>(OutHit.GetActor()))
		{
			return true;
		}
		// Otherwise, continue to check other channels
	}
	
	// Fallback: Try WorldStatic (for ground) - only if no character was found
	// This ensures ground is detected for movement commands
	if (GetHitResultUnderCursor(ECollisionChannel::ECC_WorldStatic, true, OutHit))
	{
		return true;
	}
	
	// Final fallback: return Visibility result even if not a character (for ground detection)
	if (GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, OutHit))
	{
		return true;
	}
	
	return false;
}

// ============================================
// HUD
// ============================================

ARTSHUD* ARTSPlayerController::GetRTSHUD() const
{
	return Cast<ARTSHUD>(GetHUD());
}

void ARTSPlayerController::ToggleInventoryUI(ARTSCharacterBase* InCharacter)
{
	if (ARTSHUD* RTSHUD = GetRTSHUD())
	{
		RTSHUD->ToggleInventoryUI(InCharacter);
	}
}

