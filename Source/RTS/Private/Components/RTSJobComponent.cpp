// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSJobComponent.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSResourceComponent.h"
#include "Components/RTSFactionComponent.h"
#include "AI/RTSAIController.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"

URTSJobComponent::URTSJobComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);

	// Initialize default priorities
	DefaultPriorities.SetPriority(ERTSJobType::Mining, ERTSJobPriority::Normal);
	DefaultPriorities.SetPriority(ERTSJobType::Farming, ERTSJobPriority::Normal);
	DefaultPriorities.SetPriority(ERTSJobType::Hauling, ERTSJobPriority::Normal);
	DefaultPriorities.SetPriority(ERTSJobType::Building, ERTSJobPriority::High);
	DefaultPriorities.SetPriority(ERTSJobType::Healing, ERTSJobPriority::Critical);
}

void URTSJobComponent::BeginPlay()
{
	Super::BeginPlay();
	JobPriorities = DefaultPriorities;
}

void URTSJobComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Only tick on server
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// Process current job
	if (HasJob())
	{
		ProcessJob(DeltaTime);
	}
	// Auto-find work if enabled
	else if (bAutoWork)
	{
		TimeSinceAutoWorkCheck += DeltaTime;
		if (TimeSinceAutoWorkCheck >= AutoWorkCheckInterval)
		{
			TimeSinceAutoWorkCheck = 0.0f;
			FRTSJobAssignment NewJob = FindBestJob();
			if (NewJob.IsValid())
			{
				AssignJob(NewJob);
			}
		}
	}
}

void URTSJobComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(URTSJobComponent, CurrentJob);
	DOREPLIFETIME(URTSJobComponent, JobPriorities);
}

// ============================================
// JOB ASSIGNMENT
// ============================================

void URTSJobComponent::AssignJob(const FRTSJobAssignment& Job)
{
	ClearJob();
	CurrentJob = Job;
	CurrentJob.State = ERTSJobState::Idle;
	CurrentJob.Progress = 0.0f;

	// Start moving to workplace
	if (CurrentJob.Workplace)
	{
		MoveToWorkplace();
	}
	else
	{
		SetJobState(ERTSJobState::Failed);
	}
}

void URTSJobComponent::ClearJob()
{
	if (HasJob())
	{
		// Drop any carried resources at current location
		// TODO: Could spawn dropped items
		CurrentJob = FRTSJobAssignment();
		SetJobState(ERTSJobState::Idle);
	}
}

void URTSJobComponent::PauseJob()
{
	if (CurrentJob.IsActive())
	{
		SetJobState(ERTSJobState::Paused);
		
		// Stop movement
		if (ARTSCharacterBase* Character = GetOwningCharacter())
		{
			if (ARTSAIController* AI = Cast<ARTSAIController>(Character->GetController()))
			{
				AI->CommandStop();
			}
		}
	}
}

void URTSJobComponent::ResumeJob()
{
	if (CurrentJob.State == ERTSJobState::Paused)
	{
		// Return to appropriate state
		if (CurrentJob.ResourcesCarried > 0)
		{
			MoveToStorage();
		}
		else
		{
			MoveToWorkplace();
		}
	}
}

// ============================================
// PRIORITIES
// ============================================

void URTSJobComponent::SetJobPriority(ERTSJobType JobType, ERTSJobPriority Priority)
{
	JobPriorities.SetPriority(JobType, Priority);
}

ERTSJobPriority URTSJobComponent::GetJobPriority(ERTSJobType JobType) const
{
	return JobPriorities.GetPriority(JobType);
}

bool URTSJobComponent::IsJobEnabled(ERTSJobType JobType) const
{
	return GetJobPriority(JobType) != ERTSJobPriority::Disabled;
}

TArray<ERTSJobType> URTSJobComponent::GetEnabledJobsByPriority() const
{
	TArray<TPair<ERTSJobType, ERTSJobPriority>> JobList;

	for (const auto& Pair : JobPriorities.JobPriorities)
	{
		if (Pair.Value != ERTSJobPriority::Disabled)
		{
			JobList.Add(TPair<ERTSJobType, ERTSJobPriority>(Pair.Key, Pair.Value));
		}
	}

	// Sort by priority (highest first)
	JobList.Sort([](const auto& A, const auto& B) {
		return static_cast<uint8>(A.Value) > static_cast<uint8>(B.Value);
	});

	TArray<ERTSJobType> Result;
	for (const auto& Pair : JobList)
	{
		Result.Add(Pair.Key);
	}

	return Result;
}

// ============================================
// AUTO-WORK
// ============================================

void URTSJobComponent::SetAutoWork(bool bEnable)
{
	bAutoWork = bEnable;
}

