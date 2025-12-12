// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Jobs/RTSJobTypes.h"
#include "RTSJobComponent.generated.h"

class ARTSCharacterBase;
class URTSResourceComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnJobStateChanged, ERTSJobType, JobType, ERTSJobState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnJobProgress, ERTSJobType, JobType, float, Progress);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnJobCompleted, ERTSJobType, JobType, ERTSResourceType, ResourceType, int32, Amount);

/**
 * URTSJobComponent
 * 
 * Component that manages jobs/work for a character.
 * Handles automatic job selection based on priorities and availability.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSJobComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSJobComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// JOB ASSIGNMENT
	// ============================================

	/** Assign a specific job */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void AssignJob(const FRTSJobAssignment& Job);

	/** Clear current job */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void ClearJob();

	/** Pause current job */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void PauseJob();

	/** Resume paused job */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void ResumeJob();

	/** Get current job */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	FRTSJobAssignment GetCurrentJob() const { return CurrentJob; }

	/** Is currently working? */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	bool IsWorking() const { return CurrentJob.IsActive(); }

	/** Has a job assigned? */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	bool HasJob() const { return CurrentJob.IsValid(); }

	// ============================================
	// PRIORITIES
	// ============================================

	/** Set priority for a job type */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void SetJobPriority(ERTSJobType JobType, ERTSJobPriority Priority);

	/** Get priority for a job type */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	ERTSJobPriority GetJobPriority(ERTSJobType JobType) const;

	/** Is job type enabled? */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	bool IsJobEnabled(ERTSJobType JobType) const;

	/** Get all enabled jobs sorted by priority */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	TArray<ERTSJobType> GetEnabledJobsByPriority() const;

	// ============================================
	// AUTO-WORK
	// ============================================

	/** Enable/disable automatic job finding */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	void SetAutoWork(bool bEnable);

	/** Is auto-work enabled? */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	bool IsAutoWorkEnabled() const { return bAutoWork; }

	/** Find best available job based on priorities */
	UFUNCTION(BlueprintCallable, Category = "RTS|Jobs")
	FRTSJobAssignment FindBestJob();

	// ============================================
	// INVENTORY
	// ============================================

	/** Get resources currently being carried */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	int32 GetCarriedResources() const { return CurrentJob.ResourcesCarried; }

	/** Get type of carried resource */
	UFUNCTION(BlueprintPure, Category = "RTS|Jobs")
	ERTSResourceType GetCarriedResourceType() const { return CurrentJob.ResourceType; }

	/** Max resources this character can carry */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Jobs")
	int32 MaxCarryCapacity = 10;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Jobs")
	FOnJobStateChanged OnJobStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Jobs")
	FOnJobProgress OnJobProgress;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Jobs")
	FOnJobCompleted OnJobCompleted;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Default job priorities */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Jobs")
	FRTSJobPrioritySettings DefaultPriorities;

	/** Auto-find work when idle? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Jobs")
	bool bAutoWork = true;

	/** Range to search for work */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Jobs", meta = (ClampMin = "100"))
	float WorkSearchRadius = 2000.0f;

	/** Time between auto-work checks */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Jobs", meta = (ClampMin = "0.1"))
	float AutoWorkCheckInterval = 2.0f;

protected:
	/** Process current job */
	void ProcessJob(float DeltaTime);

	/** Set job state */
	void SetJobState(ERTSJobState NewState);

	/** Move to workplace */
	void MoveToWorkplace();

	/** Move to storage */
	void MoveToStorage();

	/** Perform work tick */
	void DoWork(float DeltaTime);

	/** Store carried resources */
	void StoreResources();

	/** Get owning character */
	ARTSCharacterBase* GetOwningCharacter() const;

	/** Find nearest workplace for job type */
	AActor* FindNearestWorkplace(ERTSJobType JobType);

	/** Find nearest storage for resource type */
	AActor* FindNearestStorage(ERTSResourceType ResourceType);

	/** Check if at location */
	bool IsAtLocation(AActor* Target, float AcceptanceRadius = 150.0f) const;

private:
	/** Current job assignment */
	UPROPERTY(Replicated)
	FRTSJobAssignment CurrentJob;

	/** Job priorities (not replicated - maps cannot be replicated) */
	UPROPERTY()
	FRTSJobPrioritySettings JobPriorities;

	/** Time since last auto-work check */
	float TimeSinceAutoWorkCheck = 0.0f;
};

