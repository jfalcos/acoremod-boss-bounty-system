-- =====================================================
-- Boss Bounty System - Loot Pool Data (Simplified)
-- =====================================================
-- Uses existing epic items from the game
-- Custom items can be added later
-- =====================================================

DELETE FROM `bounty_loot_pools`;
DELETE FROM `bounty_custom_items`;

-- =====================================================
-- 1 Modifier: Uncommon/Rare Items (2 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(1, 1, 0, 37401, 100.0, 1, 1),  -- Red Sword of Courage
(1, 1, 0, 37360, 100.0, 1, 1);  -- Staff of Draconic Combat

-- =====================================================
-- 2 Modifiers: Epic Items (2-3 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(2, 2, 0, 37363, 100.0, 1, 1),  -- Gauntlets of Dragon Wrath
(2, 2, 0, 37362, 100.0, 1, 1),  -- Leggings of Protective Auras
(2, 2, 0, 37361, 80.0, 1, 1);   -- Cuffs (80% chance bonus)

-- =====================================================
-- 3 Modifiers: Epic Items (3 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(3, 3, 0, 34146, 100.0, 1, 1),  -- Red Death
(3, 3, 0, 34149, 100.0, 1, 1),  -- Lightstave
(3, 3, 0, 37191, 100.0, 1, 1);  -- Drake-Mounted Crossbow

-- =====================================================
-- 4 Modifiers: Epic Items (3-4 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(4, 4, 0, 37238, 100.0, 1, 1),  -- Rod of the Fallen Monarch
(4, 4, 0, 37240, 100.0, 1, 1),  -- Flamebeard's Bracers
(4, 4, 0, 37241, 100.0, 1, 1),  -- Ancient Aligned Girdle
(4, 4, 0, 37242, 80.0, 1, 1);   -- Sash of the Servant (bonus)

-- =====================================================
-- 5 Modifiers: Epic Items (4 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(5, 5, 0, 34146, 100.0, 1, 1),  -- Red Death
(5, 5, 0, 34149, 100.0, 1, 1),  -- Lightstave
(5, 5, 0, 37191, 100.0, 1, 1),  -- Drake-Mounted Crossbow
(5, 5, 0, 37238, 100.0, 1, 1);  -- Rod of the Fallen Monarch

-- =====================================================
-- 6+ Modifiers: Epic Items (5 guaranteed)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(6, 99, 0, 34146, 100.0, 1, 1),  -- Red Death
(6, 99, 0, 34149, 100.0, 1, 1),  -- Lightstave
(6, 99, 0, 37191, 100.0, 1, 1),  -- Drake-Mounted Crossbow
(6, 99, 0, 37238, 100.0, 1, 1),  -- Rod of the Fallen Monarch
(6, 99, 0, 37169, 100.0, 1, 1);  -- War Mace of Unrequited Love

-- =====================================================
-- Tier-Based Bonus Loot (Higher tier = extra items)
-- =====================================================
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
-- Tier 4 bosses get +1 bonus epic
(1, 99, 4, 37254, 50.0, 1, 1),   -- Super Simian Sphere (50% chance)
-- Tier 5 bosses get +2 bonus epics
(1, 99, 5, 37254, 75.0, 1, 1),   -- Super Simian Sphere (75% chance)
(1, 99, 5, 37401, 50.0, 1, 1);   -- Red Sword of Courage (50% chance)
  
  
-- =====================================================
-- Boss Bounty System - Unique Item Loot Pools
-- =====================================================
-- Adds custom bounty items (99004-99018) to drop tables
-- Drop rates balanced for modifier counts
-- =====================================================

-- =====================================================
-- CONSUMABLES: 3+ Modifiers (Common drops)
-- =====================================================
-- Bounty Hunter's Flask (+100 all stats) - 30% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(3, 99, 0, 99012, 30.0, 1, 3);

-- Emergency Bounty Scroll (Teleport) - 20% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(3, 99, 0, 99013, 20.0, 1, 2);

-- Bounty Power Elixir (+50% damage) - 25% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(4, 99, 0, 99014, 25.0, 1, 2);

-- =====================================================
-- VENDOR SPECIAL: 4+ Modifiers (Utility)
-- =====================================================
-- Affix Reroll Token - 15% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(4, 99, 0, 99016, 15.0, 1, 1);

-- Chaos Gamble Box - 10% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(5, 99, 0, 99017, 10.0, 1, 1);

-- =====================================================
-- COSMETIC: 5+ Modifiers
-- =====================================================
-- Bounty Hunter's Tabard - 8% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(5, 99, 0, 99015, 8.0, 1, 1);

-- =====================================================
-- TRINKETS: 6+ Modifiers (Rare)
-- =====================================================
-- Bounty Token of the Enraged (Haste trinket) - 12% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(6, 99, 0, 99010, 12.0, 1, 1);

-- Bounty Mark of the Fortified (Tank trinket) - 12% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(6, 99, 0, 99011, 12.0, 1, 1);

-- =====================================================
-- WEAPONS: 7+ Modifiers (Very Rare)
-- =====================================================
-- Flamebound Executioner (2H Mace) - 6% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(7, 99, 0, 99004, 6.0, 1, 1);

-- Frostbite Cleaver (2H Axe) - 6% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(7, 99, 0, 99005, 6.0, 1, 1);

-- Shadow's Whisper (Dagger) - 6% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(7, 99, 0, 99006, 6.0, 1, 1);

-- Lightbringer's Wrath (1H Mace) - 6% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(7, 99, 0, 99007, 6.0, 1, 1);

-- =====================================================
-- ARMOR: 8+ Modifiers (Epic Rare)
-- =====================================================
-- Dragonheart Chestguard (Plate Chest) - 5% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(8, 99, 0, 99008, 5.0, 1, 1);

-- Voidwalker's Mantle (Cloth Shoulders) - 5% chance
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(8, 99, 0, 99009, 5.0, 1, 1);

-- =====================================================
-- LEGENDARY: 10+ Modifiers (Extremely Rare)
-- =====================================================
-- Bounty Legendary Box - 2% chance (only on hardest bounties)
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(10, 99, 0, 99018, 2.0, 1, 1);

-- =====================================================
-- TIER BONUSES: Higher tier bosses = better unique drops
-- =====================================================
-- Tier 4+ bosses: +5% chance for weapons
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(7, 99, 4, 99004, 5.0, 1, 1),
(7, 99, 4, 99005, 5.0, 1, 1),
(7, 99, 4, 99006, 5.0, 1, 1),
(7, 99, 4, 99007, 5.0, 1, 1);

-- Tier 5 bosses: +10% chance for armor + guaranteed consumable
INSERT INTO `bounty_loot_pools` (`modifier_min`, `modifier_max`, `boss_tier`, `item_entry`, `drop_chance`, `stacks_min`, `stacks_max`) VALUES
(8, 99, 5, 99008, 10.0, 1, 1),
(8, 99, 5, 99009, 10.0, 1, 1),
(3, 99, 5, 99012, 100.0, 2, 5);  -- Guaranteed flasks on tier 5
