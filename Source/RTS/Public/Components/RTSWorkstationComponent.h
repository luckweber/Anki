// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Buildings/RTSBuildingTypes.h"
#include "Jobs/RTSJobTypes.h"
#include "RTSWorkstationComponent.generated.h"

class ARTSCharacterBase;
class URTSResourceComponent;

/**
 * FRTSRecipe
 * 
 * Defines a crafting recipe.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSRecipe
{
	GENERATED_BODY()

	FRTSRecipe()
		: RecipeID(NAME_None)
		, OutputType(ERTSResourceType::None)
		, OutputAmount(1)
		, CraftTime(10.0f)
		, RequiredSkill(NAME_None)
		, MinSkillLevel(0)
		, SkillXPReward(5.0f)
	{
	}

	/** Unique recipe identifier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe")
	FName RecipeID;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe")
	FText DisplayName;

	/** Input resources required */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe")
	TArray<FRTSResourceCost> Inputs;

	/** Output resource type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe")
	ERTSResourceType OutputType;

	/** Output amount */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe", meta = (ClampMin = "1"))
	int32 OutputAmount;

	/** Time to craft (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe", meta = (ClampMin = "0.1"))
	float CraftTime;

	/** Skill required for this recipe */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe")
	FName RequiredSkill;

	/** Minimum skill level required */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe", meta = (ClampMin = "0", ClampMax = "100"))
	int32 MinSkillLevel;

	/** XP reward for completing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recipe", meta = (ClampMin = "0"))
	float SkillXPReward;
};

/**
 * FRTSCraftingQueue
 * 
 * Item in the crafting queue.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSCraftingQueue
{
	GENERATED_BODY()

	/** Recipe being crafted */
	UPROPERTY(BlueprintReadWrite, Category = "Crafting")
	FRTSRecipe Recipe;

	/** Number of times to craft */
	UPROPERTY(BlueprintReadWrite, Category = "Crafting")
	int32 Quantity = 1;

	/** Current progress (0-1) */
	UPROPERTY(BlueprintReadOnly, Category = "Crafting")
	float Progress = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCraftingStarted, FName, RecipeID, int32, Quantity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnCraftingProgress, FName, RecipeID, float, Progress, int32, Remaining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnCraftingCompleted, FName, RecipeID, ERTSResourceType, OutputType, int32, OutputAmount);

/**
 * URTSWorkstationComponent
 * 
 * Component that allows a building to produce items.
 * Characters can work at this station to craft items.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSWorkstationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSWorkstationComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// RECIPES
	// ============================================

	/** Get available recipes */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	TArray<FRTSRecipe> GetAvailableRecipes() const { return AvailableRecipes; }

	/** Can craft recipe? */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	bool CanCraftRecipe(FName RecipeID) const;

	/** Check if has inputs for recipe */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	bool HasInputsForRecipe(FName RecipeID) const;

	/** Get recipe by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	FRTSRecipe GetRecipe(FName RecipeID) const;

	// ============================================
	// CRAFTING QUEUE
	// ============================================

	/** Add recipe to crafting queue */
	UFUNCTION(BlueprintCallable, Category = "RTS|Workstation")
	bool QueueRecipe(FName RecipeID, int32 Quantity = 1);

	/** Remove from queue */
	UFUNCTION(BlueprintCallable, Category = "RTS|Workstation")
	void RemoveFromQueue(int32 QueueIndex);

	/** Clear entire queue */
	UFUNCTION(BlueprintCallable, Category = "RTS|Workstation")
	void ClearQueue();

	/** Get current queue */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	TArray<FRTSCraftingQueue> GetQueue() const { return CraftingQueue; }

	/** Is currently crafting? */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	bool IsCrafting() const { return CraftingQueue.Num() > 0 && bHasWorker; }

	/** Get current crafting progress */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	float GetCurrentProgress() const;

	// ============================================
	// WORKERS
	// ============================================

	/** Assign a worker to this station */
	UFUNCTION(BlueprintCallable, Category = "RTS|Workstation")
	bool AssignWorker(ARTSCharacterBase* Worker);

	/** Remove worker from station */
	UFUNCTION(BlueprintCallable, Category = "RTS|Workstation")
	void RemoveWorker(ARTSCharacterBase* Worker);

	/** Get assigned workers */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	TArray<ARTSCharacterBase*> GetWorkers() const { return AssignedWorkers; }

	/** Get number of workers */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	int32 GetWorkerCount() const { return AssignedWorkers.Num(); }

	/** Max workers allowed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation", meta = (ClampMin = "1"))
	int32 MaxWorkers = 1;

	// ============================================
	// STORAGE
	// ============================================

	/** Get input storage (for raw materials) */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	URTSResourceComponent* GetInputStorage() const { return InputStorage; }

	/** Get output storage (for crafted items) */
	UFUNCTION(BlueprintPure, Category = "RTS|Workstation")
	URTSResourceComponent* GetOutputStorage() const { return OutputStorage; }

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Workstation")
	FOnCraftingStarted OnCraftingStarted;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Workstation")
	FOnCraftingProgress OnCraftingProgress;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Workstation")
	FOnCraftingCompleted OnCraftingCompleted;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Job type for this workstation */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation")
	ERTSJobType WorkstationType = ERTSJobType::Crafting;

	/** Recipes available at this workstation */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation")
	TArray<FRTSRecipe> AvailableRecipes;

	/** Auto-craft when materials available? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation")
	bool bAutoCraft = false;

	/** Recipe to auto-craft */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation", meta = (EditCondition = "bAutoCraft"))
	FName AutoCraftRecipeID;

	/** Work speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Workstation", meta = (ClampMin = "0.1"))
	float WorkSpeedMultiplier = 1.0f;

protected:
	/** Process crafting queue */
	void ProcessCrafting(float DeltaTime);

	/** Consume inputs for recipe */
	bool ConsumeInputs(const FRTSRecipe& Recipe);

	/** Produce outputs for recipe */
	void ProduceOutput(const FRTSRecipe& Recipe);

	/** Complete current craft */
	void CompleteCraft();

private:
	/** Crafting queue */
	UPROPERTY(Replicated)
	TArray<FRTSCraftingQueue> CraftingQueue;

	/** Assigned workers */
	UPROPERTY()
	TArray<ARTSCharacterBase*> AssignedWorkers;

	/** Input storage component */
	UPROPERTY()
	URTSResourceComponent* InputStorage;

	/** Output storage component */
	UPROPERTY()
	URTSResourceComponent* OutputStorage;

	/** Has at least one worker present */
	bool bHasWorker = false;
};

