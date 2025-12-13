// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/RTSAIController.h"
#include "Characters/RTSCharacterBase.h"
#include "GAS/RTSAttributeSet.h"
#include "Components/RTSFactionComponent.h"
#include "NavigationSystem.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"

ARTSAIController::ARTSAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Enable replication for AI Controller
	bReplicates = true;
	SetReplicates(true);
}

void ARTSAIController::BeginPlay()
{
	Super::BeginPlay();
}

void ARTSAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update attack cooldown
	TimeSinceLastAttack += DeltaTime;

	// Check if controlled character is dead
	ARTSCharacterBase* RTSChar = GetRTSCharacter();
	if (!RTSChar || !RTSChar->IsAlive())
	{
		SetState(ERTSAIState::Dead);
		return;
	}

	// Process command queue (Kenshi-style: process next command when idle)
	if (CurrentState == ERTSAIState::Idle && CommandQueue.Num() > 0)
	{
		FRTSAICommand NextCommand = CommandQueue[0];
		CommandQueue.RemoveAt(0);
		ExecuteCommand(NextCommand);
	}

	// Process based on current state
	switch (CurrentState)
	{
		case ERTSAIState::Moving:
			ProcessMovement(DeltaTime);
			break;
		case ERTSAIState::Attacking:
			ProcessCombat(DeltaTime);
			break;
		case ERTSAIState::Following:
			ProcessMovement(DeltaTime);
			break;
		case ERTSAIState::Patrolling:
			ProcessPatrol(DeltaTime);
			break;
		case ERTSAIState::Idle:
			// Check for auto-attack
			if (bAutoAttack && !bHoldPosition)
			{
				if (AActor* Enemy = FindNearestEnemy())
				{
					CommandAttack(Enemy);
				}
			}
			break;
		default:
			break;
	}
}

void ARTSAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	SetState(ERTSAIState::Idle);
}

void ARTSAIController::OnUnPossess()
{
	Super::OnUnPossess();
	SetState(ERTSAIState::Idle);
}

ARTSCharacterBase* ARTSAIController::GetRTSCharacter() const
{
	return Cast<ARTSCharacterBase>(GetPawn());
}

// ============================================
// COMMANDS
// ============================================

void ARTSAIController::CommandMoveTo(FVector Location, bool bQueue)
{
	FRTSAICommand Command;
	Command.CommandType = ERTSAIState::Moving;
	Command.TargetLocation = Location;
	Command.bQueue = bQueue;

	// Kenshi-style: If queueing and not idle, add to queue
	if (bQueue && CurrentState != ERTSAIState::Idle)
	{
		CommandQueue.Add(Command);
		UE_LOG(LogTemp, Log, TEXT("Command queued: Move to %s (Queue size: %d)"), 
			*Location.ToString(), CommandQueue.Num());
		return;
	}

	// Not queueing - execute immediately
	// If currently moving, handle smooth transition to new destination
	if (CurrentState == ERTSAIState::Moving)
	{
		// Clear queue first
		CommandQueue.Empty();
		
		// Check if new destination is very close to current destination
		// If so, don't interrupt movement (prevents animation stutter from micro-adjustments)
		float DistanceToCurrentDest = FVector::Dist(Location, MoveDestination);
		if (DistanceToCurrentDest < AcceptanceRadius * 2.0f) // Within 2x acceptance radius
		{
			UE_LOG(LogTemp, Log, TEXT("New destination too close to current (%.2f < %.2f), ignoring"), 
				DistanceToCurrentDest, AcceptanceRadius * 2.0f);
			return; // Don't interrupt for small changes
		}
		
		// New destination is significantly different - update smoothly
		// SimpleMoveToLocation handles smooth transitions when called during movement
		// It will automatically update the path without stuttering animation
		// Just update destination and call SimpleMoveToLocation - Unreal handles smooth transition
		MoveDestination = Location;
		
		// Update movement destination directly - SimpleMoveToLocation handles smooth path updates
		// This prevents animation stutter by letting Unreal's pathfinding handle the transition
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, Location);
		UE_LOG(LogTemp, Log, TEXT("Updating movement destination to %s (smooth transition)"), *Location.ToString());
		return;
	}

	// Not moving - execute immediately and clear queue
	CommandQueue.Empty();
	ExecuteCommand(Command);
}

