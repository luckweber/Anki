// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GAS/RTSGameplayEffectContext.h"
#include "RTSBodyPartComponent.generated.h"

class UGameplayEffect;

/**
 * FRTSBodyPartData
 * 
 * Data for a single body part (Kenshi-style health system).
 */
USTRUCT(BlueprintType)
struct FRTSBodyPartData
{
	GENERATED_BODY()

	FRTSBodyPartData()
		: BodyPart(ERTSBodyPart::None)
		, CurrentHealth(100.0f)
		, MaxHealth(100.0f)
		, BleedRate(0.0f)
		, DamageMultiplier(1.0f)
		, bIsDestroyed(false)
		, bIsBleeding(false)
	{
	}

	/** Which body part this is */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	ERTSBodyPart BodyPart;

	/** Current health of this body part */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	float CurrentHealth;

	/** Maximum health of this body part */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	float MaxHealth;

	/** Current bleed rate (HP lost per second) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	float BleedRate;

	/** Damage multiplier for this body part (head = 2x, chest = 1x, limbs = 0.5x) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BodyPart")
	float DamageMultiplier;

	/** Is this body part destroyed/severed? */
	UPROPERTY(BlueprintReadOnly, Category = "BodyPart")
	bool bIsDestroyed;

	/** Is this body part currently bleeding? */
	UPROPERTY(BlueprintReadOnly, Category = "BodyPart")
	bool bIsBleeding;

	/** Get health as percentage (0-1) */
	float GetHealthPercent() const 
	{ 
		return MaxHealth > 0 ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f; 
	}

	/** Is this body part critical (below 25%)? */
	bool IsCritical() const { return GetHealthPercent() < 0.25f; }

	/** Is this body part badly hurt (below 50%)? */
	bool IsBadlyHurt() const { return GetHealthPercent() < 0.50f; }
};

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnBodyPartDamaged, ERTSBodyPart, BodyPart, float, Damage, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBodyPartHealed, ERTSBodyPart, BodyPart, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBodyPartDestroyed, ERTSBodyPart, BodyPart);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterKnockedOut, ERTSBodyPart, CausingPart);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCharacterRecovered);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBleedingChanged, ERTSBodyPart, BodyPart, bool, bIsBleeding);

