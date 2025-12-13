// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/Abilities/GA_MeleeAttack.h"
#include "GAS/RTSAbilitySystemComponent.h"
#include "GAS/RTSAttributeSet.h"
#include "GAS/RTSGameplayTags.h"
#include "Characters/RTSCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include "TimerManager.h"

UGA_MeleeAttack::UGA_MeleeAttack()
{
	// Ability defaults
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	
	// Network settings
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	
	// Can be cancelled
	bRetriggerInstancedAbility = false;

	// Note: Cooldowns are typically handled via GameplayEffects with cooldown tags
	// rather than directly on the ability. If you need cooldown functionality,
	// create a GameplayEffect that applies the cooldown tag.
}

bool UGA_MeleeAttack::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags,
	OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// Check if we have enough stamina
	const URTSAttributeSet* Attributes = GetRTSAttributeSet();
	if (Attributes)
	{
		// Need at least 10 stamina to attack (configurable via effect)
		if (Attributes->GetStamina() < 10.0f)
		{
			return false;
		}
	}

	return true;
}

void UGA_MeleeAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// Apply stamina cost
	if (StaminaCostEffect)
	{
		ApplyEffectToOwner(StaminaCostEffect);
	}

	// Play attack animation if available
	ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	float AttackDuration = 0.5f; // Default duration

	if (AttackMontage && Character)
	{
		if (UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance())
		{
			AttackDuration = AnimInstance->Montage_Play(AttackMontage);
		}
	}

	// Set timer to perform attack (synced with animation)
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			DamageTimerHandle,
			this,
			&UGA_MeleeAttack::PerformAttack,
			DamageDelay,
			false
		);

		// Set timer to end ability
		World->GetTimerManager().SetTimer(
			EndTimerHandle,
			this,
			&UGA_MeleeAttack::OnAttackEnd,
			AttackDuration,
			false
		);
	}
}

void UGA_MeleeAttack::PerformAttack()
{
	// Find targets in range
	TArray<AActor*> Targets = FindTargetsInRange();

	// Apply damage to each valid target
	for (AActor* Target : Targets)
	{
		if (Target && IsTargetInAttackAngle(Target))
		{
			ApplyDamageToTarget(Target);
		}
	}
}

TArray<AActor*> UGA_MeleeAttack::FindTargetsInRange() const
{
	TArray<AActor*> OutTargets;
	
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor)
	{
		return OutTargets;
	}

	// Get attack origin
	FVector Origin = AvatarActor->GetActorLocation();
	FVector Forward = AvatarActor->GetActorForwardVector();
	FVector End = Origin + (Forward * AttackRange);

	// Object types to check
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

	// Actors to ignore
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(AvatarActor);

	// Perform sphere trace
	TArray<FHitResult> HitResults;
	bool bHit = UKismetSystemLibrary::SphereTraceMultiForObjects(
		GetWorld(),
		Origin,
		End,
		AttackRadius,
		ObjectTypes,
		false,
		IgnoreActors,
		EDrawDebugTrace::None, // Change to ForDuration for debugging
		HitResults,
		true
	);

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			if (AActor* HitActor = Hit.GetActor())
			{
				// Check if it's a valid target (has ability system)
				if (IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(HitActor))
				{
					OutTargets.AddUnique(HitActor);
				}
			}
		}
	}

	return OutTargets;
}

bool UGA_MeleeAttack::IsTargetInAttackAngle(AActor* Target) const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor || !Target)
	{
		return false;
	}

	FVector ToTarget = (Target->GetActorLocation() - AvatarActor->GetActorLocation()).GetSafeNormal();
	FVector Forward = AvatarActor->GetActorForwardVector();

	float DotProduct = FVector::DotProduct(Forward, ToTarget);
	float AngleRadians = FMath::Acos(DotProduct);
	float AngleDegrees = FMath::RadiansToDegrees(AngleRadians);

	return AngleDegrees <= (AttackAngle * 0.5f);
}

void UGA_MeleeAttack::ApplyDamageToTarget(AActor* Target)
{
	if (!Target || !DamageEffect)
	{
		return;
	}

	// Get source ability system
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);

	if (!SourceASC || !TargetASC)
	{
		return;
	}

	// Calculate final damage
	float FinalDamage = BaseDamage;
	
	// Add melee damage attribute bonus
	const URTSAttributeSet* Attributes = GetRTSAttributeSet();
	if (Attributes)
	{
		FinalDamage += Attributes->GetMeleeDamage();
	}

	// Create and apply damage effect
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffect, 1.0f, ContextHandle);
	if (SpecHandle.IsValid())
	{
		// Set damage value via SetByCaller
		SpecHandle.Data.Get()->SetSetByCallerMagnitude(
			FRTSGameplayTags::Get().Data_Damage,
			FinalDamage
		);

		SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
	}
}

void UGA_MeleeAttack::OnAttackEnd()
{
	// Clear timers
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(DamageTimerHandle);
		World->GetTimerManager().ClearTimer(EndTimerHandle);
	}

	// End the ability
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