FRTSJobAssignment URTSJobComponent::FindBestJob()
{
	TArray<ERTSJobType> PriorityJobs = GetEnabledJobsByPriority();

	for (ERTSJobType JobType : PriorityJobs)
	{
		// Find workplace for this job type
		AActor* Workplace = FindNearestWorkplace(JobType);
		if (Workplace)
		{
			FRTSJobAssignment Job;
			Job.JobType = JobType;
			Job.Priority = GetJobPriority(JobType);
			Job.Workplace = Workplace;

			// Determine resource type based on job
			switch (JobType)
			{
				case ERTSJobType::Mining:
					Job.ResourceType = ERTSResourceType::Iron; // Could be copper, stone based on mine
					break;
				case ERTSJobType::Farming:
					Job.ResourceType = ERTSResourceType::Food;
					break;
				case ERTSJobType::Woodcutting:
					Job.ResourceType = ERTSResourceType::Wood;
					break;
				default:
					Job.ResourceType = ERTSResourceType::None;
					break;
			}

			// Find storage if needed
			if (Job.ResourceType != ERTSResourceType::None)
			{
				Job.StorageTarget = FindNearestStorage(Job.ResourceType);
			}

			return Job;
		}
	}

	return FRTSJobAssignment();
}

// ============================================
// INTERNAL
// ============================================

void URTSJobComponent::ProcessJob(float DeltaTime)
{
	switch (CurrentJob.State)
	{
		case ERTSJobState::MovingToWork:
			if (IsAtLocation(CurrentJob.Workplace))
			{
				SetJobState(ERTSJobState::Working);
			}
			break;

		case ERTSJobState::Working:
			DoWork(DeltaTime);
			break;

		case ERTSJobState::MovingToStorage:
			if (IsAtLocation(CurrentJob.StorageTarget))
			{
				SetJobState(ERTSJobState::Storing);
				StoreResources();
			}
			break;

		case ERTSJobState::Storing:
			// After storing, go back to workplace
			if (CurrentJob.Workplace)
			{
				MoveToWorkplace();
			}
			else
			{
				SetJobState(ERTSJobState::Completed);
				ClearJob();
			}
			break;

		default:
			break;
	}
}

void URTSJobComponent::SetJobState(ERTSJobState NewState)
{
	if (CurrentJob.State != NewState)
	{
		CurrentJob.State = NewState;
		OnJobStateChanged.Broadcast(CurrentJob.JobType, NewState);
	}
}

void URTSJobComponent::MoveToWorkplace()
{
	if (!CurrentJob.Workplace)
	{
		SetJobState(ERTSJobState::Failed);
		return;
	}

	SetJobState(ERTSJobState::MovingToWork);

	ARTSCharacterBase* Character = GetOwningCharacter();
	if (Character)
	{
		if (ARTSAIController* AI = Cast<ARTSAIController>(Character->GetController()))
		{
			AI->CommandMoveTo(CurrentJob.Workplace->GetActorLocation());
		}
	}
}

void URTSJobComponent::MoveToStorage()
{
	if (!CurrentJob.StorageTarget)
	{
		// Find storage
		CurrentJob.StorageTarget = FindNearestStorage(CurrentJob.ResourceType);
		if (!CurrentJob.StorageTarget)
		{
			// No storage available - just drop resources
			CurrentJob.ResourcesCarried = 0;
			MoveToWorkplace();
			return;
		}
	}

	SetJobState(ERTSJobState::MovingToStorage);

	ARTSCharacterBase* Character = GetOwningCharacter();
	if (Character)
	{
		if (ARTSAIController* AI = Cast<ARTSAIController>(Character->GetController()))
		{
			AI->CommandMoveTo(CurrentJob.StorageTarget->GetActorLocation());
		}
	}
}

void URTSJobComponent::DoWork(float DeltaTime)
{
	// Check if workplace still valid
	if (!CurrentJob.Workplace)
	{
		SetJobState(ERTSJobState::Failed);
		return;
	}

	// Work progress
	float WorkSpeed = 1.0f; // Could be modified by skills
	CurrentJob.Progress += DeltaTime * WorkSpeed / 5.0f; // 5 seconds per work cycle
	OnJobProgress.Broadcast(CurrentJob.JobType, CurrentJob.Progress);

	// Complete work cycle
	if (CurrentJob.Progress >= 1.0f)
	{
		CurrentJob.Progress = 0.0f;

		// Get resources from workplace
		URTSResourceComponent* ResourceComp = CurrentJob.Workplace->FindComponentByClass<URTSResourceComponent>();
		if (ResourceComp && ResourceComp->IsResourceNode())
		{
			int32 Extracted = ResourceComp->ExtractResource(1);
			CurrentJob.ResourcesCarried += Extracted;

			OnJobCompleted.Broadcast(CurrentJob.JobType, CurrentJob.ResourceType, Extracted);

			// Check if we need to go store
			if (CurrentJob.ResourcesCarried >= MaxCarryCapacity)
			{
				MoveToStorage();
			}
			// Check if resource depleted
			else if (ResourceComp->IsDepleted())
			{
				if (CurrentJob.ResourcesCarried > 0)
				{
					MoveToStorage();
				}
				else
				{
					SetJobState(ERTSJobState::Completed);
					ClearJob();
				}
			}
		}
	}
}

