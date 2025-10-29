-- ================================================
-- Boss Bounty System - Query Tests
-- ================================================
-- Tests that core queries work correctly
-- ================================================

USE acore_world;

-- Test 1: Can select dungeon bosses for daily rotation
SELECT
    CASE
        WHEN COUNT(*) = 4 THEN 'PASS: Can select 4 dungeon bosses'
        ELSE CONCAT('FAIL: Expected 4 dungeon bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'dungeon' AND enabled = 1;

-- Test 2: Can select raid bosses for daily rotation
SELECT
    CASE
        WHEN COUNT(*) >= 2 THEN 'PASS: Has enough raid bosses for daily rotation'
        ELSE CONCAT('FAIL: Need at least 2 raid bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'raid' AND enabled = 1;

-- Test 3: Can select high-tier bosses for weekly rotation
SELECT
    CASE
        WHEN COUNT(*) >= 1 THEN 'PASS: Has bosses for weekly rotation (tier 4-5)'
        ELSE 'FAIL: No high-tier bosses for weekly rotation'
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'raid' AND tier >= 4 AND enabled = 1;

-- Test 4: Can insert test bounty
INSERT INTO bounty_active_bounties (bounty_type, slot, creature_entry, modifier_ids, token_reward, reset_time)
VALUES ('daily', 1, 11502, '1,2', 15, NOW() + INTERVAL 1 DAY);

SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: Can insert bounty'
        ELSE 'FAIL: Failed to insert bounty'
    END AS test_result
FROM bounty_active_bounties
WHERE creature_entry = 11502;

-- Test 5: Can query active bounty by creature entry
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: Can query bounty by creature_entry'
        ELSE 'FAIL: Failed to query bounty'
    END AS test_result
FROM bounty_active_bounties
WHERE creature_entry = 11502 AND reset_time > NOW();

-- Test 6: Can join bounty with boss info
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: Can join bounty with boss pool'
        ELSE 'FAIL: Join query failed'
    END AS test_result
FROM bounty_active_bounties ab
INNER JOIN bounty_boss_pool bp ON ab.creature_entry = bp.entry;

-- Test 7: Can join bounty with modifiers
SELECT
    CASE
        WHEN COUNT(*) >= 1 THEN 'PASS: Can join bounty with modifiers'
        ELSE 'FAIL: Modifier join failed'
    END AS test_result
FROM bounty_active_bounties ab
CROSS JOIN bounty_modifiers bm
WHERE FIND_IN_SET(bm.id, ab.modifier_ids) > 0;

-- Test 8: Clean up test data
DELETE FROM bounty_active_bounties WHERE creature_entry = 11502;

SELECT
    CASE
        WHEN COUNT(*) = 0 THEN 'PASS: Test cleanup successful'
        ELSE 'FAIL: Test cleanup failed'
    END AS test_result
FROM bounty_active_bounties
WHERE creature_entry = 11502;