/**
 * URTSBodyPartComponent
 * 
 * Manages body part health system (Kenshi-style).
 * 
 * Body Parts and Effects:
 * - Head: KO when critical, death if destroyed
 * - Chest: Main HP pool, death when depleted
 * - Stomach: Affects hunger/healing rate
 * - Arms: Affects combat effectiveness
 * - Legs: Affects movement speed
 * 
 * Features:
 * - Individual HP per body part
 * - Bleeding system (damage over time)
 * - KO/Recovery system
 * - Limb destruction
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSBodyPartComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSBodyPartComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// DAMAGE & HEALING
	// ============================================

	/** Apply damage to a specific body part */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	float ApplyDamageToBodyPart(ERTSBodyPart BodyPart, float Damage, ERTSDamageType DamageType, AActor* DamageCauser);

	/** Apply damage to a random body part (weighted by exposure) */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	float ApplyDamageRandom(float Damage, ERTSDamageType DamageType, AActor* DamageCauser);

	/** Heal a specific body part */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	void HealBodyPart(ERTSBodyPart BodyPart, float HealAmount);

	/** Heal all body parts */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	void HealAllBodyParts(float HealAmount);

	/** Apply bandage to stop bleeding on a body part */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	void ApplyBandage(ERTSBodyPart BodyPart);

	// ============================================
	// STATE QUERIES
	// ============================================

	/** Get data for a specific body part */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	FRTSBodyPartData GetBodyPartData(ERTSBodyPart BodyPart) const;

	/** Get health percentage of a body part */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	float GetBodyPartHealthPercent(ERTSBodyPart BodyPart) const;

	/** Is the character knocked out? */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	bool IsKnockedOut() const { return bIsKnockedOut; }

	/** Is the character dead? */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	bool IsDead() const { return bIsDead; }

	/** Is any body part bleeding? */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	bool IsAnyPartBleeding() const;

	/** Get total bleed rate (HP/sec lost) */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	float GetTotalBleedRate() const;

	/** Get movement speed penalty from leg damage (0-1, 1 = no penalty) */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	float GetMovementPenalty() const;

	/** Get combat effectiveness penalty from arm damage (0-1, 1 = no penalty) */
	UFUNCTION(BlueprintPure, Category = "RTS|BodyPart")
	float GetCombatPenalty() const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnBodyPartDamaged OnBodyPartDamaged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnBodyPartHealed OnBodyPartHealed;

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnBodyPartDestroyed OnBodyPartDestroyed;

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnCharacterKnockedOut OnKnockedOut;

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnCharacterRecovered OnRecovered;

	UPROPERTY(BlueprintAssignable, Category = "RTS|BodyPart")
	FOnBleedingChanged OnBleedingChanged;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Base max health for all body parts */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	float BaseBodyPartHealth = 100.0f;

	/** Bleed rate per point of cut damage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	float BleedRatePerCutDamage = 0.1f;

	/** Time to recover from KO (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	float KORecoveryTime = 30.0f;

	/** Natural healing rate when not bleeding (HP/sec) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	float NaturalHealingRate = 0.5f;

	/** GameplayEffect to apply when bleeding */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	TSubclassOf<UGameplayEffect> BleedingEffect;

	/** GameplayEffect to apply when KO'd */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|Config")
	TSubclassOf<UGameplayEffect> KOEffect;

	// ============================================
	// SKELETAL MESH MAPPING
	// ============================================

	/** Map bone names to body parts for hit detection (fallback method) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|SkeletalMesh")
	TMap<FName, ERTSBodyPart> BoneToBodyPartMap;

	/** Map body parts to their skeletal mesh components (modular approach) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|BodyPart|SkeletalMesh")
	TMap<ERTSBodyPart, class USkeletalMeshComponent*> BodyPartMeshComponents;

	/** Get body part from bone name (for hit detection) */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	ERTSBodyPart GetBodyPartFromBoneName(FName BoneName) const;

	/** Get body part from hit location (uses skeletal mesh if available) */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	ERTSBodyPart GetBodyPartFromHitLocation(const FVector& HitLocation, const FVector& HitDirection) const;

	/** Get skeletal mesh component for a specific body part */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	class USkeletalMeshComponent* GetBodyPartMeshComponent(ERTSBodyPart BodyPart) const;

	/** Set skeletal mesh component for a body part (modular approach) */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	void SetBodyPartMeshComponent(ERTSBodyPart BodyPart, class USkeletalMeshComponent* MeshComponent);

	/** Hide/show a body part mesh (when destroyed or damaged) */
	UFUNCTION(BlueprintCallable, Category = "RTS|BodyPart")
	void SetBodyPartMeshVisibility(ERTSBodyPart BodyPart, bool bVisible);

protected:
	/** Initialize body parts with default values */
	void InitializeBodyParts();

	/** Initialize bone to body part mapping with default values */
	void InitializeBoneMapping();

	/** Process bleeding damage over time */
	void ProcessBleeding(float DeltaTime);

	/** Process KO recovery */
	void ProcessKORecovery(float DeltaTime);

	/** Process natural healing */
	void ProcessNaturalHealing(float DeltaTime);

	/** Check for KO conditions */
	void CheckKOConditions(ERTSBodyPart DamagedPart);

	/** Check for death conditions */
	void CheckDeathConditions(ERTSBodyPart DamagedPart);

	/** Start bleeding on a body part */
	void StartBleeding(ERTSBodyPart BodyPart, float BleedRate);

	/** Stop bleeding on a body part */
	void StopBleeding(ERTSBodyPart BodyPart);

	/** Get body part index in array */
	int32 GetBodyPartIndex(ERTSBodyPart BodyPart) const;

	/** Get skeletal mesh component from owner (main mesh) */
	class USkeletalMeshComponent* GetSkeletalMeshComponent() const;

	/** Setup Leader Pose Component for modular body parts */
	void SetupLeaderPoseComponents();

	/** Handle character death */
	void HandleDeath(ERTSBodyPart CausingPart);

	/** Handle character KO */
	void HandleKnockOut(ERTSBodyPart CausingPart);

	/** Handle character recovery from KO */
	void HandleRecovery();

private:
	/** All body part data */
	UPROPERTY(Replicated)
	TArray<FRTSBodyPartData> BodyParts;

	/** Is character knocked out? */
	UPROPERTY(Replicated)
	bool bIsKnockedOut = false;

	/** Is character dead? */
	UPROPERTY(Replicated)
	bool bIsDead = false;

	/** Time spent in KO state */
	float KOTimer = 0.0f;

	/** Random weights for body part targeting */
	static const TMap<ERTSBodyPart, float> BodyPartTargetWeights;
};

