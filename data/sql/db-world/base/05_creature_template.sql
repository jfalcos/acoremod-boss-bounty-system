-- =====================================================
-- Boss Bounty System - Unique NPCs (Defensive - Only existing columns)
-- =====================================================

-- Delete existing entries
DELETE FROM `creature_template` WHERE `entry` IN (99002, 99003);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (99002, 99003);

-- Create Bounty Chronicler NPC (Bounty Board)
INSERT INTO `creature_template` (
    `entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
    `speed_walk`, `speed_run`, `scale`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`,
    `type`, `type_flags`, `HoverHeight`, `HealthModifier`, `ManaModifier`,
    `RacialLeader`, `RegenHealth`, `mechanic_immune_mask`, `spell_school_immune_mask`,
    `flags_extra`, `ScriptName`
) VALUES (
    99002,                          -- entry
    'Bounty Chronicler',            -- name (unique, lore-friendly)
    'View Active Bounties',         -- subname
    80,                             -- minlevel
    80,                             -- maxlevel
    35,                             -- faction (Friendly)
    1,                              -- npcflag (Gossip)
    1.0,                            -- speed_walk
    1.14286,                        -- speed_run
    1.0,                            -- scale
    0,                              -- rank (normal)
    1,                              -- unit_class (warrior)
    2 | 32768 | 512,               -- unit_flags (NON_ATTACKABLE | IMMUNE_TO_PC | IMMUNE_TO_NPC)
    2048,                           -- unit_flags2 (ALLOW_ENEMY_INTERACT)
    7,                              -- type (Humanoid)
    4096,                           -- type_flags (INTERACT_WHILE_DEAD)
    1,                              -- HoverHeight
    1,                              -- HealthModifier
    1,                              -- ManaModifier
    0,                              -- RacialLeader
    1,                              -- RegenHealth
    0,                              -- mechanic_immune_mask
    0,                              -- spell_school_immune_mask
    2,                              -- flags_extra (CIVILIAN NPC)
    'npc_bounty_board'              -- ScriptName
);

-- Create Bounty Quartermaster NPC (Vendor)
INSERT INTO `creature_template` (
    `entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
    `speed_walk`, `speed_run`, `scale`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`,
    `type`, `type_flags`, `HoverHeight`, `HealthModifier`, `ManaModifier`,
    `RacialLeader`, `RegenHealth`, `mechanic_immune_mask`, `spell_school_immune_mask`,
    `flags_extra`, `ScriptName`
) VALUES (
    99003,                          -- entry
    'Bounty Quartermaster',         -- name
    'Exotic Rewards Trader',        -- subname
    80,                             -- minlevel
    80,                             -- maxlevel
    35,                             -- faction (Friendly)
    1,                              -- npcflag (Gossip)
    1.0,                            -- speed_walk
    1.14286,                        -- speed_run
    1.0,                            -- scale
    0,                              -- rank (normal)
    1,                              -- unit_class (warrior)
    2 | 32768 | 512,               -- unit_flags (NON_ATTACKABLE | IMMUNE_TO_PC | IMMUNE_TO_NPC)
    2048,                           -- unit_flags2 (ALLOW_ENEMY_INTERACT)
    7,                              -- type (Humanoid)
    4096,                           -- type_flags (INTERACT_WHILE_DEAD)
    1,                              -- HoverHeight
    1,                              -- HealthModifier
    1,                              -- ManaModifier
    0,                              -- RacialLeader
    1,                              -- RegenHealth
    0,                              -- mechanic_immune_mask
    0,                              -- spell_school_immune_mask
    2,                              -- flags_extra (CIVILIAN NPC)
    'npc_bounty_vendor'             -- ScriptName
);

-- Add Herald model for Bounty Chronicler (looks official/scholarly)
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`)
VALUES (99002, 0, 15994, 1.0, 100);

-- Add Armored vendor model for Bounty Quartermaster (looks like elite trader)
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`)
VALUES (99003, 0, 28139, 1.0, 100);
  
  
-- =====================================================
-- Boss Bounty System - Bounty Board NPC
-- =====================================================
-- Creates an NPC that displays active bounties via gossip
-- Players can view daily/weekly bounties and their details
-- =====================================================

-- Delete existing Bounty Board NPC
DELETE FROM `creature_template` WHERE `entry` = 99002;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99002;

