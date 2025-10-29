-- ================================================
-- Boss Bounty System - Boss Pool Tests
-- ================================================
-- Tests that boss pool data was loaded correctly
-- ================================================

USE acore_world;

-- Test 1: Boss pool has 17 entries
SELECT
    CASE
        WHEN COUNT(*) = 17 THEN 'PASS: Boss pool has 17 entries'
        ELSE CONCAT('FAIL: Expected 17 bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool;

-- Test 2: All bosses are enabled by default
SELECT
    CASE
        WHEN COUNT(*) = 17 THEN 'PASS: All 17 bosses are enabled'
        ELSE CONCAT('FAIL: Expected 17 enabled bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE enabled = 1;

-- Test 3: Ragnaros exists in pool
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: Ragnaros (11502) exists in pool'
        ELSE 'FAIL: Ragnaros not found in pool'
    END AS test_result
FROM bounty_boss_pool
WHERE entry = 11502 AND name = 'Ragnaros';

-- Test 4: Onyxia exists in pool
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: Onyxia (10184) exists in pool'
        ELSE 'FAIL: Onyxia not found in pool'
    END AS test_result
FROM bounty_boss_pool
WHERE entry = 10184 AND name = 'Onyxia';

-- Test 5: All bosses have valid tier (1-5)
SELECT
    CASE
        WHEN COUNT(*) = 0 THEN 'PASS: All bosses have valid tier (1-5)'
        ELSE CONCAT('FAIL: ', COUNT(*), ' bosses have invalid tier')
    END AS test_result
FROM bounty_boss_pool
WHERE tier < 1 OR tier > 5;

-- Test 6: All bosses have valid min/max modifiers
SELECT
    CASE
        WHEN COUNT(*) = 0 THEN 'PASS: All bosses have valid modifier ranges'
        ELSE CONCAT('FAIL: ', COUNT(*), ' bosses have invalid modifier ranges')
    END AS test_result
FROM bounty_boss_pool
WHERE min_modifiers < 1 OR max_modifiers > 6 OR min_modifiers > max_modifiers;

-- Test 7: Has 4 dungeon bosses
SELECT
    CASE
        WHEN COUNT(*) = 4 THEN 'PASS: Has 4 dungeon bosses'
        ELSE CONCAT('FAIL: Expected 4 dungeon bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'dungeon';

-- Test 8: Has 11 raid bosses
SELECT
    CASE
        WHEN COUNT(*) = 11 THEN 'PASS: Has 11 raid bosses'
        ELSE CONCAT('FAIL: Expected 11 raid bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'raid';

-- Test 9: Has 2 world bosses
SELECT
    CASE
        WHEN COUNT(*) = 2 THEN 'PASS: Has 2 world bosses'
        ELSE CONCAT('FAIL: Expected 2 world bosses, found ', COUNT(*))
    END AS test_result
FROM bounty_boss_pool
WHERE type = 'world';

-- Test 10: All boss entries exist in creature_template
SELECT
    CASE
        WHEN COUNT(*) = 17 THEN 'PASS: All boss entries exist in creature_template'
        ELSE CONCAT('FAIL: ', 17 - COUNT(*), ' boss entries missing from creature_template')
    END AS test_result
FROM bounty_boss_pool bp
INNER JOIN creature_template ct ON bp.entry = ct.entry;