void URTSJobComponent::StoreResources()
{
	if (!CurrentJob.StorageTarget || CurrentJob.ResourcesCarried <= 0)
	{
		return;
	}

	URTSResourceComponent* Storage = CurrentJob.StorageTarget->FindComponentByClass<URTSResourceComponent>();
	if (Storage)
	{
		int32 Stored = Storage->AddResource(CurrentJob.ResourceType, CurrentJob.ResourcesCarried);
		CurrentJob.ResourcesCarried -= Stored;

		UE_LOG(LogTemp, Log, TEXT("Stored %d %s"), Stored, *UEnum::GetValueAsString(CurrentJob.ResourceType));
	}

	// If couldn't store all, find another storage
	if (CurrentJob.ResourcesCarried > 0)
	{
		CurrentJob.StorageTarget = FindNearestStorage(CurrentJob.ResourceType);
		if (CurrentJob.StorageTarget)
		{
			MoveToStorage();
			return;
		}
	}

	CurrentJob.ResourcesCarried = 0;
}

ARTSCharacterBase* URTSJobComponent::GetOwningCharacter() const
{
	return Cast<ARTSCharacterBase>(GetOwner());
}

AActor* URTSJobComponent::FindNearestWorkplace(ERTSJobType JobType)
{
	// Get all actors with ResourceComponent that are resource nodes
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), FoundActors);

	AActor* NearestWorkplace = nullptr;
	float NearestDistance = WorkSearchRadius;
	FVector MyLocation = GetOwner()->GetActorLocation();

	for (AActor* Actor : FoundActors)
	{
		if (Actor == GetOwner())
		{
			continue;
		}

		URTSResourceComponent* ResourceComp = Actor->FindComponentByClass<URTSResourceComponent>();
		if (!ResourceComp || !ResourceComp->IsResourceNode() || ResourceComp->IsDepleted())
		{
			continue;
		}

		// Check if resource type matches job
		ERTSResourceType NodeType = ResourceComp->NodeResourceType;
		bool bMatches = false;

		switch (JobType)
		{
			case ERTSJobType::Mining:
				bMatches = (NodeType == ERTSResourceType::Iron || NodeType == ERTSResourceType::Copper || NodeType == ERTSResourceType::Stone);
				break;
			case ERTSJobType::Farming:
				bMatches = (NodeType == ERTSResourceType::Food);
				break;
			case ERTSJobType::Woodcutting:
				bMatches = (NodeType == ERTSResourceType::Wood);
				break;
			default:
				break;
		}

		if (!bMatches)
		{
			continue;
		}

		float Distance = FVector::Distance(MyLocation, Actor->GetActorLocation());
		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			NearestWorkplace = Actor;
		}
	}

	return NearestWorkplace;
}

AActor* URTSJobComponent::FindNearestStorage(ERTSResourceType ResourceType)
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), FoundActors);

	AActor* NearestStorage = nullptr;
	float NearestDistance = WorkSearchRadius;
	FVector MyLocation = GetOwner()->GetActorLocation();

	// Get our faction
	URTSFactionComponent* OurFaction = GetOwner()->FindComponentByClass<URTSFactionComponent>();
	int32 OurFactionID = OurFaction ? OurFaction->GetFactionID() : 0;

	for (AActor* Actor : FoundActors)
	{
		if (Actor == GetOwner())
		{
			continue;
		}

		URTSResourceComponent* ResourceComp = Actor->FindComponentByClass<URTSResourceComponent>();
		if (!ResourceComp || ResourceComp->IsResourceNode())
		{
			continue; // Skip resource nodes, we want storage
		}

		// Check faction
		URTSFactionComponent* ActorFaction = Actor->FindComponentByClass<URTSFactionComponent>();
		if (ActorFaction && ActorFaction->GetFactionID() != OurFactionID)
		{
			continue; // Not our faction's storage
		}

		// Check if has space for this resource
		if (ResourceComp->GetAvailableSpace(ResourceType) <= 0)
		{
			continue;
		}

		float Distance = FVector::Distance(MyLocation, Actor->GetActorLocation());
		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			NearestStorage = Actor;
		}
	}

	return NearestStorage;
}

bool URTSJobComponent::IsAtLocation(AActor* Target, float AcceptanceRadius) const
{
	if (!Target)
	{
		return false;
	}

	float Distance = FVector::Distance(GetOwner()->GetActorLocation(), Target->GetActorLocation());
	return Distance <= AcceptanceRadius;
}

