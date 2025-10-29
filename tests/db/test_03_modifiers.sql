-- ================================================
-- Boss Bounty System - Modifier Tests
-- ================================================
-- Tests that modifier data was loaded correctly
-- ================================================

USE acore_world;

-- Test 1: Modifier table has 10 entries
SELECT
    CASE
        WHEN COUNT(*) = 10 THEN 'PASS: Modifier table has 10 entries'
        ELSE CONCAT('FAIL: Expected 10 modifiers, found ', COUNT(*))
    END AS test_result
FROM bounty_modifiers;

-- Test 2: All modifiers are enabled by default
SELECT
    CASE
        WHEN COUNT(*) = 10 THEN 'PASS: All 10 modifiers are enabled'
        ELSE CONCAT('FAIL: Expected 10 enabled modifiers, found ', COUNT(*))
    END AS test_result
FROM bounty_modifiers
WHERE enabled = 1;

-- Test 3: Has 3 common modifiers
SELECT
    CASE
        WHEN COUNT(*) = 3 THEN 'PASS: Has 3 common modifiers'
        ELSE CONCAT('FAIL: Expected 3 common modifiers, found ', COUNT(*))
    END AS test_result
FROM bounty_modifiers
WHERE rarity = 'common';

-- Test 4: Has 4 uncommon modifiers
SELECT
    CASE
        WHEN COUNT(*) = 4 THEN 'PASS: Has 4 uncommon modifiers'
        ELSE CONCAT('FAIL: Expected 4 uncommon modifiers, found ', COUNT(*))
    END AS test_result
FROM bounty_modifiers
WHERE rarity = 'uncommon';

-- Test 5: Has 3 rare modifiers
SELECT
    CASE
        WHEN COUNT(*) = 3 THEN 'PASS: Has 3 rare modifiers'
        ELSE CONCAT('FAIL: Expected 3 rare modifiers, found ', COUNT(*))
    END AS test_result
FROM bounty_modifiers
WHERE rarity = 'rare';

-- Test 6: ENRAGED modifier exists
SELECT
    CASE
        WHEN COUNT(*) = 1 THEN 'PASS: ENRAGED modifier exists'
        ELSE 'FAIL: ENRAGED modifier not found'
    END AS test_result
FROM bounty_modifiers
WHERE name = 'ENRAGED';

-- Test 7: All modifiers have valid reward multipliers
SELECT
    CASE
        WHEN COUNT(*) = 0 THEN 'PASS: All modifiers have valid reward multipliers'
        ELSE CONCAT('FAIL: ', COUNT(*), ' modifiers have invalid multipliers')
    END AS test_result
FROM bounty_modifiers
WHERE reward_multiplier < 1.0 OR reward_multiplier > 10.0;

-- Test 8: All modifiers have JSON mechanics
SELECT
    CASE
        WHEN COUNT(*) = 10 THEN 'PASS: All modifiers have mechanics_json'
        ELSE CONCAT('FAIL: ', 10 - COUNT(*), ' modifiers missing mechanics_json')
    END AS test_result
FROM bounty_modifiers
WHERE mechanics_json IS NOT NULL;

-- Test 9: ENRAGED modifier JSON is valid
SELECT
    CASE
        WHEN JSON_VALID(mechanics_json) = 1 THEN 'PASS: ENRAGED modifier JSON is valid'
        ELSE 'FAIL: ENRAGED modifier JSON is invalid'
    END AS test_result
FROM bounty_modifiers
WHERE name = 'ENRAGED';

-- Test 10: Can extract damage_pct from ENRAGED JSON
SELECT
    CASE
        WHEN JSON_EXTRACT(mechanics_json, '$.damage_pct') = 100 THEN 'PASS: ENRAGED damage_pct = 100'
        ELSE CONCAT('FAIL: ENRAGED damage_pct = ', JSON_EXTRACT(mechanics_json, '$.damage_pct'))
    END AS test_result
FROM bounty_modifiers
WHERE name = 'ENRAGED';
