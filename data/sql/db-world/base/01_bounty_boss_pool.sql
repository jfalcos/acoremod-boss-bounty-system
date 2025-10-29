-- ================================================
-- Boss Bounty System - Initial Boss Pool
-- ================================================
-- Module: mod-boss-bounty
-- Version: 1.0.0
-- Description: Populates bounty_boss_pool with initial 17 bosses
-- ================================================

-- Clear existing data
DELETE FROM `bounty_boss_pool`;

-- ================================================
-- Dungeon Bosses (Tier 1)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(10440, 'Baron Rivendare', 'dungeon', 1, 1, 2, 100, 1),
(1853, 'Darkmaster Gandling', 'dungeon', 1, 1, 2, 100, 1),
(10363, 'General Drakkisath', 'dungeon', 1, 1, 2, 100, 1),
(9019, 'Emperor Dagran Thaurissan', 'dungeon', 1, 1, 2, 100, 1);

-- ================================================
-- Raid Bosses (Tier 2: Vanilla 20-man)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(10184, 'Onyxia', 'raid', 2, 1, 3, 100, 1);

-- ================================================
-- Raid Bosses (Tier 3: Vanilla 40-man)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(11502, 'Ragnaros', 'raid', 3, 1, 3, 100, 1),
(12018, 'Majordomo Executus', 'raid', 3, 1, 3, 100, 1),
(11583, 'Nefarian', 'raid', 3, 1, 3, 100, 1),
(14020, 'Chromaggus', 'raid', 3, 1, 3, 100, 1);

-- ================================================
-- Raid Bosses (Tier 4: Naxx, AQ40)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(15727, 'C''Thun', 'raid', 4, 2, 4, 80, 1),
(15990, 'Kel''Thuzad', 'raid', 4, 2, 4, 80, 1),
(15989, 'Sapphiron', 'raid', 4, 2, 4, 80, 1);

-- ================================================
-- Raid Bosses (Tier 5: Ulduar, ICC)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(33288, 'Yogg-Saron', 'raid', 5, 2, 5, 60, 1),
(33350, 'Mimiron', 'raid', 5, 2, 5, 60, 1),
(32865, 'Thorim', 'raid', 5, 2, 5, 60, 1),
(36853, 'Sindragosa', 'raid', 5, 3, 6, 40, 1);

-- ================================================
-- World Bosses (Tier 2)
-- ================================================
INSERT INTO `bounty_boss_pool` (`entry`, `name`, `type`, `tier`, `min_modifiers`, `max_modifiers`, `weight`, `enabled`) VALUES
(6109, 'Azuregos', 'world', 2, 1, 3, 50, 1),
(12397, 'Lord Kazzak', 'world', 2, 1, 3, 50, 1);
