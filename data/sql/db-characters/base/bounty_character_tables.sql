-- ================================================
-- Boss Bounty System - Characters Database Tables
-- ================================================
-- Module: mod-boss-bounty
-- Version: 1.0.0
-- Description: Player progression and token tracking
-- ================================================

-- Drop tables if they exist (for clean reinstall)
DROP TABLE IF EXISTS `character_bounty_weekly_claims`;
DROP TABLE IF EXISTS `character_bounty_kills`;
DROP TABLE IF EXISTS `character_bounty_stats`;
DROP TABLE IF EXISTS `character_bounty_tokens`;

-- ================================================
-- Table: character_bounty_tokens
-- Purpose: Tracks player token balances
-- ================================================
CREATE TABLE `character_bounty_tokens` (
  `guid` BIGINT UNSIGNED NOT NULL PRIMARY KEY COMMENT 'Character GUID',
  `tokens` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Current token balance',
  `lifetime_earned` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total tokens ever earned',
  `lifetime_spent` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total tokens ever spent',
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,

  KEY `idx_tokens` (`tokens`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Player bounty token balances';

-- ================================================
-- Table: character_bounty_stats
-- Purpose: Tracks player bounty hunting statistics
-- ================================================
CREATE TABLE `character_bounty_stats` (
  `guid` BIGINT UNSIGNED NOT NULL PRIMARY KEY COMMENT 'Character GUID',
  `total_kills` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total bounty bosses killed',
  `daily_kills` SMALLINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Kills today',
  `weekly_kills` SMALLINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Kills this week',
  `highest_modifier_count` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Highest modifier boss killed',
  `last_weekly_claim` TIMESTAMP NULL COMMENT 'Last time weekly boss reward claimed',
  `weekly_boss_lifetime_kills` SMALLINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total weekly boss kills',
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,

  KEY `idx_total_kills` (`total_kills`),
  KEY `idx_highest_modifier` (`highest_modifier_count`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Player bounty statistics';

-- ================================================
-- Table: character_bounty_kills
-- Purpose: Detailed kill history for leaderboards
-- ================================================
CREATE TABLE `character_bounty_kills` (
  `id` BIGINT UNSIGNED NOT NULL PRIMARY KEY AUTO_INCREMENT,
  `guid` BIGINT UNSIGNED NOT NULL COMMENT 'Character GUID',
  `creature_entry` INT UNSIGNED NOT NULL COMMENT 'Boss killed',
  `modifier_ids` VARCHAR(50) NOT NULL COMMENT 'Modifiers active',
  `modifier_count` TINYINT UNSIGNED NOT NULL COMMENT 'Number of modifiers',
  `bounty_type` ENUM('daily', 'weekly') NOT NULL DEFAULT 'daily',
  `tokens_awarded` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  `was_first_weekly_kill` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT '1 if first kill of weekly boss',
  `kill_time` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

  KEY `idx_guid` (`guid`),
  KEY `idx_creature` (`creature_entry`),
  KEY `idx_modifier_count` (`modifier_count`),
  KEY `idx_kill_time` (`kill_time`),
  KEY `idx_weekly_first` (`was_first_weekly_kill`, `kill_time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Bounty kill history';

-- ================================================
-- Table: character_bounty_weekly_claims
-- Purpose: Tracks weekly token claim eligibility
-- ================================================
CREATE TABLE `character_bounty_weekly_claims` (
  `guid` BIGINT UNSIGNED NOT NULL COMMENT 'Character GUID',
  `week_start` DATE NOT NULL COMMENT 'Start date of week (e.g., 2025-10-26)',
  `creature_entry` INT UNSIGNED NOT NULL COMMENT 'Weekly boss entry',
  `claimed` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT '1 if tokens claimed this week',
  `claim_time` TIMESTAMP NULL COMMENT 'When tokens were claimed',

  PRIMARY KEY (`guid`, `week_start`),
  KEY `idx_creature` (`creature_entry`),
  KEY `idx_claimed` (`claimed`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Weekly token claim tracking';
