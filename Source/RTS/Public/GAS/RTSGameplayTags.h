// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 * FRTSGameplayTags
 * 
 * Native Gameplay Tags for the RTS project.
 * Access via FRTSGameplayTags::Get()
 * 
 * Using native tags instead of data table tags provides:
 * - Compile-time safety
 * - Better autocomplete
 * - No typos in tag names
 */
struct RTS_API FRTSGameplayTags
{
public:
	static const FRTSGameplayTags& Get() { return GameplayTags; }
	static void InitializeNativeTags();

	// ============================================
	// ABILITY TAGS
	// ============================================

	/** Tag applied when any ability is active */
	FGameplayTag Ability_Active;

	/** Melee attack abilities */
	FGameplayTag Ability_Attack_Melee;
	FGameplayTag Ability_Attack_Melee_Light;
	FGameplayTag Ability_Attack_Melee_Heavy;

	/** Ranged attack abilities */
	FGameplayTag Ability_Attack_Ranged;
	FGameplayTag Ability_Attack_Ranged_Crossbow;

	/** Defensive abilities */
	FGameplayTag Ability_Defense_Block;
	FGameplayTag Ability_Defense_Dodge;
	FGameplayTag Ability_Defense_Parry;

	/** Movement abilities */
	FGameplayTag Ability_Movement_Sprint;
	FGameplayTag Ability_Movement_Roll;

	// ============================================
	// COOLDOWN TAGS
	// ============================================

	FGameplayTag Cooldown_Ability;
	FGameplayTag Cooldown_Attack;
	FGameplayTag Cooldown_Attack_Melee;
	FGameplayTag Cooldown_Block;
	FGameplayTag Cooldown_Dodge;

	// ============================================
	// DAMAGE TYPE TAGS
	// ============================================

	FGameplayTag Damage;
	FGameplayTag Damage_Type_Cut;
	FGameplayTag Damage_Type_Blunt;
	FGameplayTag Damage_Type_Pierce;
	FGameplayTag Damage_Type_Fire;
	FGameplayTag Damage_Type_Poison;

	// ============================================
	// BODY PART TAGS (for locational damage)
	// ============================================

	FGameplayTag BodyPart;
	FGameplayTag BodyPart_Head;
	FGameplayTag BodyPart_Chest;
	FGameplayTag BodyPart_Stomach;
	FGameplayTag BodyPart_Arm_Left;
	FGameplayTag BodyPart_Arm_Right;
	FGameplayTag BodyPart_Leg_Left;
	FGameplayTag BodyPart_Leg_Right;

	// ============================================
	// STATE TAGS
	// ============================================

	FGameplayTag State_Dead;
	FGameplayTag State_Dying;
	FGameplayTag State_Unconscious;
	FGameplayTag State_Stunned;
	FGameplayTag State_Bleeding;
	FGameplayTag State_Recovering;

	/** Combat states */
	FGameplayTag State_Combat;
	FGameplayTag State_Combat_Attacking;
	FGameplayTag State_Combat_Blocking;
	FGameplayTag State_Combat_Dodging;

	/** Movement states */
	FGameplayTag State_Movement_Sprinting;
	FGameplayTag State_Movement_Encumbered;

	// ============================================
	// STATUS EFFECT TAGS
	// ============================================

	FGameplayTag Status_Buff;
	FGameplayTag Status_Buff_Strength;
	FGameplayTag Status_Buff_Speed;

	FGameplayTag Status_Debuff;
	FGameplayTag Status_Debuff_Slow;
	FGameplayTag Status_Debuff_Weakness;
	FGameplayTag Status_Debuff_Bleed;
	FGameplayTag Status_Debuff_Poison;

	// ============================================
	// DATA TAGS (for SetByCaller)
	// ============================================

	FGameplayTag Data_Damage;
	FGameplayTag Data_Damage_Base;
	FGameplayTag Data_Damage_Bonus;
	FGameplayTag Data_Healing;
	FGameplayTag Data_Duration;
	FGameplayTag Data_Cooldown;
	FGameplayTag Data_StaminaCost;

	// ============================================
	// EVENT TAGS
	// ============================================

	FGameplayTag Event_Damage;
	FGameplayTag Event_Death;
	FGameplayTag Event_Hit;
	FGameplayTag Event_Hit_Critical;
	FGameplayTag Event_Block;
	FGameplayTag Event_Dodge;
	FGameplayTag Event_Kill;

	// ============================================
	// INPUT TAGS (for ability activation)
	// ============================================

	FGameplayTag Input_Attack;
	FGameplayTag Input_Attack_Light;
	FGameplayTag Input_Attack_Heavy;
	FGameplayTag Input_Block;
	FGameplayTag Input_Dodge;
	FGameplayTag Input_Sprint;
	FGameplayTag Input_Ability_1;
	FGameplayTag Input_Ability_2;
	FGameplayTag Input_Ability_3;
	FGameplayTag Input_Ability_4;

	// ============================================
	// GAMEPLAY CUE TAGS
	// ============================================

	FGameplayTag GameplayCue_Damage;
	FGameplayTag GameplayCue_Damage_Hit;
	FGameplayTag GameplayCue_Damage_Critical;
	FGameplayTag GameplayCue_Block;
	FGameplayTag GameplayCue_Dodge;
	FGameplayTag GameplayCue_Death;
	FGameplayTag GameplayCue_Heal;

	// ============================================
	// FACTION TAGS
	// ============================================

	FGameplayTag Faction;
	FGameplayTag Faction_Player;
	FGameplayTag Faction_Bandits;
	FGameplayTag Faction_Traders;
	FGameplayTag Faction_Wildlife;
	FGameplayTag Faction_Slavers;
	FGameplayTag Faction_HolyNation;
	FGameplayTag Faction_Shek;
	FGameplayTag Faction_Hivers;
	FGameplayTag Faction_Skeletons;

	// ============================================
	// BUILDING TAGS
	// ============================================

	FGameplayTag Building;
	FGameplayTag Building_Production;
	FGameplayTag Building_Production_Farm;
	FGameplayTag Building_Production_Mine;
	FGameplayTag Building_Production_Workshop;
	FGameplayTag Building_Storage;
	FGameplayTag Building_Defense;
	FGameplayTag Building_Defense_Wall;
	FGameplayTag Building_Defense_Tower;
	FGameplayTag Building_Utility;
	FGameplayTag Building_Utility_Generator;
	FGameplayTag Building_Utility_Research;

	// ============================================
	// RESOURCE TAGS
	// ============================================

	FGameplayTag Resource;
	FGameplayTag Resource_Iron;
	FGameplayTag Resource_Copper;
	FGameplayTag Resource_Stone;
	FGameplayTag Resource_Wood;
	FGameplayTag Resource_Food;
	FGameplayTag Resource_Water;
	FGameplayTag Resource_Fuel;
	FGameplayTag Resource_BuildingMaterials;
	FGameplayTag Resource_Currency;

private:
	static FRTSGameplayTags GameplayTags;
};

