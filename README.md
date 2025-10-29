# Boss Bounty System

A dynamic boss bounty system for AzerothCore that adds randomized modifiers and unique rewards to dungeon and raid bosses.

## Features

- **Random Boss Selection**: System randomly selects bosses from dungeons and raids to become bounty targets
- **Dynamic Modifiers**: Bounty bosses gain random modifiers (e.g., increased damage, health, speed)
- **Unique Rewards**: Defeat bounty bosses to earn special bounty tokens and unique items
- **Bounty Board NPC**: Interactive NPC to view active bounties and track progress
- **Vendor System**: Spend bounty tokens on exclusive items and rewards
- **Scalable Difficulty**: Modifiers scale with boss difficulty for balanced challenge

## Item IDs

This module uses the following custom item ID ranges:

- **99000-99003**: Bounty Tokens (currency items)
- **99004-99018**: Unique Bounty Items (15 epic-quality rewards)

### ⚠️ IMPORTANT: Client DBC Patch Required

The custom bounty items (IDs 99004-99018) **require a client-side Item.dbc patch** to display and function properly.

**Without the DBC patch:**
- Items show "?" texture in bags
- Items cannot be right-click equipped
- Items will not display on character when equipped

**With the DBC patch:**
- Items display proper textures (Sulfuras, Shadowmourne, etc.)
- Items can be equipped normally
- Full item functionality

### DBC Patch Options

#### Option A: Create Client DBC Patch (Recommended)

Create a minimal `Item.dbc` file containing entries for items 99004-99018 and distribute to players.

**Tools needed:**
- MyDBCEditor or WoWDBCEditor (free DBC editing tools)

**Steps:**
1. Extract `Item.dbc` from client's `Data/DBFilesClient/` folder
2. Add 15 new entries (99004-99018) with minimal required fields
3. Distribute patched `Item.dbc` to players
4. Players place file in `Data/DBFilesClient/` folder

**Distribution methods:**
- Auto-patcher/launcher (best UX)
- Manual download link
- Include in custom client package

**File size:** ~2KB (15 entries)

#### Option B: Reuse Existing Item IDs (Alternative)

If client distribution is not feasible, reuse existing deprecated/test item IDs that are already in the client DBC.

See `docs/ITEM_ID_SOLUTION_ANALYSIS.md` for detailed analysis of all options.

## Installation

### Prerequisites

1. AzerothCore server (WotLK 3.3.5a build 12340)
2. Database access
3. Module compilation support

### Database Installation

**Automated (Windows):**

```cmd
cd modules\boss-bounty-system
Install.cmd
```

The installation script will:
- Check database connectivity
- Install all required tables
- Populate boss pools, modifiers, and loot data
- Create bounty NPCs and vendor items
- Install unique bounty items (with DBC requirement notice)

**Manual Installation:**

If you need to install SQL files manually, run them in this order:

```cmd
cd modules\boss-bounty-system\data\sql\db-world\base

# Files are numbered in installation order and organized by table

# 1. Database schema (CREATE TABLE statements)
.\00_schema.sql

# 2. Boss pool configuration
.\01_bounty_boss_pool.sql

# 3. Modifier definitions
.\02_bounty_modifiers.sql

# 4. Loot pool data
.\03_bounty_loot_pools.sql

# 5. Items (tokens + unique bounty items)
.\04_item_template.sql

# 6. NPCs (board + vendor + spawns)
.\05_creature_template.sql

# 7. Vendor inventory
.\06_npc_vendor.sql
```

### Module Compilation

The module is automatically detected and compiled by CMake if placed in `modules/` directory.

```bash
# From repository root
cmake --build build --target all
```

Or using Docker (recommended):

```cmd
scripts\cli\Build.cmd
```

## Configuration

Module configuration file: `conf/BossBountySystem.conf.dist`

Copy to `conf/BossBountySystem.conf` and customize:

```ini
[BossBountySystem]
Enabled = 1
BountyRotationHours = 24
MaxActiveBounties = 5
```

## Usage

### In-Game

