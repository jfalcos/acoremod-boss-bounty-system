# Boss Bounty System - Database Schema

**Version:** 1.0.0
**Last Updated:** 2025-10-26

---

## Overview

The Boss Bounty System uses **7 database tables** split across two databases:
- **acore_world** (3 tables): Static game content
- **acore_characters** (4 tables): Player progression data

---

## acore_world Tables

### 1. bounty_boss_pool

**Purpose:** Defines all bosses eligible for bounty selection

```sql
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
```

**Initial Data:** See `data/sql/db_world/bounty_boss_pool.sql`

**Example Rows:**
```sql
INSERT INTO bounty_boss_pool VALUES
(11502, 'Ragnaros', 'raid', 3, 1, 3, 100, 1),
(10184, 'Onyxia', 'raid', 2, 1, 3, 100, 1),
(10440, 'Baron Rivendare', 'dungeon', 1, 1, 2, 100, 1);
```

---

### 2. bounty_modifiers

**Purpose:** Defines modifier behavior and configuration

```sql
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
```

**Example Rows:**
```sql
INSERT INTO bounty_modifiers (name, display_name, rarity, reward_multiplier, description, mechanics_json) VALUES
('ENRAGED', 'Enraged', 'common', 2.0, 'Boss deals +100% damage and attacks faster',
  '{"damage_pct": 100, "attack_speed_pct": 20}'),

('FORTIFIED', 'Fortified', 'common', 2.0, 'Boss has +200% health and increased armor',
  '{"health_pct": 200, "armor_pct": 50}'),

('SPLITTING', 'Splitting', 'uncommon', 3.0, 'Spawns a clone at 50% health',
  '{"trigger_health_pct": 50, "clone_health_pct": 50}'),

('CHAOTIC', 'Chaotic', 'rare', 4.0, 'Randomly uses abilities from other bosses',
  '{"spell_pool": [12345, 23456, 34567], "cast_interval_ms": 15000}');
```

---

### 3. bounty_active_bounties

**Purpose:** Stores currently active daily/weekly bounties

```sql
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
```

**Example Rows:**
```sql
-- Daily bounties (7 slots)
INSERT INTO bounty_active_bounties (bounty_type, slot, creature_entry, modifier_ids, token_reward, reset_time) VALUES
('daily', 1, 11502, '1,2', 15, '2025-10-27 03:00:00'),
('daily', 2, 10184, '3', 10, '2025-10-27 03:00:00'),
('daily', 3, 10440, '1', 5, '2025-10-27 03:00:00');

-- Weekly bounty (slot 0)
INSERT INTO bounty_active_bounties (bounty_type, slot, creature_entry, modifier_ids, token_reward, reset_time) VALUES
('weekly', 0, 36853, '1,2,3,4,5,6', 150, '2025-10-29 03:00:00');
```

---

## acore_characters Tables

### 4. character_bounty_tokens

**Purpose:** Tracks player token balances

```sql
CREATE TABLE `character_bounty_tokens` (
  `guid` BIGINT UNSIGNED NOT NULL PRIMARY KEY COMMENT 'Character GUID',
  `tokens` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Current token balance',
  `lifetime_earned` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total tokens ever earned',
  `lifetime_spent` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Total tokens ever spent',
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,

  KEY `idx_tokens` (`tokens`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Player bounty token balances';
```

**Usage:**
```sql
-- Award tokens
INSERT INTO character_bounty_tokens (guid, tokens, lifetime_earned) VALUES (123, 15, 15)
  ON DUPLICATE KEY UPDATE tokens = tokens + 15, lifetime_earned = lifetime_earned + 15;

-- Spend tokens
UPDATE character_bounty_tokens SET tokens = tokens - 80, lifetime_spent = lifetime_spent + 80 WHERE guid = 123;
```

---

### 5. character_bounty_stats

**Purpose:** Tracks player bounty hunting statistics

```sql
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
```