void ARTSAIController::CommandAttack(AActor* Target, bool bQueue)
{
	if (!Target)
	{
		return;
	}

	FRTSAICommand Command;
	Command.CommandType = ERTSAIState::Attacking;
	Command.TargetActor = Target;
	Command.bQueue = bQueue;

	// Kenshi-style: If queueing and not idle, add to queue
	if (bQueue && CurrentState != ERTSAIState::Idle)
	{
		CommandQueue.Add(Command);
		UE_LOG(LogTemp, Log, TEXT("Command queued: Attack %s (Queue size: %d)"), 
			*Target->GetName(), CommandQueue.Num());
		return;
	}

	// Not queueing or idle - execute immediately and clear queue
	CommandQueue.Empty();
	ExecuteCommand(Command);
}

void ARTSAIController::CommandFollow(AActor* Target, float FollowDistance, bool bQueue)
{
	if (!Target)
	{
		return;
	}

	FRTSAICommand Command;
	Command.CommandType = ERTSAIState::Following;
	Command.TargetActor = Target;
	Command.bQueue = bQueue;

	if (bQueue && CurrentState != ERTSAIState::Idle)
	{
		CommandQueue.Add(Command);
		return;
	}

	CommandQueue.Empty();
	CurrentTarget = Target;
	CurrentFollowDistance = FollowDistance;
	SetState(ERTSAIState::Following);
}

void ARTSAIController::CommandPatrol(const TArray<FVector>& Points)
{
	if (Points.Num() < 2)
	{
		return;
	}

	CommandQueue.Empty();
	PatrolPoints = Points;
	CurrentPatrolIndex = 0;
	SetState(ERTSAIState::Patrolling);
	
	UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, PatrolPoints[0]);
}

void ARTSAIController::CommandStop()
{
	CommandQueue.Empty();
	CurrentTarget = nullptr;
	bHoldPosition = false;
	StopMovement();
	SetState(ERTSAIState::Idle);
}

void ARTSAIController::CommandHoldPosition()
{
	CommandStop();
	bHoldPosition = true;
}

// ============================================
// STATE
// ============================================

void ARTSAIController::SetState(ERTSAIState NewState)
{
	if (CurrentState != NewState)
	{
		CurrentState = NewState;
		OnStateChanged.Broadcast(NewState);
	}
}

// ============================================
// PROCESSING
// ============================================

void ARTSAIController::ProcessMovement(float DeltaTime)
{
	// Check if following a target
	if (CurrentState == ERTSAIState::Following && CurrentTarget)
	{
		float Distance = FVector::Dist(GetPawn()->GetActorLocation(), CurrentTarget->GetActorLocation());
		
		if (Distance > CurrentFollowDistance * 1.5f)
		{
			// Move towards target
			UAIBlueprintHelperLibrary::SimpleMoveToActor(this, CurrentTarget);
		}
		else if (Distance < CurrentFollowDistance * 0.5f)
		{
			// Too close, stop
			StopMovement();
		}
	}
}

void ARTSAIController::ProcessCombat(float DeltaTime)
{
	if (!CurrentTarget)
	{
		// No target, go back to idle
		SetState(ERTSAIState::Idle);
		ProcessNextCommand();
		return;
	}

	// Check if target is still valid
	ARTSCharacterBase* TargetChar = Cast<ARTSCharacterBase>(CurrentTarget);
	if (TargetChar && !TargetChar->IsAlive())
	{
		CurrentTarget = nullptr;
		SetState(ERTSAIState::Idle);
		ProcessNextCommand();
		return;
	}

	// Check distance to target
	if (IsInAttackRange(CurrentTarget))
	{
		// In range - attack
		StopMovement();
		ExecuteAttack();
	}
	else
	{
		// Move towards target
		UAIBlueprintHelperLibrary::SimpleMoveToActor(this, CurrentTarget);
	}
}

void ARTSAIController::ProcessPatrol(float DeltaTime)
{
	// Check for enemies while patrolling
	if (bAutoAttack)
	{
		if (AActor* Enemy = FindNearestEnemy())
		{
			CommandAttack(Enemy);
			return;
		}
	}
}

void ARTSAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);

	if (CurrentState == ERTSAIState::Moving)
	{
		SetState(ERTSAIState::Idle);
		ProcessNextCommand();
	}
	else if (CurrentState == ERTSAIState::Patrolling)
	{
		// Move to next patrol point
		CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, PatrolPoints[CurrentPatrolIndex]);
	}
}

// ============================================
// COMBAT
// ============================================

