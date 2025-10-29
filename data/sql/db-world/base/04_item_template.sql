-- =====================================================
-- Boss Bounty System - Bounty Token Currency Item (Simplified)
-- =====================================================

DELETE FROM `item_template` WHERE `entry` = 99001;

INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`, `flagsCustom`
) VALUES (
    99001,                              -- entry
    15,                                 -- class (Miscellaneous)
    0,                                  -- subclass
    'Bounty Token',                     -- name
    51306,                              -- displayid (Emblem icon)
    4,                                  -- Quality (Epic)
    1,                                  -- Flags (Soulbound)
    1,                                  -- BuyCount
    0,                                  -- BuyPrice
    0,                                  -- SellPrice
    0,                                  -- InventoryType
    -1,                                 -- AllowableClass (all)
    -1,                                 -- AllowableRace (all)
    1,                                  -- ItemLevel
    1,                                  -- RequiredLevel
    0,                                  -- maxcount (unlimited)
    200,                                -- stackable
    1,                                  -- bonding (BoP)
    'Currency earned from defeating bounty bosses.', -- description
    0                                   -- flagsCustom
);
  
  
-- =====================================================
-- Boss Bounty System - Unique Bounty Items
-- =====================================================
-- Based on PRD sections 3.2 and 3.3
-- All items use existing client models with new stats/names
-- UPDATED 2025-10-28: Fixed display IDs, sheath/Material, spell IDs

-- Delete existing entries
DELETE FROM `item_template` WHERE `entry` BETWEEN 99004 AND 99018;

-- =====================================================
-- BOUNTY WEAPONS (99004-99007)
-- =====================================================

-- 99004: Bounty: Flamebound Executioner (2H Mace, Sulfuras model)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `dmg_min1`, `dmg_max1`, `dmg_type1`, `delay`,
    `ammo_type`, `RangedModRange`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99004,                              -- entry
    2,                                  -- class (Weapon)
    5,                                  -- subclass (Two-Hand Mace)
    'Bounty: Flamebound Executioner',  -- name
    29698,                              -- displayid (Sulfuras, Hand of Ragnaros)
    4,                                  -- Quality (Epic)
    0,                                  -- Flags
    1,                                  -- BuyCount
    0,                                  -- BuyPrice (not vendorable)
    500000,                             -- SellPrice (50 gold)
    17,                                 -- InventoryType (2H weapon)
    -1,                                 -- AllowableClass (all)
    -1,                                 -- AllowableRace (all)
    264,                                -- ItemLevel (ICC level)
    80,                                 -- RequiredLevel
    1,                                  -- maxcount
    1,                                  -- stackable
    1,                                  -- bonding (BoP)
    'Chance on hit to deal fire damage. Drops from fire-themed bounty bosses.',
    7,                                  -- stat_type1 (Stamina)
    120,                                -- stat_value1
    4,                                  -- stat_type2 (Strength)
    140,                                -- stat_value2
    520,                                -- dmg_min1
    780,                                -- dmg_max1
    0,                                  -- dmg_type1 (Physical)
    3600,                               -- delay (3.6 speed)
    0,                                  -- ammo_type
    0,                                  -- RangedModRange
    1,                                  -- sheath (standard weapon sheathing)
    1,                                  -- Material (metal)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    145,                                -- MaxDurability (2H weapon value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99005: Bounty: Frostbite Cleaver (2H Axe)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `dmg_min1`, `dmg_max1`, `dmg_type1`, `delay`,
    `ammo_type`, `RangedModRange`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99005,
    2,                                  -- class (Weapon)
    1,                                  -- subclass (Two-Hand Axe)
    'Bounty: Frostbite Cleaver',       -- name
    65153,                              -- displayid (Shadowmourne)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    17,                                 -- InventoryType (2H weapon)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Attacks slow target by 20% for 5 sec. Drops from frost-themed bounty bosses.',
    7,                                  -- Stamina
    120,
    4,                                  -- Strength
    140,
    490,                                -- dmg_min1
    740,                                -- dmg_max1
    0,
    3400,                               -- delay (3.4 speed)
    0,
    0,
    1,                                  -- sheath
    1,                                  -- Material (metal)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    145,                                -- MaxDurability (2H weapon value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99006: Bounty: Shadow's Whisper (Dagger)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `dmg_min1`, `dmg_max1`, `dmg_type1`, `delay`,
    `ammo_type`, `RangedModRange`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99006,
    2,                                  -- class (Weapon)
    15,                                 -- subclass (Dagger)
    'Bounty: Shadow''s Whisper',       -- name (escaped apostrophe)
    55906,                              -- displayid (Last Laugh)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    13,                                 -- InventoryType (1H weapon)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Increases stealth detection and movement speed in stealth. Drops from shadow bosses.',
    3,                                  -- stat_type1 (Agility)
    140,
    38,                                 -- stat_type2 (Attack Power)
    280,
    250,                                -- dmg_min1
    465,                                -- dmg_max1
    0,
    1800,                               -- delay (1.8 speed)
    0,
    0,
    1,                                  -- sheath
    1,                                  -- Material (metal)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    75,                                 -- MaxDurability (Dagger value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99007: Bounty: Lightbringer's Wrath (1H Mace, healer weapon)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `dmg_min1`, `dmg_max1`, `dmg_type1`, `delay`,
    `ammo_type`, `RangedModRange`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99007,
    2,                                  -- class (Weapon)
    4,                                  -- subclass (Mace)
    'Bounty: Lightbringer''s Wrath',   -- name
    57250,                              -- displayid (Torch of Holy Fire)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    13,                                 -- InventoryType (1H weapon)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Healing spells have chance to grant HoT. Drops from undead bounty bosses.',
    5,                                  -- stat_type1 (Intellect)
    140,
    45,                                 -- stat_type2 (Spell Power)
    320,
    180,                                -- dmg_min1
    335,                                -- dmg_max1
    0,
    2000,                               -- delay (2.0 speed)
    0,
    0,
    1,                                  -- sheath
    1,                                  -- Material (metal)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    105,                                -- MaxDurability (1H Mace value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- =====================================================
-- BOUNTY ARMOR (99008-99009)
-- =====================================================

-- 99008: Bounty: Dragonheart Chestguard (Plate Chest)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `armor`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99008,
    4,                                  -- class (Armor)
    4,                                  -- subclass (Plate)
    'Bounty: Dragonheart Chestguard',  -- name
    59207,                              -- displayid (Lifeforge Breastplate)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    5,                                  -- InventoryType (Chest)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    '+Fire resistance. Chance when hit to breathe fire. Drops from dragon bounty bosses.',
    7,                                  -- stat_type1 (Stamina)
    180,
    4,                                  -- stat_type2 (Strength)
    140,
    2850,                               -- armor value
    0,                                  -- sheath (armor doesn't sheath)
    5,                                  -- Material (plate)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    165,                                -- MaxDurability (Plate Chest value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99009: Bounty: Voidwalker's Mantle (Cloth Shoulders)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`,
    `armor`, `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99009,
    4,                                  -- class (Armor)
    1,                                  -- subclass (Cloth)
    'Bounty: Voidwalker''s Mantle',    -- name
    61862,                              -- displayid (Soot-Covered Mantle)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    3,                                  -- InventoryType (Shoulders)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Shadow spells cost 5% less mana. Drops from void/old god bounty bosses.',
    5,                                  -- stat_type1 (Intellect)
    140,
    45,                                 -- stat_type2 (Spell Power)
    280,
    420,                                -- armor value
    0,                                  -- sheath (armor doesn't sheath)
    7,                                  -- Material (cloth)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    70,                                 -- MaxDurability (Cloth Shoulders value)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- =====================================================
-- BOUNTY TRINKETS (99010-99011)
-- =====================================================

-- 99010: Bounty Token of the Enraged (Haste Trinket)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`,
    `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
    `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
    `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99010,
    4,                                  -- class (Armor)
    0,                                  -- subclass (Miscellaneous)
    'Bounty Token of the Enraged',     -- name
    64247,                              -- displayid (Phylactery of the Nameless Lich)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    12,                                 -- InventoryType (Trinket)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Use: Gain 20% haste for 20 seconds (2 min CD). Drops from bosses with Enraged modifier.',
    36,                                 -- stat_type1 (Haste)
    140,
    75490,                              -- spellid_1 (Glowing Twilight Scale - haste buff)
    0,                                  -- spelltrigger_1 (use on click)
    0,                                  -- spellcharges_1 (not consumed)
    120000,                             -- spellcooldown_1 (2 min cooldown)
    1141,                               -- spellcategory_1 (trinket category)
    15000,                              -- spellcategorycooldown_1 (15 sec shared trinket CD)
    0,                                  -- sheath
    -1,                                 -- Material (no material for trinkets)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (trinkets don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99011: Bounty Mark of the Fortified (Tank Trinket)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `stat_type1`, `stat_value1`,
    `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
    `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
    `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99011,
    4,                                  -- class (Armor)
    0,                                  -- subclass (Miscellaneous)
    'Bounty Mark of the Fortified',    -- name
    64264,                              -- displayid (Corroded Skeleton Key)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    500000,
    12,                                 -- InventoryType (Trinket)
    -1,
    -1,
    264,
    80,
    1,
    1,
    1,
    'Use: Gain damage shield (2 min CD). Drops from bosses with Fortified modifier.',
    7,                                  -- stat_type1 (Stamina)
    180,
    67694,                              -- spellid_1 (Glyph of Indomitability - absorb shield)
    0,                                  -- spelltrigger_1 (use on click)
    0,                                  -- spellcharges_1 (not consumed)
    120000,                             -- spellcooldown_1 (2 min cooldown)
    0,                                  -- spellcategory_1 (no category)
    -1,                                 -- spellcategorycooldown_1 (no category CD)
    0,                                  -- sheath
    -1,                                 -- Material (no material for trinkets)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (trinkets don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- =====================================================
-- BOUNTY CONSUMABLES (99012-99014)
-- =====================================================

-- 99012: Bounty Hunter's Flask (Stack of 5)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
    `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99012,
    0,                                  -- class (Consumable)
    3,                                  -- subclass (Flask)
    'Bounty Hunter''s Flask',          -- name
    57028,                              -- displayid (Flask of the North)
    4,                                  -- Quality (Epic)
    0,
    5,                                  -- BuyCount (sold in stacks of 5)
    0,
    50000,
    0,                                  -- InventoryType
    -1,
    -1,
    80,
    1,
    0,                                  -- maxcount (unlimited)
    20,                                 -- stackable
    0,                                  -- bonding (not bound)
    '+100 all stats for 2 hours, persists through death. Purchase from vendor: 10 tokens.',
    53755,                              -- spellid_1 (Flask of the Frost Wyrm)
    0,                                  -- spelltrigger_1 (use on click)
    -1,                                 -- spellcharges_1 (consumed on use)
    0,                                  -- spellcooldown_1 (no item cooldown)
    79,                                 -- spellcategory_1 (flask category)
    3000,                               -- spellcategorycooldown_1 (3 sec shared flask CD)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (consumables don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99013: Emergency Bounty Scroll (3 charges)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
    `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99013,
    0,                                  -- class (Consumable)
    0,                                  -- subclass (Generic)
    'Emergency Bounty Scroll',         -- name
    1301,                               -- displayid (Bethor's Scroll)
    3,                                  -- Quality (Rare)
    0,
    1,
    0,
    50000,
    0,
    -1,
    -1,
    70,
    1,
    0,
    20,
    0,
    'Teleport group to entrance of last bounty boss killed. Purchase: 15 tokens.',
    8690,                               -- spellid_1 (Hearthstone teleport)
    0,                                  -- spelltrigger_1 (use on click)
    -1,                                 -- spellcharges_1 (consumed on use)
    1000,                               -- spellcooldown_1 (1 sec cast time)
    0,                                  -- spellcategory_1 (no category)
    -1,                                 -- spellcategorycooldown_1 (no category CD)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (consumables don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99014: Bounty Power Elixir (1 use)
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
    `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99014,
    0,                                  -- class (Consumable)
    1,                                  -- subclass (Potion/Elixir)
    'Bounty Power Elixir',             -- name
    54994,                              -- displayid (Endless Healing Potion)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    100000,
    0,
    -1,
    -1,
    80,
    1,
    0,
    20,
    0,
    '+50% damage for 30 seconds, NO cooldown restrictions. Purchase: 20 tokens.',
    53908,                              -- spellid_1 (Potion of Speed)
    0,                                  -- spelltrigger_1 (use on click)
    -1,                                 -- spellcharges_1 (consumed on use)
    0,                                  -- spellcooldown_1 (no item cooldown)
    4,                                  -- spellcategory_1 (potion category)
    60000,                              -- spellcategorycooldown_1 (60 sec shared potion CD)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (consumables don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- =====================================================
-- COSMETIC REWARDS (99015)
-- =====================================================

-- 99015: Bounty Hunter's Tabard
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `sheath`, `Material`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99015,
    4,                                  -- class (Armor)
    0,                                  -- subclass (Miscellaneous)
    'Bounty Hunter''s Tabard',         -- name
    60400,                              -- displayid (Argent Crusader's Tabard)
    4,                                  -- Quality (Epic)
    0,
    1,
    0,
    0,                                  -- not vendorable
    19,                                 -- InventoryType (Tabard)
    -1,
    -1,
    1,
    1,
    1,
    1,
    1,
    'Shows you are a veteran bounty hunter. Purchase: 50 tokens.',
    0,                                  -- sheath (no sheathing)
    7,                                  -- Material (cloth)
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (tabards don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- =====================================================
-- VENDOR SPECIAL ITEMS (99016-99018)
-- =====================================================

-- 99016: Affix Reroll Token
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99016,
    15,                                 -- class (Miscellaneous)
    0,
    'Affix Reroll Token',              -- name
    63554,                              -- displayid (Primordial Saronite)
    3,                                  -- Quality (Rare)
    0,
    1,
    0,
    0,
    0,
    -1,
    -1,
    1,
    1,
    0,
    20,
    1,                                  -- bonding (BoP)
    'Reroll ONE affix on an item. Purchase: 25 tokens.',
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (misc items don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99017: Chaos Gamble Box
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99017,
    15,                                 -- class (Miscellaneous)
    0,
    'Chaos Gamble Box',                -- name
    54724,                              -- displayid (Tiny Titanium Lockbox)
    3,                                  -- Quality (Rare)
    0,
    1,
    0,
    0,
    0,
    -1,
    -1,
    1,
    1,
    0,
    20,
    1,
    'Random quality item - can be insane or trash! Purchase: 30 tokens.',
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (misc items don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);

-- 99018: Bounty Legendary Box
INSERT INTO `item_template` (
    `entry`, `class`, `subclass`, `name`, `displayid`,
    `Quality`, `Flags`, `BuyCount`, `BuyPrice`, `SellPrice`,
    `InventoryType`, `AllowableClass`, `AllowableRace`,
    `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`,
    `bonding`, `description`,
    `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`,
    `MaxDurability`, `VerifiedBuild`
) VALUES (
    99018,
    15,                                 -- class (Miscellaneous)
    0,
    'Bounty Legendary Box',            -- name
    63876,                              -- displayid (Shadow's Edge)
    5,                                  -- Quality (Legendary)
    0,
    1,
    0,
    0,
    0,
    -1,
    -1,
    1,
    1,
    1,                                  -- maxcount (1 per character)
    1,
    1,
    'Guaranteed legendary item. Long-term goal. Purchase: 500 tokens.',
    0, 0, 0, 0, 0, 0,                   -- All resistance fields (must be 0, not NULL!)
    0,                                  -- MaxDurability (misc items don't have durability)
    12340                               -- VerifiedBuild (WotLK 3.3.5a)
);
