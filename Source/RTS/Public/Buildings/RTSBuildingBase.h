// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RTSBuildingTypes.h"
#include "RTSBuildingBase.generated.h"

class URTSFactionComponent;
class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingStateChanged, ERTSBuildingState, OldState, ERTSBuildingState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingHealthChanged, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuildingConstructionProgress, float, Progress);

/**
 * ARTSBuildingBase
 * 
 * Base class for all buildings in the RTS game.
 * Handles construction, health, and faction ownership.
 */
UCLASS()
class RTS_API ARTSBuildingBase : public AActor
{
	GENERATED_BODY()

public:
	ARTSBuildingBase();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// CONSTRUCTION
	// ============================================

	/** Start construction of this building */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void StartConstruction();

	/** Add construction progress (0-1 progress per call based on worker contribution) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void AddConstructionProgress(float Progress);

	/** Cancel construction and destroy */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void CancelConstruction();

	/** Is construction complete? */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	bool IsConstructionComplete() const { return BuildingState == ERTSBuildingState::Operational; }

	/** Get construction progress (0-1) */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	float GetConstructionProgress() const { return ConstructionProgress; }

	// ============================================
	// HEALTH
	// ============================================

	/** Apply damage to building */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void ApplyDamage(float Damage, AActor* DamageCauser);

	/** Repair building */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void Repair(float RepairAmount);

	/** Get current health */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	float GetCurrentHealth() const { return CurrentHealth; }

	/** Get max health */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	float GetMaxHealth() const { return BuildingData.MaxHealth; }

	/** Get health percentage */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	float GetHealthPercent() const;

	// ============================================
	// STATE
	// ============================================

	/** Get current building state */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	ERTSBuildingState GetBuildingState() const { return BuildingState; }

	/** Set building state */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void SetBuildingState(ERTSBuildingState NewState);

	/** Is building operational? */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	bool IsOperational() const { return BuildingState == ERTSBuildingState::Operational; }

	/** Is building destroyed? */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	bool IsDestroyed() const { return BuildingState == ERTSBuildingState::Destroyed; }

	// ============================================
	// PLACEMENT
	// ============================================

	/** Check if placement is valid at current location */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	bool IsPlacementValid() const;

	/** Set as blueprint/preview mode */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void SetBlueprintMode(bool bEnable);

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingStateChanged OnStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingConstructionProgress OnConstructionProgress;

	// ============================================
	// COMPONENTS
	// ============================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BuildingMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* PlacementBounds;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	URTSFactionComponent* FactionComponent;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Building data/definition */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building")
	FRTSBuildingData BuildingData;

	/** Materials for different states */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building|Visual")
	UMaterialInterface* BlueprintMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building|Visual")
	UMaterialInterface* ConstructionMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building|Visual")
	UMaterialInterface* OperationalMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building|Visual")
	UMaterialInterface* DamagedMaterial;

protected:
	/** Handle building completion */
	virtual void OnConstructionComplete();

	/** Handle building destruction */
	virtual void OnBuildingDestroyed();

	/** Update visual state based on current state */
	virtual void UpdateVisuals();

private:
	/** Current building state */
	UPROPERTY(ReplicatedUsing = OnRep_BuildingState)
	ERTSBuildingState BuildingState;

	/** Current health */
	UPROPERTY(Replicated)
	float CurrentHealth;

	/** Construction progress (0-1) */
	UPROPERTY(Replicated)
	float ConstructionProgress;

	/** Is in blueprint/preview mode */
	bool bIsBlueprintMode;

	UFUNCTION()
	void OnRep_BuildingState();
};

