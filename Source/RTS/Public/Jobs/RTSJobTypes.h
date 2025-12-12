// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSJobTypes.generated.h"

class ARTSCharacterBase;
class AActor;

/**
 * ERTSJobType
 * 
 * Types of jobs that characters can perform.
 */
UENUM(BlueprintType)
enum class ERTSJobType : uint8
{
	None            UMETA(DisplayName = "None"),
	
	// Resource gathering
	Mining          UMETA(DisplayName = "Mining"),
	Farming         UMETA(DisplayName = "Farming"),
	Woodcutting     UMETA(DisplayName = "Woodcutting"),
	
	// Logistics
	Hauling         UMETA(DisplayName = "Hauling"),
	
	// Production
	Crafting        UMETA(DisplayName = "Crafting"),
	Cooking         UMETA(DisplayName = "Cooking"),
	Smithing        UMETA(DisplayName = "Smithing"),
	
	// Construction
	Building        UMETA(DisplayName = "Building"),
	Repairing       UMETA(DisplayName = "Repairing"),
	
	// Medical
	Healing         UMETA(DisplayName = "Healing"),
	
	// Combat
	Guarding        UMETA(DisplayName = "Guarding"),
	Patrolling      UMETA(DisplayName = "Patrolling"),
	
	// Research
	Researching     UMETA(DisplayName = "Researching")
};

/**
 * ERTSJobState
 * 
 * Current state of a job.
 */
UENUM(BlueprintType)
enum class ERTSJobState : uint8
{
	Idle            UMETA(DisplayName = "Idle"),
	MovingToWork    UMETA(DisplayName = "Moving to Workplace"),
	Working         UMETA(DisplayName = "Working"),
	MovingToStorage UMETA(DisplayName = "Moving to Storage"),
	Storing         UMETA(DisplayName = "Storing"),
	Paused          UMETA(DisplayName = "Paused"),
	Completed       UMETA(DisplayName = "Completed"),
	Failed          UMETA(DisplayName = "Failed")
};

/**
 * ERTSJobPriority
 * 
 * Priority level for jobs.
 */
UENUM(BlueprintType)
enum class ERTSJobPriority : uint8
{
	Disabled = 0    UMETA(DisplayName = "Disabled"),
	Low = 1         UMETA(DisplayName = "Low"),
	Normal = 2      UMETA(DisplayName = "Normal"),
	High = 3        UMETA(DisplayName = "High"),
	Critical = 4    UMETA(DisplayName = "Critical")
};

/**
 * FRTSJobDefinition
 * 
 * Defines a job type and its properties.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSJobDefinition
{
	GENERATED_BODY()

	FRTSJobDefinition()
		: JobType(ERTSJobType::None)
		, DisplayName(TEXT("Unknown Job"))
		, BaseWorkTime(5.0f)
		, StaminaCostPerTick(1.0f)
		, RequiredSkill(NAME_None)
		, SkillXPPerWork(1.0f)
	{
	}

	/** Type of job */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	ERTSJobType JobType;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	FString DisplayName;

	/** Base time to complete one work cycle (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job", meta = (ClampMin = "0.1"))
	float BaseWorkTime;

	/** Stamina cost per tick */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job", meta = (ClampMin = "0"))
	float StaminaCostPerTick;

	/** Skill that affects this job */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	FName RequiredSkill;

	/** XP gained per work cycle */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job", meta = (ClampMin = "0"))
	float SkillXPPerWork;

	/** Required tool type (empty = no tool needed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	FName RequiredTool;
};

/**
 * FRTSJobAssignment
 * 
 * A specific job assignment for a character.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSJobAssignment
{
	GENERATED_BODY()

	FRTSJobAssignment()
		: JobType(ERTSJobType::None)
		, Priority(ERTSJobPriority::Normal)
		, State(ERTSJobState::Idle)
		, Workplace(nullptr)
		, StorageTarget(nullptr)
		, Progress(0.0f)
		, ResourcesCarried(0)
	{
	}

	/** Type of job */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	ERTSJobType JobType;

	/** Priority of this job */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Job")
	ERTSJobPriority Priority;

	/** Current state */
	UPROPERTY(BlueprintReadOnly, Category = "Job")
	ERTSJobState State;

	/** Workplace (mine, farm, workshop, etc.) */
	UPROPERTY(BlueprintReadWrite, Category = "Job")
	AActor* Workplace;

	/** Where to store gathered resources */
	UPROPERTY(BlueprintReadWrite, Category = "Job")
	AActor* StorageTarget;

	/** Current work progress (0-1) */
	UPROPERTY(BlueprintReadOnly, Category = "Job")
	float Progress;

	/** Resources currently being carried */
	UPROPERTY(BlueprintReadOnly, Category = "Job")
	int32 ResourcesCarried;

	/** Type of resource being worked with */
	UPROPERTY(BlueprintReadWrite, Category = "Job")
	ERTSResourceType ResourceType;

	bool IsValid() const { return JobType != ERTSJobType::None; }
	bool IsActive() const { return State == ERTSJobState::Working || State == ERTSJobState::MovingToWork || State == ERTSJobState::MovingToStorage; }
};

/**
 * FRTSJobPrioritySettings
 * 
 * Per-job-type priority settings for a character.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSJobPrioritySettings
{
	GENERATED_BODY()

	/** Priority for each job type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jobs")
	TMap<ERTSJobType, ERTSJobPriority> JobPriorities;

	ERTSJobPriority GetPriority(ERTSJobType JobType) const
	{
		const ERTSJobPriority* Found = JobPriorities.Find(JobType);
		return Found ? *Found : ERTSJobPriority::Disabled;
	}

	void SetPriority(ERTSJobType JobType, ERTSJobPriority Priority)
	{
		JobPriorities.Add(JobType, Priority);
	}
};