**Finding Bounties:**
- Locate the Bounty Board NPC (entry 90000) in major cities
- Interact to view active bounties and modifiers

**Defeating Bounty Bosses:**
- Travel to bounty boss location
- Boss will have enhanced abilities based on modifiers
- Defeat to earn bounty tokens and chance at unique items

**Vendor:**
- Find Bounty Vendor NPC (entry 90001)
- Spend bounty tokens on exclusive rewards

### GM Commands

```
.bounty reload     - Reload bounty configuration
.bounty refresh    - Force refresh active bounties
.bounty info       - Display current system status
```

## Unique Items Reference

See `docs/UNIQUE-ITEMS-REFERENCE.md` for complete list of all bounty items (99004-99018) with stats and drop sources.

**Item Categories:**
- 4 Epic Weapons (2H Mace, 2H Axe, Dagger, 1H Mace)
- 2 Armor Pieces (Plate Chest, Cloth Shoulders)
- 2 Trinkets (Haste, Tank)
- 3 Consumables (Flask, Teleport Scroll, Power Elixir)
- 1 Cosmetic (Tabard)
- 2 Vendor Special (Reroll Token, Gamble Box)
- 1 Legendary Box

## Documentation

- **PRD.md** - Product Requirements Document
- **docs/00-OVERVIEW.md** - System architecture overview
- **docs/01-DATABASE-SCHEMA.md** - Database schema documentation
- **docs/02-CONTENT-REFERENCE.md** - Boss pools and modifier reference
- **docs/UNIQUE-ITEMS-REFERENCE.md** - Complete item list
- **docs/ITEM_ID_SOLUTION_ANALYSIS.md** - Client DBC vs server-side solutions
- **docs/WORKLOG.md** - Development history and lessons learned

## Development

See `docs/epics/` for detailed epic and task breakdowns.

**Active Development Areas:**
- Core foundation (EPIC-01) - ✅ Complete
- Modifier system (EPIC-02) - ✅ Complete
- Boss integration (EPIC-03) - ✅ Complete
- NPC and UI (EPIC-04) - ✅ Complete
- Unique items (EPIC-05) - ⚠️ Requires client DBC patch

## Troubleshooting

### Items Show "?" Texture

**Problem:** Custom items (99004-99018) display as "?" in bags

**Cause:** Client does not have Item.dbc entries for these IDs

**Solution:** Install client DBC patch (see "DBC Patch Options" above)

### Items Cannot Be Equipped

**Problem:** Right-click does nothing, cannot equip items

**Cause:** Same as above - client-side validation failure

**Solution:** Install client DBC patch

### Bounty Boss Not Spawning

**Problem:** Bounty system active but bosses not appearing

**Possible causes:**
1. Boss not spawned in world (check `creature` table)
2. Bounty rotation not triggered (check `bounty_active_bosses` table)
3. Configuration disabled (check `BossBountySystem.conf`)

**Debug:**
```sql
-- Check active bounties
SELECT * FROM bounty_active_bosses;

-- Check boss pool
SELECT * FROM bounty_boss_pool WHERE enabled = 1;

-- Manually trigger rotation
UPDATE bounty_config SET last_rotation = DATE_SUB(NOW(), INTERVAL 25 HOUR);
```

## License

This module follows the same license as AzerothCore (GNU AGPL v3).

## Credits

- Item models use existing Blizzard assets (Sulfuras, Shadowmourne, etc.)
- Boss pools based on WotLK 3.3.5a content
- Module architecture follows AzerothCore standards

## Support

For issues, questions, or contributions:
- Check `docs/WORKLOG.md` for known issues and solutions
- Review `docs/ITEM_ID_SOLUTION_ANALYSIS.md` for DBC implementation details
- Consult AzerothCore documentation for module development

## Version History

**v1.0** (2025-10-28)
- Initial release
- 15 unique bounty items (requires client DBC)
- Dynamic modifier system
- Boss pool covering all WotLK dungeons and raids
- NPC vendor and bounty board
- Comprehensive documentation

---

**Last Updated:** 2025-10-28