**Usage:**
```sql
-- Increment kill counter
INSERT INTO character_bounty_stats (guid, total_kills, daily_kills, highest_modifier_count) VALUES (123, 1, 1, 2)
  ON DUPLICATE KEY UPDATE total_kills = total_kills + 1, daily_kills = daily_kills + 1,
  highest_modifier_count = GREATEST(highest_modifier_count, 2);
```

---

### 6. character_bounty_kills

**Purpose:** Detailed kill history for leaderboards

```sql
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
```

**Usage:**
```sql
-- Record kill
INSERT INTO character_bounty_kills (guid, creature_entry, modifier_ids, modifier_count, bounty_type, tokens_awarded) VALUES
(123, 11502, '1,2,3', 3, 'daily', 40);
```

---

### 7. character_bounty_weekly_claims

**Purpose:** Tracks weekly token claim eligibility

```sql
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
```

**Usage:**
```sql
-- Check if player already claimed this week
SELECT claimed FROM character_bounty_weekly_claims
WHERE guid = 123 AND week_start = '2025-10-26' AND creature_entry = 36853;

-- Mark as claimed
INSERT INTO character_bounty_weekly_claims (guid, week_start, creature_entry, claimed, claim_time) VALUES
(123, '2025-10-26', 36853, 1, NOW())
ON DUPLICATE KEY UPDATE claimed = 1, claim_time = NOW();
```

---

## Database Indexes Strategy

### Performance Considerations

**Hot Queries:**
1. Check if boss is bounty: `SELECT * FROM bounty_active_bounties WHERE creature_entry = ?`
2. Get player tokens: `SELECT tokens FROM character_bounty_tokens WHERE guid = ?`
3. Check weekly claim: `SELECT claimed FROM character_bounty_weekly_claims WHERE guid = ? AND week_start = ?`

**Indexes Applied:**
- Primary keys on all GUID/ID columns
- Composite index on (`bounty_type`, `slot`) for quick bounty lookup
- Index on `creature_entry` for boss spawn hooks
- Index on `reset_time` for rotation cleanup
- Index on leaderboard columns (`total_kills`, `highest_modifier_count`)

---

## Data Flow Diagrams

### Daily Rotation Reset Flow
```
[WorldScript::OnUpdate checks time]
  ↓
[Time == 3:00 AM server time?]
  ↓ YES
[DELETE FROM bounty_active_bounties WHERE bounty_type='daily' AND reset_time < NOW()]
  ↓
[BountyMgr::GenerateDailyBounties()]
  ↓
[SELECT 5 random from bounty_boss_pool WHERE type='dungeon' AND enabled=1]
[SELECT 2 random from bounty_boss_pool WHERE type='raid' AND enabled=1]
  ↓
[For each selected boss:]
  - Roll modifier count (1-3 based on boss.max_modifiers)
  - Roll random modifiers from bounty_modifiers
  - Calculate token reward
  - INSERT INTO bounty_active_bounties
```

### Bounty Kill Flow
```
[Boss dies → CreatureScript::OnDied]
  ↓
[SELECT * FROM bounty_active_bounties WHERE creature_entry = {bossEntry}]
  ↓ FOUND
[Parse modifier_ids, get modifier_count]
  ↓
[Award Tokens:]
  - INSERT INTO character_bounty_tokens ON DUPLICATE KEY UPDATE tokens += reward
  ↓
[Generate Extra Loot:]
  - Call GenerateLoot() multiple times (modifier_count * 1.5)
  - Boost quality chance (+15% per modifier)
  ↓
[Update Stats:]
  - INSERT INTO character_bounty_stats ON DUPLICATE KEY UPDATE total_kills++
  - INSERT INTO character_bounty_kills (record kill)
  ↓
[Server Announcement if modifier_count >= 4]
```

