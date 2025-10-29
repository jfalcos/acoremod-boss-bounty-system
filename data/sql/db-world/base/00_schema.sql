-- ================================================
-- Boss Bounty System - World Database Tables
-- ================================================
-- Module: mod-boss-bounty
-- Version: 1.0.0
-- Description: Core tables for bounty boss system
-- ================================================

-- Drop tables if they exist (for clean reinstall)
DROP TABLE IF EXISTS `bounty_active_bounties`;
DROP TABLE IF EXISTS `bounty_modifiers`;
DROP TABLE IF EXISTS `bounty_boss_pool`;

-- ================================================
-- Table: bounty_boss_pool
-- Purpose: Defines all bosses eligible for bounty selection
-- ================================================
CREATE TABLE `bounty_boss_pool` (
  `entry` INT UNSIGNED NOT NULL PRIMARY KEY COMMENT 'Creature template entry',
  `name` VARCHAR(100) NOT NULL COMMENT 'Boss name (for display)',
  `type` ENUM('dungeon', 'raid', 'world') NOT NULL DEFAULT 'dungeon' COMMENT 'Boss category',
  `tier` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT 'Difficulty tier (1-5)',
  `min_modifiers` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT 'Minimum modifiers for this boss',
  `max_modifiers` TINYINT UNSIGNED NOT NULL DEFAULT 3 COMMENT 'Maximum modifiers for this boss',
  `weight` TINYINT UNSIGNED NOT NULL DEFAULT 100 COMMENT 'Selection weight (higher = more likely)',
  `enabled` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT '1 = eligible for bounties',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,

  KEY `idx_type` (`type`),
  KEY `idx_enabled` (`enabled`),
  KEY `idx_tier` (`tier`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Boss pool for bounty selection';

-- ================================================
-- Table: bounty_modifiers
-- Purpose: Defines modifier behavior and configuration
-- ================================================
CREATE TABLE `bounty_modifiers` (
  `id` TINYINT UNSIGNED NOT NULL PRIMARY KEY AUTO_INCREMENT,
  `name` VARCHAR(50) NOT NULL UNIQUE COMMENT 'Modifier name (e.g., ENRAGED)',
  `display_name` VARCHAR(100) NOT NULL COMMENT 'Display name (e.g., Enraged)',
  `rarity` ENUM('common', 'uncommon', 'rare') NOT NULL DEFAULT 'common',
  `reward_multiplier` FLOAT NOT NULL DEFAULT 2.0 COMMENT 'Loot/token multiplier',
  `description` TEXT NOT NULL COMMENT 'Player-facing description',
  `mechanics_json` JSON COMMENT 'Modifier-specific config',
  `enabled` TINYINT UNSIGNED NOT NULL DEFAULT 1,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

  KEY `idx_rarity` (`rarity`),
  KEY `idx_enabled` (`enabled`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Modifier definitions and config';

-- ================================================
-- Table: bounty_active_bounties
-- Purpose: Stores currently active daily/weekly bounties
-- ================================================
CREATE TABLE `bounty_active_bounties` (
  `id` INT UNSIGNED NOT NULL PRIMARY KEY AUTO_INCREMENT,
  `bounty_type` ENUM('daily', 'weekly') NOT NULL DEFAULT 'daily',
  `slot` TINYINT UNSIGNED NOT NULL COMMENT 'Slot number for daily (1-7), 0 for weekly',
  `creature_entry` INT UNSIGNED NOT NULL COMMENT 'Boss creature entry',
  `modifier_ids` VARCHAR(50) NOT NULL COMMENT 'Comma-separated modifier IDs (e.g., "1,3,5")',
  `token_reward` SMALLINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Token reward for completion',
  `reset_time` TIMESTAMP NOT NULL COMMENT 'When this bounty expires',
  `first_killer_guid` BIGINT UNSIGNED DEFAULT NULL COMMENT 'GUID of first player to kill (weekly only)',
  `first_kill_time` TIMESTAMP NULL COMMENT 'Time of first kill (weekly only)',
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

  UNIQUE KEY `idx_type_slot` (`bounty_type`, `slot`),
  KEY `idx_creature` (`creature_entry`),
  KEY `idx_reset` (`reset_time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Currently active bounties';
  
-- =====================================================
-- Boss Bounty System - Loot Tables
-- =====================================================

-- Table: bounty_loot_pools
-- Defines loot pools for bounty bosses based on modifier count
DROP TABLE IF EXISTS `bounty_loot_pools`;
CREATE TABLE `bounty_loot_pools` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `modifier_min` TINYINT UNSIGNED NOT NULL COMMENT 'Minimum modifier count required',
  `modifier_max` TINYINT UNSIGNED NOT NULL COMMENT 'Maximum modifier count (inclusive)',
  `boss_tier` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Boss tier (1-5, 0=any)',
  `item_entry` INT UNSIGNED NOT NULL COMMENT 'Item to award',
  `drop_chance` FLOAT NOT NULL DEFAULT 100.0 COMMENT 'Drop chance percentage (0-100)',
  `stacks_min` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT 'Minimum stack size',
  `stacks_max` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT 'Maximum stack size',
  PRIMARY KEY (`id`),
  KEY `idx_modifiers` (`modifier_min`, `modifier_max`),
  KEY `idx_tier` (`boss_tier`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Loot pools for bounty bosses';

-- Table: bounty_custom_items
-- Custom items created specifically for bounty system
DROP TABLE IF EXISTS `bounty_custom_items`;
CREATE TABLE `bounty_custom_items` (
  `entry` INT UNSIGNED NOT NULL COMMENT 'Custom item entry ID (60000+)',
  `base_item` INT UNSIGNED NOT NULL COMMENT 'Original item this is cloned from',
  `stat_boost_pct` FLOAT NOT NULL DEFAULT 10.0 COMMENT 'Percentage boost to all stats',
  `name_prefix` VARCHAR(50) NOT NULL DEFAULT 'Bounty' COMMENT 'Prefix for item name',
  `description` TEXT COMMENT 'Custom item description',
  PRIMARY KEY (`entry`),
  KEY `idx_base` (`base_item`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Custom bounty items registry';
