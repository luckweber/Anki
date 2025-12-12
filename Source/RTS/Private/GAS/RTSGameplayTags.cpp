// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS/RTSGameplayTags.h"
#include "GameplayTagsManager.h"

FRTSGameplayTags FRTSGameplayTags::GameplayTags;

void FRTSGameplayTags::InitializeNativeTags()
{
	UGameplayTagsManager& Manager = UGameplayTagsManager::Get();

	// ============================================
	// ABILITY TAGS
	// ============================================

	GameplayTags.Ability_Active = Manager.AddNativeGameplayTag(
		FName("Ability.Active"),
		FString("Tag applied when any ability is active"));

	GameplayTags.Ability_Attack_Melee = Manager.AddNativeGameplayTag(
		FName("Ability.Attack.Melee"),
		FString("Melee attack ability"));

	GameplayTags.Ability_Attack_Melee_Light = Manager.AddNativeGameplayTag(
		FName("Ability.Attack.Melee.Light"),
		FString("Light melee attack - fast, low damage"));

	GameplayTags.Ability_Attack_Melee_Heavy = Manager.AddNativeGameplayTag(
		FName("Ability.Attack.Melee.Heavy"),
		FString("Heavy melee attack - slow, high damage"));

	GameplayTags.Ability_Attack_Ranged = Manager.AddNativeGameplayTag(
		FName("Ability.Attack.Ranged"),
		FString("Ranged attack ability"));

	GameplayTags.Ability_Attack_Ranged_Crossbow = Manager.AddNativeGameplayTag(
		FName("Ability.Attack.Ranged.Crossbow"),
		FString("Crossbow attack"));

	GameplayTags.Ability_Defense_Block = Manager.AddNativeGameplayTag(
		FName("Ability.Defense.Block"),
		FString("Block ability"));

	GameplayTags.Ability_Defense_Dodge = Manager.AddNativeGameplayTag(
		FName("Ability.Defense.Dodge"),
		FString("Dodge ability"));

	GameplayTags.Ability_Defense_Parry = Manager.AddNativeGameplayTag(
		FName("Ability.Defense.Parry"),
		FString("Parry ability"));

	GameplayTags.Ability_Movement_Sprint = Manager.AddNativeGameplayTag(
		FName("Ability.Movement.Sprint"),
		FString("Sprint ability"));

	GameplayTags.Ability_Movement_Roll = Manager.AddNativeGameplayTag(
		FName("Ability.Movement.Roll"),
		FString("Combat roll"));

	// ============================================
	// COOLDOWN TAGS
	// ============================================

	GameplayTags.Cooldown_Ability = Manager.AddNativeGameplayTag(
		FName("Cooldown.Ability"),
		FString("Generic ability cooldown"));

	GameplayTags.Cooldown_Attack = Manager.AddNativeGameplayTag(
		FName("Cooldown.Attack"),
		FString("Attack cooldown"));

	GameplayTags.Cooldown_Attack_Melee = Manager.AddNativeGameplayTag(
		FName("Cooldown.Attack.Melee"),
		FString("Melee attack cooldown"));

	GameplayTags.Cooldown_Block = Manager.AddNativeGameplayTag(
		FName("Cooldown.Block"),
		FString("Block cooldown"));

	GameplayTags.Cooldown_Dodge = Manager.AddNativeGameplayTag(
		FName("Cooldown.Dodge"),
		FString("Dodge cooldown"));

	// ============================================
	// DAMAGE TYPE TAGS
	// ============================================

	GameplayTags.Damage = Manager.AddNativeGameplayTag(
		FName("Damage"),
		FString("Generic damage"));

	GameplayTags.Damage_Type_Cut = Manager.AddNativeGameplayTag(
		FName("Damage.Type.Cut"),
		FString("Cutting/slashing damage"));

	GameplayTags.Damage_Type_Blunt = Manager.AddNativeGameplayTag(
		FName("Damage.Type.Blunt"),
		FString("Blunt/impact damage"));

	GameplayTags.Damage_Type_Pierce = Manager.AddNativeGameplayTag(
		FName("Damage.Type.Pierce"),
		FString("Piercing damage"));

	GameplayTags.Damage_Type_Fire = Manager.AddNativeGameplayTag(
		FName("Damage.Type.Fire"),
		FString("Fire/burn damage"));

	GameplayTags.Damage_Type_Poison = Manager.AddNativeGameplayTag(
		FName("Damage.Type.Poison"),
		FString("Poison damage"));

	// ============================================
	// BODY PART TAGS
	// ============================================

	GameplayTags.BodyPart = Manager.AddNativeGameplayTag(
		FName("BodyPart"),
		FString("Body part targeting"));

	GameplayTags.BodyPart_Head = Manager.AddNativeGameplayTag(
		FName("BodyPart.Head"),
		FString("Head hit"));

	GameplayTags.BodyPart_Chest = Manager.AddNativeGameplayTag(
		FName("BodyPart.Chest"),
		FString("Chest hit"));

	GameplayTags.BodyPart_Stomach = Manager.AddNativeGameplayTag(
		FName("BodyPart.Stomach"),
		FString("Stomach hit"));

	GameplayTags.BodyPart_Arm_Left = Manager.AddNativeGameplayTag(
		FName("BodyPart.Arm.Left"),
		FString("Left arm hit"));

	GameplayTags.BodyPart_Arm_Right = Manager.AddNativeGameplayTag(
		FName("BodyPart.Arm.Right"),
		FString("Right arm hit"));

	GameplayTags.BodyPart_Leg_Left = Manager.AddNativeGameplayTag(
		FName("BodyPart.Leg.Left"),
		FString("Left leg hit"));

	GameplayTags.BodyPart_Leg_Right = Manager.AddNativeGameplayTag(
		FName("BodyPart.Leg.Right"),
		FString("Right leg hit"));

	// ============================================
	// STATE TAGS
	// ============================================

	GameplayTags.State_Dead = Manager.AddNativeGameplayTag(
		FName("State.Dead"),
		FString("Character is dead"));

	GameplayTags.State_Dying = Manager.AddNativeGameplayTag(
		FName("State.Dying"),
		FString("Character is dying"));

	GameplayTags.State_Unconscious = Manager.AddNativeGameplayTag(
		FName("State.Unconscious"),
		FString("Character is KO"));

	GameplayTags.State_Stunned = Manager.AddNativeGameplayTag(
		FName("State.Stunned"),
		FString("Character is stunned"));

	GameplayTags.State_Bleeding = Manager.AddNativeGameplayTag(
		FName("State.Bleeding"),
		FString("Character is bleeding"));

	GameplayTags.State_Recovering = Manager.AddNativeGameplayTag(
		FName("State.Recovering"),
		FString("Character is recovering"));

	GameplayTags.State_Combat = Manager.AddNativeGameplayTag(
		FName("State.Combat"),
		FString("In combat"));

	GameplayTags.State_Combat_Attacking = Manager.AddNativeGameplayTag(
		FName("State.Combat.Attacking"),
		FString("Currently attacking"));

	GameplayTags.State_Combat_Blocking = Manager.AddNativeGameplayTag(
		FName("State.Combat.Blocking"),
		FString("Currently blocking"));

	GameplayTags.State_Combat_Dodging = Manager.AddNativeGameplayTag(
		FName("State.Combat.Dodging"),
		FString("Currently dodging"));

	GameplayTags.State_Movement_Sprinting = Manager.AddNativeGameplayTag(
		FName("State.Movement.Sprinting"),
		FString("Currently sprinting"));

	GameplayTags.State_Movement_Encumbered = Manager.AddNativeGameplayTag(
		FName("State.Movement.Encumbered"),
		FString("Carrying too much weight"));

	// ============================================
	// STATUS EFFECT TAGS
	// ============================================

	GameplayTags.Status_Buff = Manager.AddNativeGameplayTag(
		FName("Status.Buff"),
		FString("Positive status effect"));

	GameplayTags.Status_Buff_Strength = Manager.AddNativeGameplayTag(
		FName("Status.Buff.Strength"),
		FString("Strength buff"));

	GameplayTags.Status_Buff_Speed = Manager.AddNativeGameplayTag(
		FName("Status.Buff.Speed"),
		FString("Speed buff"));

	GameplayTags.Status_Debuff = Manager.AddNativeGameplayTag(
		FName("Status.Debuff"),
		FString("Negative status effect"));

	GameplayTags.Status_Debuff_Slow = Manager.AddNativeGameplayTag(
		FName("Status.Debuff.Slow"),
		FString("Movement slow"));

	GameplayTags.Status_Debuff_Weakness = Manager.AddNativeGameplayTag(
		FName("Status.Debuff.Weakness"),
		FString("Damage weakness"));

	GameplayTags.Status_Debuff_Bleed = Manager.AddNativeGameplayTag(
		FName("Status.Debuff.Bleed"),
		FString("Bleeding DoT"));

	GameplayTags.Status_Debuff_Poison = Manager.AddNativeGameplayTag(
		FName("Status.Debuff.Poison"),
		FString("Poison DoT"));

	// ============================================
	// DATA TAGS (SetByCaller)
	// ============================================

	GameplayTags.Data_Damage = Manager.AddNativeGameplayTag(
		FName("Data.Damage"),
		FString("Damage value for SetByCaller"));

	GameplayTags.Data_Damage_Base = Manager.AddNativeGameplayTag(
		FName("Data.Damage.Base"),
		FString("Base damage value"));

	GameplayTags.Data_Damage_Bonus = Manager.AddNativeGameplayTag(
		FName("Data.Damage.Bonus"),
		FString("Bonus damage value"));

	GameplayTags.Data_Healing = Manager.AddNativeGameplayTag(
		FName("Data.Healing"),
		FString("Healing value"));

	GameplayTags.Data_Duration = Manager.AddNativeGameplayTag(
		FName("Data.Duration"),
		FString("Effect duration"));

	GameplayTags.Data_Cooldown = Manager.AddNativeGameplayTag(
		FName("Data.Cooldown"),
		FString("Cooldown duration"));

	GameplayTags.Data_StaminaCost = Manager.AddNativeGameplayTag(
		FName("Data.StaminaCost"),
		FString("Stamina cost value"));

	// ============================================
	// EVENT TAGS
	// ============================================

	GameplayTags.Event_Damage = Manager.AddNativeGameplayTag(
		FName("Event.Damage"),
		FString("Damage event"));

	GameplayTags.Event_Death = Manager.AddNativeGameplayTag(
		FName("Event.Death"),
		FString("Death event"));

	GameplayTags.Event_Hit = Manager.AddNativeGameplayTag(
		FName("Event.Hit"),
		FString("Hit event"));

	GameplayTags.Event_Hit_Critical = Manager.AddNativeGameplayTag(
		FName("Event.Hit.Critical"),
		FString("Critical hit event"));

	GameplayTags.Event_Block = Manager.AddNativeGameplayTag(
		FName("Event.Block"),
		FString("Block event"));

	GameplayTags.Event_Dodge = Manager.AddNativeGameplayTag(
		FName("Event.Dodge"),
		FString("Dodge event"));

	GameplayTags.Event_Kill = Manager.AddNativeGameplayTag(
		FName("Event.Kill"),
		FString("Kill event"));

	// ============================================
	// INPUT TAGS
	// ============================================

	GameplayTags.Input_Attack = Manager.AddNativeGameplayTag(
		FName("Input.Attack"),
		FString("Attack input"));

	GameplayTags.Input_Attack_Light = Manager.AddNativeGameplayTag(
		FName("Input.Attack.Light"),
		FString("Light attack input"));

	GameplayTags.Input_Attack_Heavy = Manager.AddNativeGameplayTag(
		FName("Input.Attack.Heavy"),
		FString("Heavy attack input"));

	GameplayTags.Input_Block = Manager.AddNativeGameplayTag(
		FName("Input.Block"),
		FString("Block input"));

	GameplayTags.Input_Dodge = Manager.AddNativeGameplayTag(
		FName("Input.Dodge"),
		FString("Dodge input"));

	GameplayTags.Input_Sprint = Manager.AddNativeGameplayTag(
		FName("Input.Sprint"),
		FString("Sprint input"));

	GameplayTags.Input_Ability_1 = Manager.AddNativeGameplayTag(
		FName("Input.Ability.1"),
		FString("Ability slot 1"));

	GameplayTags.Input_Ability_2 = Manager.AddNativeGameplayTag(
		FName("Input.Ability.2"),
		FString("Ability slot 2"));

	GameplayTags.Input_Ability_3 = Manager.AddNativeGameplayTag(
		FName("Input.Ability.3"),
		FString("Ability slot 3"));

	GameplayTags.Input_Ability_4 = Manager.AddNativeGameplayTag(
		FName("Input.Ability.4"),
		FString("Ability slot 4"));

	// ============================================
	// GAMEPLAY CUE TAGS
	// ============================================

	GameplayTags.GameplayCue_Damage = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Damage"),
		FString("Damage visual/sound cue"));

	GameplayTags.GameplayCue_Damage_Hit = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Damage.Hit"),
		FString("Hit impact cue"));

	GameplayTags.GameplayCue_Damage_Critical = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Damage.Critical"),
		FString("Critical hit cue"));

	GameplayTags.GameplayCue_Block = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Block"),
		FString("Block cue"));

	GameplayTags.GameplayCue_Dodge = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Dodge"),
		FString("Dodge cue"));

	GameplayTags.GameplayCue_Death = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Death"),
		FString("Death cue"));

	GameplayTags.GameplayCue_Heal = Manager.AddNativeGameplayTag(
		FName("GameplayCue.Heal"),
		FString("Healing cue"));

	// ============================================
	// FACTION TAGS
	// ============================================

	GameplayTags.Faction = Manager.AddNativeGameplayTag(
		FName("Faction"),
		FString("Faction identifier"));

	GameplayTags.Faction_Player = Manager.AddNativeGameplayTag(
		FName("Faction.Player"),
		FString("Player faction"));

	GameplayTags.Faction_Bandits = Manager.AddNativeGameplayTag(
		FName("Faction.Bandits"),
		FString("Bandits faction"));

	GameplayTags.Faction_Traders = Manager.AddNativeGameplayTag(
		FName("Faction.Traders"),
		FString("Traders Guild faction"));

	GameplayTags.Faction_Wildlife = Manager.AddNativeGameplayTag(
		FName("Faction.Wildlife"),
		FString("Wildlife faction"));

	GameplayTags.Faction_Slavers = Manager.AddNativeGameplayTag(
		FName("Faction.Slavers"),
		FString("Slavers faction"));

	GameplayTags.Faction_HolyNation = Manager.AddNativeGameplayTag(
		FName("Faction.HolyNation"),
		FString("Holy Nation faction"));

	GameplayTags.Faction_Shek = Manager.AddNativeGameplayTag(
		FName("Faction.Shek"),
		FString("Shek Kingdom faction"));

	GameplayTags.Faction_Hivers = Manager.AddNativeGameplayTag(
		FName("Faction.Hivers"),
		FString("Hivers faction"));

	GameplayTags.Faction_Skeletons = Manager.AddNativeGameplayTag(
		FName("Faction.Skeletons"),
		FString("Skeletons faction"));

	// ============================================
	// BUILDING TAGS
	// ============================================

	GameplayTags.Building = Manager.AddNativeGameplayTag(
		FName("Building"),
		FString("Building identifier"));

	GameplayTags.Building_Production = Manager.AddNativeGameplayTag(
		FName("Building.Production"),
		FString("Production building"));

	GameplayTags.Building_Production_Farm = Manager.AddNativeGameplayTag(
		FName("Building.Production.Farm"),
		FString("Farm building"));

	GameplayTags.Building_Production_Mine = Manager.AddNativeGameplayTag(
		FName("Building.Production.Mine"),
		FString("Mining building"));

	GameplayTags.Building_Production_Workshop = Manager.AddNativeGameplayTag(
		FName("Building.Production.Workshop"),
		FString("Workshop/crafting building"));

	GameplayTags.Building_Storage = Manager.AddNativeGameplayTag(
		FName("Building.Storage"),
		FString("Storage building"));

	GameplayTags.Building_Defense = Manager.AddNativeGameplayTag(
		FName("Building.Defense"),
		FString("Defensive building"));

	GameplayTags.Building_Defense_Wall = Manager.AddNativeGameplayTag(
		FName("Building.Defense.Wall"),
		FString("Wall structure"));

	GameplayTags.Building_Defense_Tower = Manager.AddNativeGameplayTag(
		FName("Building.Defense.Tower"),
		FString("Defense tower"));

	GameplayTags.Building_Utility = Manager.AddNativeGameplayTag(
		FName("Building.Utility"),
		FString("Utility building"));

	GameplayTags.Building_Utility_Generator = Manager.AddNativeGameplayTag(
		FName("Building.Utility.Generator"),
		FString("Power generator"));

	GameplayTags.Building_Utility_Research = Manager.AddNativeGameplayTag(
		FName("Building.Utility.Research"),
		FString("Research building"));

	// ============================================
	// RESOURCE TAGS
	// ============================================

	GameplayTags.Resource = Manager.AddNativeGameplayTag(
		FName("Resource"),
		FString("Resource identifier"));

	GameplayTags.Resource_Iron = Manager.AddNativeGameplayTag(
		FName("Resource.Iron"),
		FString("Iron resource"));

	GameplayTags.Resource_Copper = Manager.AddNativeGameplayTag(
		FName("Resource.Copper"),
		FString("Copper resource"));

	GameplayTags.Resource_Stone = Manager.AddNativeGameplayTag(
		FName("Resource.Stone"),
		FString("Stone resource"));

	GameplayTags.Resource_Wood = Manager.AddNativeGameplayTag(
		FName("Resource.Wood"),
		FString("Wood resource"));

	GameplayTags.Resource_Food = Manager.AddNativeGameplayTag(
		FName("Resource.Food"),
		FString("Food resource"));

	GameplayTags.Resource_Water = Manager.AddNativeGameplayTag(
		FName("Resource.Water"),
		FString("Water resource"));

	GameplayTags.Resource_Fuel = Manager.AddNativeGameplayTag(
		FName("Resource.Fuel"),
		FString("Fuel resource"));

	GameplayTags.Resource_BuildingMaterials = Manager.AddNativeGameplayTag(
		FName("Resource.BuildingMaterials"),
		FString("Building materials resource"));

	GameplayTags.Resource_Currency = Manager.AddNativeGameplayTag(
		FName("Resource.Currency"),
		FString("Currency (Cats)"));
}