### Token Purchase Flow
```
[Player clicks vendor item]
  ↓
[VendorScript::OnItemSelect]
  ↓
[Get item cost in tokens from npc_vendor.ExtendedCost]
  ↓
[SELECT tokens FROM character_bounty_tokens WHERE guid = {playerGuid}]
  ↓
[tokens >= cost?]
  ↓ YES
[UPDATE character_bounty_tokens SET tokens -= cost, lifetime_spent += cost]
  ↓
[AddItem(itemId) to player inventory]
```

---

## Migration Strategy

### Initial Setup
1. Run `bounty_tables.sql` to create all 7 tables
2. Run `bounty_boss_pool.sql` to populate initial boss pool (15+ bosses)
3. Run `bounty_modifiers.sql` to populate modifier definitions (10 modifiers)
4. Run `bounty_items.sql` to create bounty items (13+ items)
5. Run `bounty_npcs.sql` to create Bounty Board and Vendor NPCs

### Data Integrity
- Foreign key constraints NOT used (AzerothCore convention)
- Manual cleanup via DELETE CASCADE logic in code
- Orphaned data cleaned on server startup

### Backup & Rollback
```sql
-- Backup before deployment
mysqldump acore_world bounty_boss_pool bounty_modifiers bounty_active_bounties > backup_world.sql
mysqldump acore_characters character_bounty_* > backup_characters.sql

-- Rollback if needed
DROP TABLE IF EXISTS bounty_active_bounties, bounty_modifiers, bounty_boss_pool;
DROP TABLE IF EXISTS character_bounty_weekly_claims, character_bounty_kills,
                     character_bounty_stats, character_bounty_tokens;
```

---

## Configuration Mapping

**Config File:** `conf/BossBounty.conf.dist`

Values that affect database queries:
```ini
# Affects rotation query: LIMIT ?
BountySystem.DailyBountyCount = 7
BountySystem.DailyDungeonBossCount = 5
BountySystem.DailyRaidBossCount = 2

# Affects reset_time calculation
BountySystem.DailyResetHour = 3
BountySystem.WeeklyResetDay = 2  # Tuesday

# Affects token_reward calculation
BountyRewards.TokensPerModifier = 5,15,40,80,120,150
```

---

## Query Examples

### Get Active Daily Bounties (for Bounty Board display)
```sql
SELECT
  ab.slot,
  ab.creature_entry,
  bp.name AS boss_name,
  ab.modifier_ids,
  ab.token_reward,
  GROUP_CONCAT(bm.display_name ORDER BY bm.id SEPARATOR ', ') AS modifiers,
  ab.reset_time
FROM bounty_active_bounties ab
JOIN bounty_boss_pool bp ON ab.creature_entry = bp.entry
JOIN bounty_modifiers bm ON FIND_IN_SET(bm.id, ab.modifier_ids)
WHERE ab.bounty_type = 'daily'
GROUP BY ab.id
ORDER BY ab.slot;
```

### Get Top 10 Bounty Hunters (Leaderboard)
```sql
SELECT
  c.name AS player_name,
  cbs.total_kills,
  cbs.highest_modifier_count,
  cbt.lifetime_earned AS tokens_earned
FROM character_bounty_stats cbs
JOIN characters c ON cbs.guid = c.guid
JOIN character_bounty_tokens cbt ON cbs.guid = cbt.guid
ORDER BY cbs.total_kills DESC
LIMIT 10;
```

### Check if Player Can Claim Weekly Tokens
```sql
SELECT
  IFNULL(cbwc.claimed, 0) AS already_claimed
FROM bounty_active_bounties ab
LEFT JOIN character_bounty_weekly_claims cbwc
  ON cbwc.guid = ?
  AND cbwc.week_start = DATE_SUB(CURDATE(), INTERVAL WEEKDAY(CURDATE()) DAY)
  AND cbwc.creature_entry = ab.creature_entry
WHERE ab.bounty_type = 'weekly'
LIMIT 1;
```

---

## Next Steps

1. ✅ Review schema design
2. → Implement SQL creation scripts in `data/sql/`
3. → Implement BountyMgr database access layer
4. → Test queries with mock data

**See EPIC-01 for implementation tasks.**