AActor* ARTSAIController::FindNearestEnemy()
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return nullptr;
	}

	// Sphere overlap to find potential targets
	TArray<AActor*> OverlappingActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

	UKismetSystemLibrary::SphereOverlapActors(
		GetWorld(),
		ControlledPawn->GetActorLocation(),
		DetectionRange,
		ObjectTypes,
		ARTSCharacterBase::StaticClass(),
		TArray<AActor*>{ ControlledPawn },
		OverlappingActors
	);

	// Find nearest enemy using faction system
	float NearestDistance = MAX_FLT;
	AActor* NearestEnemy = nullptr;

	for (AActor* Actor : OverlappingActors)
	{
		ARTSCharacterBase* OtherChar = Cast<ARTSCharacterBase>(Actor);
		if (!OtherChar || !OtherChar->IsAlive())
		{
			continue;
		}

		// Use faction system to check if enemy
		if (!IsEnemy(Actor))
		{
			continue;
		}
		
		float Distance = FVector::Dist(ControlledPawn->GetActorLocation(), Actor->GetActorLocation());
		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			NearestEnemy = Actor;
		}
	}

	return NearestEnemy;
}

bool ARTSAIController::IsEnemy(AActor* OtherActor) const
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn || !OtherActor)
	{
		return false;
	}

	// Get our faction component
	URTSFactionComponent* OurFaction = ControlledPawn->FindComponentByClass<URTSFactionComponent>();
	if (!OurFaction)
	{
		return false;
	}

	return OurFaction->IsHostileTo(OtherActor);
}

bool ARTSAIController::IsFriendly(AActor* OtherActor) const
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn || !OtherActor)
	{
		return false;
	}

	URTSFactionComponent* OurFaction = ControlledPawn->FindComponentByClass<URTSFactionComponent>();
	if (!OurFaction)
	{
		return false;
	}

	return OurFaction->IsFriendlyTo(OtherActor);
}

bool ARTSAIController::IsInAttackRange(AActor* Target) const
{
	if (!Target || !GetPawn())
	{
		return false;
	}

	float Distance = FVector::Dist(GetPawn()->GetActorLocation(), Target->GetActorLocation());
	return Distance <= AttackRange;
}

void ARTSAIController::ExecuteAttack()
{
	if (TimeSinceLastAttack < AttackCooldown)
	{
		return;
	}

	ARTSCharacterBase* RTSChar = GetRTSCharacter();
	ARTSCharacterBase* TargetChar = Cast<ARTSCharacterBase>(CurrentTarget);

	if (!RTSChar || !TargetChar)
	{
		return;
	}

	// Try to activate melee attack ability
	if (URTSAbilitySystemComponent* ASC = RTSChar->GetRTSAbilitySystemComponent())
	{
		// Find and activate attack ability
		// For now, directly apply damage (abilities can be triggered from Blueprints)
		float Damage = 10.0f;
		if (URTSAttributeSet* Attrs = RTSChar->GetAttributeSet())
		{
			Damage = Attrs->GetMeleeDamage();
		}

		TargetChar->ApplyDamage(Damage, RTSChar);
		TimeSinceLastAttack = 0.0f;

		// Face target
		FVector Direction = (TargetChar->GetActorLocation() - RTSChar->GetActorLocation()).GetSafeNormal();
		RTSChar->SetActorRotation(Direction.Rotation());
	}
}

void ARTSAIController::ProcessNextCommand()
{
	if (CommandQueue.Num() > 0)
	{
		FRTSAICommand NextCommand = CommandQueue[0];
		CommandQueue.RemoveAt(0);
		ExecuteCommand(NextCommand);
	}
}

void ARTSAIController::ExecuteCommand(const FRTSAICommand& Command)
{
	switch (Command.CommandType)
	{
		case ERTSAIState::Moving:
		{
			CurrentTarget = nullptr;
			MoveDestination = Command.TargetLocation;
			
			// Only change state if not already moving (prevents animation stutter)
			if (CurrentState != ERTSAIState::Moving)
			{
				SetState(ERTSAIState::Moving);
			}
			
			// Execute movement - SimpleMoveToLocation handles smooth transitions
			// If already moving, it will smoothly change direction without stutter
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, Command.TargetLocation);
			UE_LOG(LogTemp, Log, TEXT("Executing command: Move to %s"), *Command.TargetLocation.ToString());
			break;
		}
		case ERTSAIState::Attacking:
		{
			if (Command.TargetActor)
			{
				CurrentTarget = Command.TargetActor;
				SetState(ERTSAIState::Attacking);
				UE_LOG(LogTemp, Log, TEXT("Executing command: Attack %s"), *Command.TargetActor->GetName());
			}
			break;
		}
		case ERTSAIState::Following:
		{
			if (Command.TargetActor)
			{
				CurrentTarget = Command.TargetActor;
				CurrentFollowDistance = 200.0f; // Default follow distance
				SetState(ERTSAIState::Following);
				UAIBlueprintHelperLibrary::SimpleMoveToActor(this, Command.TargetActor);
				UE_LOG(LogTemp, Log, TEXT("Executing command: Follow %s"), *Command.TargetActor->GetName());
			}
			break;
		}
		default:
			break;
	}
}

