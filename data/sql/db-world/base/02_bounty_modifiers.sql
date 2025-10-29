-- ================================================
-- Boss Bounty System - Modifier Definitions
-- ================================================
-- Module: mod-boss-bounty
-- Version: 1.0.0
-- Description: Populates bounty_modifiers with initial 10 modifiers
-- ================================================

-- Clear existing data
DELETE FROM `bounty_modifiers`;

-- ================================================
-- Common Modifiers (2x reward multiplier)
-- ================================================
INSERT INTO `bounty_modifiers` (`name`, `display_name`, `rarity`, `reward_multiplier`, `description`, `mechanics_json`) VALUES
('ENRAGED', 'Enraged', 'common', 2.0,
 'Boss deals +100% damage and attacks 20% faster',
 '{"damage_pct": 100, "attack_speed_pct": 20}'),

('FORTIFIED', 'Fortified', 'common', 2.0,
 'Boss has +200% health and +50% armor',
 '{"health_pct": 200, "armor_pct": 50}'),

('SHIELDED', 'Shielded', 'common', 2.0,
 'Boss becomes immune to all damage for 5 seconds every 30 seconds',
 '{"immunity_duration_ms": 5000, "immunity_interval_ms": 30000}');

-- ================================================
-- Uncommon Modifiers (3x reward multiplier)
-- ================================================
INSERT INTO `bounty_modifiers` (`name`, `display_name`, `rarity`, `reward_multiplier`, `description`, `mechanics_json`) VALUES
('SPLITTING', 'Splitting', 'uncommon', 3.0,
 'Boss spawns a clone with 50% health at 50% HP',
 '{"trigger_health_pct": 50, "clone_health_pct": 50, "clone_damage_pct": 50}'),

('REGENERATING', 'Regenerating', 'uncommon', 3.0,
 'Boss heals 2% of max health per second when out of combat',
 '{"heal_pct_per_second": 2}'),

('REFLECTING', 'Reflecting', 'uncommon', 3.0,
 'Boss reflects 30% of all damage taken back to attackers',
 '{"reflect_damage_pct": 30}'),

('VAMPIRIC', 'Vampiric', 'uncommon', 3.0,
 'Boss heals for 20% of all damage dealt',
 '{"heal_pct_of_damage": 20}');

-- ================================================
-- Rare Modifiers (4-5x reward multiplier)
-- ================================================
INSERT INTO `bounty_modifiers` (`name`, `display_name`, `rarity`, `reward_multiplier`, `description`, `mechanics_json`) VALUES
('CHAOTIC', 'Chaotic', 'rare', 4.0,
 'Boss randomly uses abilities from other boss encounters',
 '{"spell_pool_size": 10, "cast_interval_ms": 15000}'),

('LIGHTNING_TOUCHED', 'Lightning-Touched', 'rare', 4.0,
 'Boss casts chain lightning every 10 seconds, hitting up to 5 targets',
 '{"chain_lightning_damage": 5000, "chain_targets": 5, "cast_interval_ms": 10000}'),

('UNSTOPPABLE', 'Unstoppable', 'rare', 5.0,
 'Boss is immune to all crowd control effects',
 '{"cc_immune": true}');
