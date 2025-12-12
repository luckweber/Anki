// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSWorkstationComponent.h"
#include "Characters/RTSCharacterBase.h"
#include "Components/RTSResourceComponent.h"
#include "Net/UnrealNetwork.h"

URTSWorkstationComponent::URTSWorkstationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void URTSWorkstationComponent::BeginPlay()
{
	Super::BeginPlay();

	// Try to find storage components on owner
	InputStorage = GetOwner()->FindComponentByClass<URTSResourceComponent>();
	OutputStorage = InputStorage; // Same storage by default, can be different

	// If auto-craft enabled and has recipe, queue it
	if (bAutoCraft && !AutoCraftRecipeID.IsNone())
	{
		QueueRecipe(AutoCraftRecipeID, 999); // Large number for continuous crafting
	}
}

void URTSWorkstationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// Update worker presence
	bHasWorker = AssignedWorkers.Num() > 0;

	// Clean up null workers
	AssignedWorkers.RemoveAll([](ARTSCharacterBase* Worker) {
		return Worker == nullptr;
	});

	// Process crafting
	if (IsCrafting())
	{
		ProcessCrafting(DeltaTime);
	}
}

void URTSWorkstationComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(URTSWorkstationComponent, CraftingQueue);
}

// ============================================
// RECIPES
// ============================================

bool URTSWorkstationComponent::CanCraftRecipe(FName RecipeID) const
{
	FRTSRecipe Recipe = GetRecipe(RecipeID);
	if (Recipe.RecipeID.IsNone())
	{
		return false;
	}

	return HasInputsForRecipe(RecipeID);
}

bool URTSWorkstationComponent::HasInputsForRecipe(FName RecipeID) const
{
	if (!InputStorage)
	{
		return false;
	}

	FRTSRecipe Recipe = GetRecipe(RecipeID);
	if (Recipe.RecipeID.IsNone())
	{
		return false;
	}

	for (const FRTSResourceCost& Input : Recipe.Inputs)
	{
		if (!InputStorage->HasResource(Input.ResourceType, Input.Amount))
		{
			return false;
		}
	}

	return true;
}

FRTSRecipe URTSWorkstationComponent::GetRecipe(FName RecipeID) const
{
	for (const FRTSRecipe& Recipe : AvailableRecipes)
	{
		if (Recipe.RecipeID == RecipeID)
		{
			return Recipe;
		}
	}
	return FRTSRecipe();
}

// ============================================
// CRAFTING QUEUE
// ============================================

bool URTSWorkstationComponent::QueueRecipe(FName RecipeID, int32 Quantity)
{
	FRTSRecipe Recipe = GetRecipe(RecipeID);
	if (Recipe.RecipeID.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("Recipe not found: %s"), *RecipeID.ToString());
		return false;
	}

	FRTSCraftingQueue QueueItem;
	QueueItem.Recipe = Recipe;
	QueueItem.Quantity = FMath::Max(1, Quantity);
	QueueItem.Progress = 0.0f;

	CraftingQueue.Add(QueueItem);
	OnCraftingStarted.Broadcast(RecipeID, Quantity);

	return true;
}

void URTSWorkstationComponent::RemoveFromQueue(int32 QueueIndex)
{
	if (CraftingQueue.IsValidIndex(QueueIndex))
	{
		CraftingQueue.RemoveAt(QueueIndex);
	}
}

void URTSWorkstationComponent::ClearQueue()
{
	CraftingQueue.Empty();
}

float URTSWorkstationComponent::GetCurrentProgress() const
{
	if (CraftingQueue.Num() > 0)
	{
		return CraftingQueue[0].Progress;
	}
	return 0.0f;
}

// ============================================
// WORKERS
// ============================================

bool URTSWorkstationComponent::AssignWorker(ARTSCharacterBase* Worker)
{
	if (!Worker)
	{
		return false;
	}

	if (AssignedWorkers.Num() >= MaxWorkers)
	{
		return false;
	}

	if (!AssignedWorkers.Contains(Worker))
	{
		AssignedWorkers.Add(Worker);
		bHasWorker = true;
		return true;
	}

	return false;
}

void URTSWorkstationComponent::RemoveWorker(ARTSCharacterBase* Worker)
{
	AssignedWorkers.Remove(Worker);
	bHasWorker = AssignedWorkers.Num() > 0;
}

// ============================================
// INTERNAL
// ============================================

void URTSWorkstationComponent::ProcessCrafting(float DeltaTime)
{
	if (CraftingQueue.Num() == 0)
	{
		return;
	}

	FRTSCraftingQueue& Current = CraftingQueue[0];

	// Check if we need to consume inputs (at start)
	if (Current.Progress == 0.0f)
	{
		if (!ConsumeInputs(Current.Recipe))
		{
			// Can't start - no materials
			// If auto-craft, wait for materials
			if (!bAutoCraft)
			{
				// Remove from queue if not auto-craft
				CraftingQueue.RemoveAt(0);
			}
			return;
		}
	}

	// Calculate work speed based on workers
	float WorkerBonus = 1.0f + (AssignedWorkers.Num() - 1) * 0.5f; // +50% per extra worker
	float WorkSpeed = WorkSpeedMultiplier * WorkerBonus;

	// Progress crafting
	float ProgressPerSecond = 1.0f / Current.Recipe.CraftTime;
	Current.Progress += DeltaTime * ProgressPerSecond * WorkSpeed;

	OnCraftingProgress.Broadcast(Current.Recipe.RecipeID, Current.Progress, Current.Quantity);

	// Complete?
	if (Current.Progress >= 1.0f)
	{
		CompleteCraft();
	}
}

bool URTSWorkstationComponent::ConsumeInputs(const FRTSRecipe& Recipe)
{
	if (!InputStorage)
	{
		return false;
	}

	// Check if we have all inputs
	for (const FRTSResourceCost& Input : Recipe.Inputs)
	{
		if (!InputStorage->HasResource(Input.ResourceType, Input.Amount))
		{
			return false;
		}
	}

	// Consume inputs
	for (const FRTSResourceCost& Input : Recipe.Inputs)
	{
		InputStorage->RemoveResource(Input.ResourceType, Input.Amount);
	}

	return true;
}

void URTSWorkstationComponent::ProduceOutput(const FRTSRecipe& Recipe)
{
	if (!OutputStorage)
	{
		return;
	}

	int32 Added = OutputStorage->AddResource(Recipe.OutputType, Recipe.OutputAmount);
	
	if (Added < Recipe.OutputAmount)
	{
		// Storage full - could spawn dropped items
		UE_LOG(LogTemp, Warning, TEXT("Output storage full, lost %d items"), Recipe.OutputAmount - Added);
	}
}

void URTSWorkstationComponent::CompleteCraft()
{
	if (CraftingQueue.Num() == 0)
	{
		return;
	}

	FRTSCraftingQueue& Current = CraftingQueue[0];

	// Produce output
	ProduceOutput(Current.Recipe);
	OnCraftingCompleted.Broadcast(Current.Recipe.RecipeID, Current.Recipe.OutputType, Current.Recipe.OutputAmount);

	// Decrement quantity
	Current.Quantity--;
	Current.Progress = 0.0f;

	// Remove if done
	if (Current.Quantity <= 0)
	{
		CraftingQueue.RemoveAt(0);
	}

	// If auto-craft, re-queue
	if (bAutoCraft && CraftingQueue.Num() == 0 && !AutoCraftRecipeID.IsNone())
	{
		QueueRecipe(AutoCraftRecipeID, 999);
	}
}

