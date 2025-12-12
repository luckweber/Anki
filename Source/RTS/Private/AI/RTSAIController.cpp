// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/RTSAIController.h"
#include "Characters/RTSCharacterBase.h"
#include "GAS/RTSAttributeSet.h"
#include "Components/RTSFactionComponent.h"
#include "NavigationSystem.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

ARTSAIController::ARTSAIController()
{
	PrimaryActorTick.bCanEverTick = true;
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

	if (bQueue && CurrentState != ERTSAIState::Idle)
	{
		CommandQueue.Add(Command);
		return;
	}

	CommandQueue.Empty();
	CurrentTarget = nullptr;
	MoveDestination = Location;
	SetState(ERTSAIState::Moving);

	UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, Location);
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

	if (bQueue && CurrentState != ERTSAIState::Idle)
	{
		CommandQueue.Add(Command);
		return;
	}

	CommandQueue.Empty();
	CurrentTarget = Target;
	SetState(ERTSAIState::Attacking);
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
	if (CommandQueue.Num() == 0)
	{
		return;
	}

	FRTSAICommand NextCommand = CommandQueue[0];
	CommandQueue.RemoveAt(0);

	switch (NextCommand.CommandType)
	{
		case ERTSAIState::Moving:
			CommandMoveTo(NextCommand.TargetLocation, false);
			break;
		case ERTSAIState::Attacking:
			CommandAttack(NextCommand.TargetActor, false);
			break;
		case ERTSAIState::Following:
			CommandFollow(NextCommand.TargetActor, CurrentFollowDistance, false);
			break;
		default:
			break;
	}
}

