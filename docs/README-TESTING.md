# Boss Bounty System - Testing Guide

## 🧪 Testing Setup

The Boss Bounty System includes comprehensive database tests that run in your Docker environment.

---

## 📋 Test Structure

```
modules/boss-bounty-system/
├── tests/db/
│   ├── test_01_schema.sql       # Verify all tables exist
│   ├── test_02_boss_pool.sql    # Verify boss data loaded
│   ├── test_03_modifiers.sql    # Verify modifier data loaded
│   └── test_04_queries.sql      # Verify core queries work
└── scripts/cli/
    └── RunBountyTests.cmd       # Test runner script
```

---

## 🚀 Quick Start

### 1. Deploy Database Schema

First, ensure your database container is running:

```cmd
scripts\cli\UpDb.cmd
```

Deploy the tables:

```cmd
REM World database tables
scripts\cli\QueryFile.cmd -Db acore_world -Path modules\boss-bounty-system\data\sql\db-world\base\bounty_tables.sql

REM World database data
scripts\cli\QueryFile.cmd -Db acore_world -Path modules\boss-bounty-system\data\sql\db-world\base\bounty_boss_pool_data.sql
scripts\cli\QueryFile.cmd -Db acore_world -Path modules\boss-bounty-system\data\sql\db-world\base\bounty_modifiers_data.sql

REM Characters database tables
scripts\cli\QueryFile.cmd -Db acore_characters -Path modules\boss-bounty-system\data\sql\db-characters\base\bounty_character_tables.sql
```

### 2. Run Tests

```cmd
modules\boss-bounty-system\scripts\cli\RunBountyTests.cmd
```

Expected output:
```
================================================
Boss Bounty System - Database Tests
================================================

========================================
Running: test_01_schema.sql
========================================
PASS: bounty_boss_pool table exists
PASS: bounty_modifiers table exists
...
[PASSED] test_01_schema.sql

========================================
Running: test_02_boss_pool.sql
========================================
PASS: Boss pool has 17 entries
...
[PASSED] test_02_boss_pool.sql

...

================================================
Test Results
================================================
[SUCCESS] All tests passed!
```

---

## 📝 What Each Test Does

### test_01_schema.sql
✅ Verifies all 7 tables exist
✅ Checks indexes are created
✅ Validates table structure

### test_02_boss_pool.sql
✅ Verifies 17 bosses loaded
✅ Checks boss data integrity
✅ Validates boss entries exist in creature_template
✅ Confirms correct distribution (4 dungeon, 11 raid, 2 world)

### test_03_modifiers.sql
✅ Verifies 10 modifiers loaded
✅ Checks modifier rarity distribution
✅ Validates JSON mechanics data
✅ Tests JSON extraction

### test_04_queries.sql
✅ Tests rotation selection queries
✅ Tests bounty insertion
✅ Tests bounty lookups
✅ Tests join queries

---

## 🔧 Manual Testing

### Verify Tables Exist

```cmd
scripts\cli\Query.cmd -Db acore_world -Sql "SHOW TABLES LIKE 'bounty%'"
```

Expected output:
```
bounty_active_bounties
bounty_boss_pool
bounty_modifiers
```

### Count Boss Pool

```cmd
scripts\cli\Query.cmd -Db acore_world -Sql "SELECT COUNT(*) as total FROM bounty_boss_pool"
```

Expected: `17`

### Check Ragnaros

```cmd
scripts\cli\Query.cmd -Db acore_world -Sql "SELECT * FROM bounty_boss_pool WHERE entry=11502"
```

Expected: Shows Ragnaros with tier 3, raid type

### Count Modifiers

```cmd
scripts\cli\Query.cmd -Db acore_world -Sql "SELECT COUNT(*) as total FROM bounty_modifiers"
```

Expected: `10`

---

## 🐛 Troubleshooting

### Tests Fail: "Table not found"

**Problem:** Database schema not deployed

**Solution:**
```cmd
REM Re-run schema deployment
scripts\cli\QueryFile.cmd -Db acore_world -Path modules\boss-bounty-system\data\sql\db-world\base\bounty_tables.sql
```

### Tests Fail: "Boss pool empty"

**Problem:** Boss data not loaded

**Solution:**
```cmd
scripts\cli\QueryFile.cmd -Db acore_world -Path modules\boss-bounty-system\data\sql\db-world\base\bounty_boss_pool_data.sql
```

### Tests Fail: "Boss entries missing from creature_template"

**Problem:** Boss entries don't exist in your database

**Solution:** This is expected if you're using a custom database. Update `bounty_boss_pool_data.sql` with bosses that exist in YOUR creature_template.

### Docker Container Not Running

**Problem:** `ac-database` container is stopped

**Solution:**
```cmd
scripts\cli\UpDb.cmd
```

---

## 📊 Test Coverage

| Component | Test File | Coverage |
|-----------|-----------|----------|
| Schema | test_01_schema.sql | 100% (all 7 tables) |
| Boss Pool | test_02_boss_pool.sql | 100% (17 bosses, all validations) |
| Modifiers | test_03_modifiers.sql | 100% (10 modifiers, JSON) |
| Queries | test_04_queries.sql | Core queries only |

---

## 🎯 Next Steps After Tests Pass

1. ✅ Database schema deployed
2. ✅ All tests pass
3. → Implement BountyMgr C++ singleton
4. → Implement configuration loading
5. → Implement rotation logic

---

## 📚 Adding New Tests

To add a new test:

1. Create `tests/db/test_05_your_test.sql`
2. Follow the PASS/FAIL format:
```sql
SELECT
    CASE
        WHEN <condition> THEN 'PASS: Test description'
        ELSE 'FAIL: Failure description'
    END AS test_result
FROM your_table;
```
3. Run `RunBountyTests.cmd` - new test runs automatically!

---

**Ready to deploy! All SQL files are idempotent (safe to run multiple times).**