-- Create Bounty Board NPC
INSERT INTO `creature_template` (
    `entry`,
    `difficulty_entry_1`,
    `difficulty_entry_2`,
    `difficulty_entry_3`,
    `KillCredit1`,
    `KillCredit2`,
    `modelid1`,
    `modelid2`,
    `modelid3`,
    `modelid4`,
    `name`,
    `subname`,
    `IconName`,
    `gossip_menu_id`,
    `minlevel`,
    `maxlevel`,
    `exp`,
    `faction`,
    `npcflag`,
    `speed_walk`,
    `speed_run`,
    `scale`,
    `rank`,
    `dmgschool`,
    `BaseAttackTime`,
    `RangeAttackTime`,
    `BaseVariance`,
    `RangeVariance`,
    `unit_class`,
    `unit_flags`,
    `unit_flags2`,
    `dynamicflags`,
    `family`,
    `trainer_type`,
    `trainer_spell`,
    `trainer_class`,
    `trainer_race`,
    `type`,
    `type_flags`,
    `lootid`,
    `pickpocketloot`,
    `skinloot`,
    `resistance1`,
    `resistance2`,
    `resistance3`,
    `resistance4`,
    `resistance5`,
    `resistance6`,
    `spell1`,
    `spell2`,
    `spell3`,
    `spell4`,
    `spell5`,
    `spell6`,
    `spell7`,
    `spell8`,
    `PetSpellDataId`,
    `VehicleId`,
    `mingold`,
    `maxgold`,
    `AIName`,
    `MovementType`,
    `InhabitType`,
    `HoverHeight`,
    `HealthModifier`,
    `ManaModifier`,
    `ArmorModifier`,
    `DamageModifier`,
    `ExperienceModifier`,
    `RacialLeader`,
    `movementId`,
    `RegenHealth`,
    `mechanic_immune_mask`,
    `flags_extra`,
    `ScriptName`,
    `VerifiedBuild`
) VALUES (
    99002,                          -- entry
    0, 0, 0,                       -- difficulty entries
    0, 0,                          -- kill credits
    28213, 0, 0, 0,                -- modelid (Human Male Town Guard model)
    'Bounty Board Master',         -- name
    'Bounty Information',          -- subname
    '',                            -- IconName
    0,                             -- gossip_menu_id
    80,                            -- minlevel
    80,                            -- maxlevel
    2,                             -- exp (WOTLK)
    35,                            -- faction (Friendly)
    1,                             -- npcflag (UNIT_NPC_FLAG_GOSSIP = 1)
    1.0,                           -- speed_walk
    1.14286,                       -- speed_run
    1.0,                           -- scale
    0,                             -- rank (normal)
    0,                             -- dmgschool
    2000,                          -- BaseAttackTime
    2000,                          -- RangeAttackTime
    1, 1,                          -- Variance
    1,                             -- unit_class (warrior)
    2,                             -- unit_flags (UNIT_FLAG_NON_ATTACKABLE)
    2048,                          -- unit_flags2
    0,                             -- dynamicflags
    0,                             -- family
    0,                             -- trainer_type
    0,                             -- trainer_spell
    0,                             -- trainer_class
    0,                             -- trainer_race
    7,                             -- type (humanoid)
    0,                             -- type_flags
    0, 0, 0,                       -- loot ids
    0, 0, 0, 0, 0, 0,             -- resistances
    0, 0, 0, 0, 0, 0, 0, 0,       -- spells
    0,                             -- PetSpellDataId
    0,                             -- VehicleId
    0, 0,                          -- gold
    '',                            -- AIName (uses default)
    0,                             -- MovementType (idle)
    3,                             -- InhabitType (ground + air)
    1,                             -- HoverHeight
    1,                             -- HealthModifier
    1,                             -- ManaModifier
    1,                             -- ArmorModifier
    1,                             -- DamageModifier
    1,                             -- ExperienceModifier
    0,                             -- RacialLeader
    0,                             -- movementId
    1,                             -- RegenHealth
    0,                             -- mechanic_immune_mask
    2,                             -- flags_extra (CREATURE_FLAG_EXTRA_CIVILIAN = 2)
    'npc_bounty_board',            -- ScriptName
    12340                          -- VerifiedBuild
);

-- Add model for Bounty Board NPC (Human Guard model 28213)
INSERT INTO `creature_template_model` (CreatureID, Idx, CreatureDisplayID, DisplayScale, Probability) VALUES
(99002, 0, 28213, 1.0, 1.0);

-- =====================================================
-- Spawning the NPC
-- =====================================================
-- Use in-game command to spawn wherever you want:
--   .npc add 99002
--
-- The NPC will be created at your current location

-- =====================================================
-- Notes:
-- - NPC Entry: 99002 (custom range, safe from conflicts)
-- - Script Name: npc_bounty_board (links to BountyBoardScript.cpp)
-- - Model: 28213 (Human Guard, can be changed to any model ID)
-- - Faction: 35 (Friendly to all)
-- - Default spawn: Stormwind Trade District
-- - Add more spawns as needed for other cities/locations
-- =====================================================
  
  
-- =====================================================
-- Boss Bounty System - Bounty Token Vendor NPC
-- =====================================================
-- Creates a vendor NPC that sells rewards for Bounty Tokens
-- Players can purchase gear, consumables, and materials
-- =====================================================

-- Delete existing Bounty Vendor NPC
DELETE FROM `creature_template` WHERE `entry` = 99003;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99003;

