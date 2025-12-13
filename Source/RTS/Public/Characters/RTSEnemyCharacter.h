// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/RTSCharacterBase.h"
#include "RTSEnemyCharacter.generated.h"

/**
 * ARTSEnemyCharacter
 * 
 * Enemy/NPC character controlled by AI.
 * In Kenshi, these are bandits, wildlife, hostile factions, etc.
 * Uses RTSAIController for autonomous behavior.
 */
UCLASS()
class RTS_API ARTSEnemyCharacter : public ARTSCharacterBase
{
	GENERATED_BODY()

public:
	ARTSEnemyCharacter();

	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	/** Is this character hostile to players? */
	UFUNCTION(BlueprintPure, Category = "RTS|Enemy")
	bool IsHostile() const { return bIsHostile; }

	/** Set hostility status */
	UFUNCTION(BlueprintCallable, Category = "RTS|Enemy")
	void SetHostile(bool bHostile);

	/** Get AI Controller */
	UFUNCTION(BlueprintPure, Category = "RTS|Enemy")
	class ARTSAIController* GetRTSAIController() const;

	/** Should this character auto-aggro on sight? */
	UFUNCTION(BlueprintPure, Category = "RTS|Enemy")
	bool ShouldAutoAggro() const { return bAutoAggro; }

protected:
	/** Is this character hostile to players? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Enemy")
	bool bIsHostile = true;

	/** Should auto-aggro when seeing player units? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Enemy")
	bool bAutoAggro = true;

	/** AI Controller class to use */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Enemy")
	TSubclassOf<class ARTSAIController> RTSAIControllerClass;
};

