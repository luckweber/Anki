// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "RTSAIController.generated.h"

class ARTSCharacterBase;
class UNavigationSystemV1;
class URTSFactionComponent;

/**
 * ERTSAIState
 * 
 * Current state of the AI unit.
 */
UENUM(BlueprintType)
enum class ERTSAIState : uint8
{
	Idle            UMETA(DisplayName = "Idle"),
	Moving          UMETA(DisplayName = "Moving"),
	Attacking       UMETA(DisplayName = "Attacking"),
	Following       UMETA(DisplayName = "Following"),
	Patrolling      UMETA(DisplayName = "Patrolling"),
	Fleeing         UMETA(DisplayName = "Fleeing"),
	Dead            UMETA(DisplayName = "Dead")
};

/**
 * FRTSAICommand
 * 
 * Represents a command given to an AI unit.
 */
USTRUCT(BlueprintType)
struct FRTSAICommand
{
	GENERATED_BODY()

	/** Type of command */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|AI")
	ERTSAIState CommandType = ERTSAIState::Idle;

	/** Target location (for move commands) */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|AI")
	FVector TargetLocation = FVector::ZeroVector;

	/** Target actor (for attack/follow commands) */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|AI")
	AActor* TargetActor = nullptr;

	/** Should this be queued after current command? */
	UPROPERTY(BlueprintReadWrite, Category = "RTS|AI")
	bool bQueue = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAIStateChanged, ERTSAIState, NewState);

/**
 * ARTSAIController
 * 
 * AI Controller for RTS units. Handles:
 * - Movement commands
 * - Attack commands
 * - Follow commands
 * - Patrol routes
 * - Auto-attack when in range
 */
UCLASS()
class RTS_API ARTSAIController : public AAIController
{
	GENERATED_BODY()

public:
	ARTSAIController();

	// ============================================
	// COMMANDS
	// ============================================

	/** Command unit to move to a location */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandMoveTo(FVector Location, bool bQueue = false);

	/** Command unit to attack a target */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandAttack(AActor* Target, bool bQueue = false);

	/** Command unit to follow another unit */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandFollow(AActor* Target, float FollowDistance = 200.0f, bool bQueue = false);

	/** Command unit to patrol between points */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandPatrol(const TArray<FVector>& PatrolPoints);

	/** Command unit to stop current action */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandStop();

	/** Command unit to hold position (no auto-movement) */
	UFUNCTION(BlueprintCallable, Category = "RTS|AI")
	void CommandHoldPosition();

	// ============================================
	// STATE
	// ============================================

	/** Get current AI state */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	ERTSAIState GetCurrentState() const { return CurrentState; }

	/** Get the controlled RTS character */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	ARTSCharacterBase* GetRTSCharacter() const;

	/** Is the unit currently in combat? */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	bool IsInCombat() const { return CurrentState == ERTSAIState::Attacking; }

	/** Get current attack target */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	AActor* GetCurrentTarget() const { return CurrentTarget; }

	/** Check if actor is an enemy */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	bool IsEnemy(AActor* OtherActor) const;

	/** Check if actor is friendly */
	UFUNCTION(BlueprintPure, Category = "RTS|AI")
	bool IsFriendly(AActor* OtherActor) const;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Distance to detect enemies */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|AI")
	float DetectionRange = 800.0f;

	/** Distance to start attacking */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|AI")
	float AttackRange = 200.0f;

	/** Should auto-attack enemies in range? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|AI")
	bool bAutoAttack = true;

	/** Acceptance radius for movement */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|AI")
	float AcceptanceRadius = 50.0f;

	// ============================================
	// EVENTS
	// ============================================

	/** Called when AI state changes */
	UPROPERTY(BlueprintAssignable, Category = "RTS|AI")
	FOnAIStateChanged OnStateChanged;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	/** Process movement */
	void ProcessMovement(float DeltaTime);

	/** Process combat */
	void ProcessCombat(float DeltaTime);

	/** Process patrol */
	void ProcessPatrol(float DeltaTime);

	/** Find nearest enemy in range */
	AActor* FindNearestEnemy();

	/** Check if target is in attack range */
	bool IsInAttackRange(AActor* Target) const;

	/** Set the current state */
	void SetState(ERTSAIState NewState);

	/** Execute an attack on current target */
	void ExecuteAttack();

private:
	/** Current AI state */
	UPROPERTY()
	ERTSAIState CurrentState = ERTSAIState::Idle;

	/** Current target (for attack/follow) */
	UPROPERTY()
	AActor* CurrentTarget = nullptr;

	/** Current move destination */
	FVector MoveDestination;

	/** Follow distance */
	float CurrentFollowDistance = 200.0f;

	/** Patrol points */
	TArray<FVector> PatrolPoints;

	/** Current patrol point index */
	int32 CurrentPatrolIndex = 0;

	/** Is holding position? */
	bool bHoldPosition = false;

	/** Command queue */
	TArray<FRTSAICommand> CommandQueue;

	/** Time since last attack */
	float TimeSinceLastAttack = 0.0f;

	/** Attack cooldown */
	float AttackCooldown = 1.0f;

	/** Process next command in queue */
	void ProcessNextCommand();

	/** Execute a command */
	void ExecuteCommand(const FRTSAICommand& Command);
};

