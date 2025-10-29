-- ================================================
-- Boss Bounty System - Schema Tests
-- ================================================
-- Tests that all tables were created correctly
-- ================================================

-- Test 1: bounty_boss_pool table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: bounty_boss_pool table exists'
        ELSE 'FAIL: bounty_boss_pool table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_world'
  AND table_name = 'bounty_boss_pool';

-- Test 2: bounty_modifiers table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: bounty_modifiers table exists'
        ELSE 'FAIL: bounty_modifiers table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_world'
  AND table_name = 'bounty_modifiers';

-- Test 3: bounty_active_bounties table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: bounty_active_bounties table exists'
        ELSE 'FAIL: bounty_active_bounties table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_world'
  AND table_name = 'bounty_active_bounties';

-- Test 4: character_bounty_tokens table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: character_bounty_tokens table exists'
        ELSE 'FAIL: character_bounty_tokens table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_characters'
  AND table_name = 'character_bounty_tokens';

-- Test 5: character_bounty_stats table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: character_bounty_stats table exists'
        ELSE 'FAIL: character_bounty_stats table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_characters'
  AND table_name = 'character_bounty_stats';

-- Test 6: character_bounty_kills table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: character_bounty_kills table exists'
        ELSE 'FAIL: character_bounty_kills table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_characters'
  AND table_name = 'character_bounty_kills';

-- Test 7: character_bounty_weekly_claims table exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: character_bounty_weekly_claims table exists'
        ELSE 'FAIL: character_bounty_weekly_claims table not found'
    END AS test_result
FROM information_schema.tables
WHERE table_schema = 'acore_characters'
  AND table_name = 'character_bounty_weekly_claims';

-- Test 8: bounty_boss_pool has correct indexes
SELECT
    CASE
        WHEN COUNT(*) >= 3 THEN 'PASS: bounty_boss_pool has required indexes'
        ELSE CONCAT('FAIL: bounty_boss_pool missing indexes, found ', COUNT(*))
    END AS test_result
FROM information_schema.statistics
WHERE table_schema = 'acore_world'
  AND table_name = 'bounty_boss_pool'
  AND index_name IN ('PRIMARY', 'idx_type', 'idx_enabled', 'idx_tier');
