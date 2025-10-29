-- =====================================================
-- Boss Bounty System - Bounty Vendor Items
-- =====================================================
-- Defines extended costs and vendor inventory
-- Items cost Bounty Tokens (item 99001) instead of gold
-- =====================================================

-- =====================================================
-- Extended Cost Entries (define token costs)
-- =====================================================

DELETE FROM `itemextendedcost_dbc` WHERE `ID` BETWEEN 90001 AND 90007;

-- Extended cost entries using itemextendedcost_dbc table
-- ItemID_1 = 99001 (Bounty Token), ItemCount_1 = number of tokens required
INSERT INTO `itemextendedcost_dbc` (ID, HonorPoints, ArenaPoints, ArenaBracket, ItemID_1, ItemID_2, ItemID_3, ItemID_4, ItemID_5, ItemCount_1, ItemCount_2, ItemCount_3, ItemCount_4, ItemCount_5, RequiredArenaRating, ItemPurchaseGroup) VALUES
(90001, 0, 0, 0, 99001, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0),   -- 10 tokens
(90002, 0, 0, 0, 99001, 0, 0, 0, 0, 25, 0, 0, 0, 0, 0, 0),   -- 25 tokens
(90003, 0, 0, 0, 99001, 0, 0, 0, 0, 50, 0, 0, 0, 0, 0, 0),   -- 50 tokens
(90004, 0, 0, 0, 99001, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0),  -- 100 tokens
(90005, 0, 0, 0, 99001, 0, 0, 0, 0, 150, 0, 0, 0, 0, 0, 0),  -- 150 tokens
(90006, 0, 0, 0, 99001, 0, 0, 0, 0, 200, 0, 0, 0, 0, 0, 0),  -- 200 tokens
(90007, 0, 0, 0, 99001, 0, 0, 0, 0, 300, 0, 0, 0, 0, 0, 0);  -- 300 tokens

-- =====================================================
-- Vendor Inventory
-- =====================================================

DELETE FROM `npc_vendor` WHERE `entry` = 99003;

-- =====================================================
-- LOW TIER (10-25 tokens) - Consumables and Basic Materials
-- =====================================================

-- Flask of the Frost Wyrm (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 1, 46376, 0, 0, 90001);

-- Flask of Endless Rage (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 2, 46377, 0, 0, 90001);

-- Flask of Pure Mojo (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 3, 46378, 0, 0, 90001);

-- Flask of Stoneblood (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 4, 46379, 0, 0, 90001);

-- Runic Mana Potion x20 (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 5, 33448, 0, 0, 90001);

-- Runic Healing Potion x20 (10 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 6, 33447, 0, 0, 90001);

-- Titanium Ore x20 (25 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 7, 36910, 0, 0, 90002);

-- Eternal Fire x10 (25 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 8, 36860, 0, 0, 90002);

-- Eternal Earth x10 (25 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 9, 35624, 0, 0, 90002);

-- =====================================================
-- MID TIER (50-100 tokens) - Rare Gems and Materials
-- =====================================================

-- Scarlet Ruby (50 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 10, 36918, 0, 0, 90003);

-- Autumn's Glow (50 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 11, 36917, 0, 0, 90003);

-- Sky Sapphire (50 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 12, 36920, 0, 0, 90003);

-- Abyss Crystal x5 (100 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 13, 34057, 0, 0, 90004);

-- Dream Shard x10 (50 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 14, 34052, 0, 0, 90003);

-- Crusader Orb (100 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 15, 47556, 0, 0, 90004);

-- =====================================================
-- HIGH TIER (150-300 tokens) - Epic Gems and Gear
-- =====================================================

-- Cardinal Ruby (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 16, 36919, 0, 0, 90005);

-- King's Amber (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 17, 36922, 0, 0, 90005);

-- Majestic Zircon (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 18, 36925, 0, 0, 90005);

-- Dreadstone (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 19, 36923, 0, 0, 90005);

-- Eye of Zul (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 20, 36927, 0, 0, 90005);

-- Ametrine (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 21, 36921, 0, 0, 90005);

-- Primordial Saronite (200 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 22, 49908, 0, 0, 90006);

-- Emblem of Frost x5 (300 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 23, 49426, 0, 0, 90007);

-- =====================================================
-- UNIQUE/FUN ITEMS (Various costs)
-- =====================================================

-- Reins of the Traveler's Tundra Mammoth (300 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 24, 44234, 0, 0, 90007);

-- Mechano-Hog/Mekgineer's Chopper (200 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 25, 41508, 0, 0, 90006);

-- Jeeves (150 tokens)
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(99003, 26, 49040, 0, 0, 90005);

-- =====================================================
-- Notes:
-- - All items cost Bounty Tokens (item 99001) via ExtendedCost
-- - No gold cost
-- - Unlimited stock (maxcount = 0)
-- - Add more items as needed
-- - Adjust token costs to balance economy
-- =====================================================