-- Create Bounty Vendor NPC
INSERT INTO `creature_template` (
    `entry`,
    `difficulty_entry_1`,
    `difficulty_entry_2`,
    `difficulty_entry_3`,
    `KillCredit1`,
    `KillCredit2`,
    `modelid1`,
    `modelid2`,
    `modelid3`,
    `modelid4`,
    `name`,
    `subname`,
    `IconName`,
    `gossip_menu_id`,
    `minlevel`,
    `maxlevel`,
    `exp`,
    `faction`,
    `npcflag`,
    `speed_walk`,
    `speed_run`,
    `scale`,
    `rank`,
    `dmgschool`,
    `BaseAttackTime`,
    `RangeAttackTime`,
    `BaseVariance`,
    `RangeVariance`,
    `unit_class`,
    `unit_flags`,
    `unit_flags2`,
    `dynamicflags`,
    `family`,
    `trainer_type`,
    `trainer_spell`,
    `trainer_class`,
    `trainer_race`,
    `type`,
    `type_flags`,
    `lootid`,
    `pickpocketloot`,
    `skinloot`,
    `resistance1`,
    `resistance2`,
    `resistance3`,
    `resistance4`,
    `resistance5`,
    `resistance6`,
    `spell1`,
    `spell2`,
    `spell3`,
    `spell4`,
    `spell5`,
    `spell6`,
    `spell7`,
    `spell8`,
    `PetSpellDataId`,
    `VehicleId`,
    `mingold`,
    `maxgold`,
    `AIName`,
    `MovementType`,
    `InhabitType`,
    `HoverHeight`,
    `HealthModifier`,
    `ManaModifier`,
    `ArmorModifier`,
    `DamageModifier`,
    `ExperienceModifier`,
    `RacialLeader`,
    `movementId`,
    `RegenHealth`,
    `mechanic_immune_mask`,
    `flags_extra`,
    `ScriptName`,
    `VerifiedBuild`
) VALUES (
    99003,                          -- entry
    0, 0, 0,                       -- difficulty entries
    0, 0,                          -- kill credits
    3627, 0, 0, 0,                 -- modelid (Human Male Merchant model)
    'Bounty Token Vendor',         -- name
    'Bounty Rewards',              -- subname
    'Buy',                         -- IconName (shows bag icon)
    0,                             -- gossip_menu_id
    80,                            -- minlevel
    80,                            -- maxlevel
    2,                             -- exp (WOTLK)
    35,                            -- faction (Friendly)
    128,                           -- npcflag (UNIT_NPC_FLAG_VENDOR = 128)
    1.0,                           -- speed_walk
    1.14286,                       -- speed_run
    1.0,                           -- scale
    0,                             -- rank (normal)
    0,                             -- dmgschool
    2000,                          -- BaseAttackTime
    2000,                          -- RangeAttackTime
    1, 1,                          -- Variance
    1,                             -- unit_class (warrior)
    2,                             -- unit_flags (UNIT_FLAG_NON_ATTACKABLE)
    2048,                          -- unit_flags2
    0,                             -- dynamicflags
    0,                             -- family
    0,                             -- trainer_type
    0,                             -- trainer_spell
    0,                             -- trainer_class
    0,                             -- trainer_race
    7,                             -- type (humanoid)
    0,                             -- type_flags
    0, 0, 0,                       -- loot ids
    0, 0, 0, 0, 0, 0,             -- resistances
    0, 0, 0, 0, 0, 0, 0, 0,       -- spells
    0,                             -- PetSpellDataId
    0,                             -- VehicleId
    0, 0,                          -- gold
    '',                            -- AIName (uses default)
    0,                             -- MovementType (idle)
    3,                             -- InhabitType (ground + air)
    1,                             -- HoverHeight
    1,                             -- HealthModifier
    1,                             -- ManaModifier
    1,                             -- ArmorModifier
    1,                             -- DamageModifier
    1,                             -- ExperienceModifier
    0,                             -- RacialLeader
    0,                             -- movementId
    1,                             -- RegenHealth
    0,                             -- mechanic_immune_mask
    2,                             -- flags_extra (CREATURE_FLAG_EXTRA_CIVILIAN = 2)
    'npc_bounty_vendor',           -- ScriptName
    12340                          -- VerifiedBuild
);

-- Add model for Bounty Vendor NPC (Human Merchant model 3627)
INSERT INTO `creature_template_model` (CreatureID, Idx, CreatureDisplayID, DisplayScale, Probability) VALUES
(99003, 0, 3627, 1.0, 1.0);

-- =====================================================
-- Spawning the NPC
-- =====================================================
-- Use in-game command to spawn wherever you want:
--   .npc add 99003
--
-- The NPC will be created at your current location

-- =====================================================
-- Notes:
-- - NPC Entry: 99003 (custom range, safe from conflicts)
-- - Script Name: npc_bounty_vendor (links to BountyVendorScript.cpp)
-- - Model: 3627 (Human Merchant, can be changed to any model ID)
-- - Faction: 35 (Friendly to all)
-- - Default spawn: Stormwind Trade District (next to Bounty Board)
-- - Vendor inventory defined in bounty_vendor_items.sql
-- =====================================================
