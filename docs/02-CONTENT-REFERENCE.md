# Boss Bounty System - Content Reference

**Version:** 1.0.0
**Last Updated:** 2025-10-26

This document contains **exact IDs** for all reusable game content verified against the database.

---

## Boss Creature Entries

All entries verified from `creature_template` table on 2025-10-26.

### Dungeon Bosses

| Boss Name | Entry | Location | Tier |
|-----------|-------|----------|------|
| Baron Rivendare | `10440` | Stratholme | 1 |
| Darkmaster Gandling | `1853` | Scholomance | 1 |
| General Drakkisath | `10363` | UBRS | 1 |
| Emperor Dagran Thaurissan | `9019` | BRD | 1 |

**SQL for Initial Population:**
```sql
INSERT INTO bounty_boss_pool (entry, name, type, tier, min_modifiers, max_modifiers, weight, enabled) VALUES
(10440, 'Baron Rivendare', 'dungeon', 1, 1, 2, 100, 1),
(1853, 'Darkmaster Gandling', 'dungeon', 1, 1, 2, 100, 1),
(10363, 'General Drakkisath', 'dungeon', 1, 1, 2, 100, 1),
(9019, 'Emperor Dagran Thaurissan', 'dungeon', 1, 1, 2, 100, 1);
```

---

### Raid Bosses

| Boss Name | Entry | Raid | Tier |
|-----------|-------|------|------|
| Ragnaros | `11502` | Molten Core | 3 |
| Majordomo Executus | `12018` | Molten Core | 3 |
| Onyxia | `10184` | Onyxia's Lair | 2 |
| Nefarian | `11583` | BWL | 3 |
| Chromaggus | `14020` | BWL | 3 |
| C'Thun | `15727` | AQ40 | 4 |
| Kel'Thuzad | `15990` | Naxxramas | 4 |
| Sapphiron | `15989` | Naxxramas | 4 |
| Yogg-Saron | `33288` | Ulduar | 5 |
| Mimiron | `33350` | Ulduar | 5 |
| Thorim | `32865` | Ulduar | 5 |
| Sindragosa | `36853` | ICC | 5 |

**SQL for Initial Population:**
```sql
INSERT INTO bounty_boss_pool (entry, name, type, tier, min_modifiers, max_modifiers, weight, enabled) VALUES
-- Molten Core
(11502, 'Ragnaros', 'raid', 3, 1, 3, 100, 1),
(12018, 'Majordomo Executus', 'raid', 3, 1, 3, 100, 1),
-- Onyxia's Lair
(10184, 'Onyxia', 'raid', 2, 1, 3, 100, 1),
-- BWL
(11583, 'Nefarian', 'raid', 3, 1, 3, 100, 1),
(14020, 'Chromaggus', 'raid', 3, 1, 3, 100, 1),
-- AQ40
(15727, 'C''Thun', 'raid', 4, 2, 4, 80, 1),
-- Naxxramas
(15990, 'Kel''Thuzad', 'raid', 4, 2, 4, 80, 1),
(15989, 'Sapphiron', 'raid', 4, 2, 4, 80, 1),
-- Ulduar
(33288, 'Yogg-Saron', 'raid', 5, 2, 5, 60, 1),
(33350, 'Mimiron', 'raid', 5, 2, 5, 60, 1),
(32865, 'Thorim', 'raid', 5, 2, 5, 60, 1),
-- ICC
(36853, 'Sindragosa', 'raid', 5, 3, 6, 40, 1);
```

**Note:** The Lich King is not listed (would need specific entry lookup for 10/25N/H variants)

---

### World Bosses

| Boss Name | Entry | Location | Tier |
|-----------|-------|----------|------|
| Azuregos | `6109` | Azshara | 2 |
| Lord Kazzak | `12397` | Blasted Lands | 2 |

**SQL for Initial Population:**
```sql
INSERT INTO bounty_boss_pool (entry, name, type, tier, min_modifiers, max_modifiers, weight, enabled) VALUES
(6109, 'Azuregos', 'world', 2, 1, 3, 50, 1),
(12397, 'Lord Kazzak', 'world', 2, 1, 3, 50, 1);
```

---

## Item Display IDs

All entries verified from `item_template` table on 2025-10-26.

### Legendary Weapon Models (for Bounty Weapons)

| Model Source | Entry | DisplayID | Type | Notes |
|--------------|-------|-----------|------|-------|
| Sulfuras, Hand of Ragnaros | 17182 | `29698` | 2H Mace | Fire-themed |
| Shadowmourne | 49623 | `65153` | 2H Axe | Frost-themed |
| Thunderfury | 19019 | `30606` | 1H Sword | Lightning-themed |
| Frostmourne | 33475 | `46609` | 2H Sword | Death/Frost-themed |

**Usage Example:**
```sql
-- Bounty: Flamebound Executioner (reuses Sulfuras model)
INSERT INTO item_template (entry, name, displayid, Quality, class, subclass, InventoryType, ...) VALUES
(60001, 'Bounty: Flamebound Executioner', 29698, 4, 2, 5, 17, ...);
```

---

### Epic Weapon Models (Alternative Options)

| Model Name | Entry | DisplayID | Type |
|------------|-------|-----------|------|
| Runeblade of Baron Rivendare | 13505 | `24166` | 2H Sword |
| Brain Hacker | 1263 | `22215` | 2H Axe |
| Fiery War Axe | 870 | `33458` | 2H Axe |
| Krol Blade | 2244 | `8090` | 1H Sword |
| Nightblade | 1982 | `20191` | 2H Sword |
| Shadowblade | 2163 | `20291` | 1H Dagger |
| Sul'thraze the Lasher | 9372 | `45946` | 2H Sword |

---

### Armor Models

**Plate Chests:**
| Model Name | Entry | DisplayID |
|------------|-------|-----------|
| Breastplate of the Chromatic Flight | 12895 | `28335` |
| Invulnerable Mail | 12641 | `25748` |
| Breastplate of Bloodthirst | 12757 | `23200` |

**Helms:**
| Model Name | Entry | DisplayID |
|------------|-------|-----------|
| Lionheart Helm | 12640 | `22920` |
| Circle of Flame | 11808 | `28268` |
| Eye of Flame | 3075 | `15322` |

**Shoulders:**
| Model Name | Entry | DisplayID | Theme |
|------------|-------|-----------|-------|
| (Various cloth shoulders) | Multiple | `16676`, `23199` | Shadow/Void |

**Trinket Icons:**
| Model Name | Entry | DisplayID | Theme |
|------------|-------|-----------|-------|
| Lifestone | 833 | `22978` | Generic |
| Shard of the Scale | 17064 | `26374` | Dragon |
| Shard of the Flame | 17082 | `29722` | Fire |
| Talisman of Ephemeral Power | 18820 | `31287` | Arcane |
| Darkmoon Card: Heroism | 19287 | `31768` | Generic |
| Darkmoon Card: Blue Dragon | 19288 | `31769` | Magic |
| Darkmoon Card: Maelstrom | 19289 | `31770` | Nature |

---

## Bounty Items - Implemented Entries

**Entry Range:** 99001-99018 (all items created and applied to database)

### Currency

| Entry | Name | DisplayID | Notes | Status |
|-------|------|-----------|-------|--------|
| 99001 | Bounty Token | `51306` | Currency item, soulbound, stackable (200) | ✅ Created |

---

### Weapons

| Entry | Name | DisplayID | Source Model | Type | Item Level | Status |
|-------|------|-----------|--------------|------|------------|--------|
| 99004 | Bounty: Flamebound Executioner | `50047` | Sulfuras | 2H Mace | 264 | ✅ Created |
| 99005 | Bounty: Frostbite Cleaver | `43838` | Glorenzelg (blue axe) | 2H Axe | 264 | ✅ Created |
| 99006 | Bounty: Shadow's Whisper | `51517` | Purple/shadow dagger | Dagger | 264 | ✅ Created |
| 99007 | Bounty: Lightbringer's Wrath | `50737` | Paladin hammer | 1H Mace | 264 | ✅ Created |

---

### Armor

| Entry | Name | DisplayID | Source Model | Slot | Item Level | Status |
|-------|------|-----------|--------------|------|------------|--------|
| 99008 | Bounty: Dragonheart Chestguard | `51295` | Dragon-themed chest | Plate Chest | 264 | ✅ Created |
| 99009 | Bounty: Voidwalker's Mantle | `51290` | Purple/void shoulders | Cloth Shoulders | 264 | ✅ Created |

---

### Trinkets

| Entry | Name | DisplayID | Source Icon | Effect | Item Level | Status |
|-------|------|-----------|-------------|--------|------------|--------|
| 99010 | Bounty Token of the Enraged | `51313` | Trinket icon | Use: +20% haste 20sec (2 min CD) | 264 | ✅ Created |
| 99011 | Bounty Mark of the Fortified | `51312` | Shield icon | Use: Damage shield (2 min CD) | 264 | ✅ Created |

---

### Consumables

| Entry | Name | DisplayID | Type | Effect | Token Cost | Status |
|-------|------|-----------|------|--------|------------|--------|
| 99012 | Bounty Hunter's Flask | `51307` | Flask | +100 all stats, 2hr, persists death | 10 (x5) | ✅ Created |
| 99013 | Emergency Bounty Scroll | `51308` | Scroll | Teleport to last bounty boss | 15 | ✅ Created |
| 99014 | Bounty Power Elixir | `51309` | Elixir | +50% damage 30sec, no CD restrictions | 20 | ✅ Created |

---

### Cosmetics

| Entry | Name | DisplayID | Type | Token Cost | Status |
|-------|------|-----------|------|------------|--------|
| 99015 | Bounty Hunter's Tabard | `45722` | Tabard (skull icon) | 50 | ✅ Created |

---

### Vendor Special Items

| Entry | Name | DisplayID | Type | Effect | Token Cost | Status |
|-------|------|-----------|------|--------|------------|--------|
| 99016 | Affix Reroll Token | `51311` | Token/coin | Reroll ONE affix on item | 25 | ✅ Created |
| 99017 | Chaos Gamble Box | `51314` | Chest/box | Random quality item (great or trash) | 30 | ✅ Created |
| 99018 | Bounty Legendary Box | `51315` | Epic chest | Guaranteed legendary item (long-term goal) | 500 | ✅ Created |

---

### Implementation Notes

- **All items created:** 2025-10-27
- **SQL file:** `modules/boss-bounty-system/data/sql/db-world/base/bounty_unique_items.sql`
- **Vendor integration:** Items added to `BountyVendorScript.cpp` vendor inventory
- **Quality:** Weapons/armor/trinkets are Epic (quality 4), ilvl 264 (ICC-level)
- **Display IDs:** All use existing WoW client models (no DBC edits required)

---

## Spell IDs for Modifier Mechanics

All entries verified from `spell_dbc` table on 2025-10-26.

### Visual Effects

| Effect | Spell ID | Spell Name | Usage |
|--------|----------|------------|-------|
| Chain Lightning | `74622` | Chain Lightning | LIGHTNING-TOUCHED modifier |
| Frenzy (visual) | `19515` | Frenzy | ENRAGED modifier aura |

### Immunity Mechanics (Reference Only)

| Mechanic | Spell ID | Spell Name | Usage |
|----------|----------|------------|-------|
| Divine Shield | `61988` | Divine Shield Exclude Aura | SHIELDED modifier (immunity logic) |
| Ice Block | `30132` | Despawn Ice Block | SHIELDED modifier (visual reference) |

### Custom Spells to Create

| Modifier | Spell Entry | Purpose | Visual Reference |
|----------|-------------|---------|------------------|
| ENRAGED | 60101 | Apply damage/speed buff | Red glow aura |
| FORTIFIED | 60102 | Apply health/armor buff | Stone skin effect |
| SHIELDED | 60103 | Periodic immunity aura | Ice block visual |
| REFLECTING | 60104 | Damage reflection aura | Mirror/shield visual |
| VAMPIRIC | 60105 | Lifesteal proc | Purple drain visual |
| REGENERATING | 60106 | OOC heal trigger | Green heal aura |

**Note:** Custom spells will be inserted via `spell_dbc` or handled via script-based mechanics

---

## NPC Entries

**Entry Range:** 60021-60024

### Bounty Board NPCs

| Entry | Name | Model | Location |
|-------|------|-------|----------|
| 60021 | Bounty Board Master | (Guard model) | Orgrimmar |
| 60022 | Bounty Board Master | (Guard model) | Stormwind |

**Spawn Locations:**
- Orgrimmar: Valley of Strength, near flight master (coordinates TBD)
- Stormwind: Trade District, near bank (coordinates TBD)

```sql
INSERT INTO creature_template (entry, modelid1, name, subname, minlevel, maxlevel, faction, npcflag, ScriptName) VALUES
(60021, 4258, 'Bounty Board Master', 'Bounty Contracts', 80, 80, 85, 1, 'npc_bounty_board'), -- Horde
(60022, 1303, 'Bounty Board Master', 'Bounty Contracts', 80, 80, 11, 1, 'npc_bounty_board'); -- Alliance
```

---

### Bounty Vendor NPCs

| Entry | Name | Model | Location |
|-------|------|-------|----------|
| 60023 | Bounty Vendor | (Merchant model) | Orgrimmar (next to Bounty Board) |
| 60024 | Bounty Vendor | (Merchant model) | Stormwind (next to Bounty Board) |

```sql
INSERT INTO creature_template (entry, modelid1, name, subname, minlevel, maxlevel, faction, npcflag, ScriptName) VALUES
(60023, 3581, 'Bounty Vendor', 'Exotic Goods', 80, 80, 85, 128, 'npc_bounty_vendor'), -- Horde
(60024, 3561, 'Bounty Vendor', 'Exotic Goods', 80, 80, 11, 128, 'npc_bounty_vendor'); -- Alliance
```

---

## Configuration Values

**File:** `conf/BossBounty.conf.dist`

### System Settings
```ini
[BountySystem]
Enable = 1
DailyResetHour = 3
WeeklyResetDay = 2  # 0=Sunday, 1=Monday, 2=Tuesday, etc.
DailyBountyCount = 7
DailyDungeonBossCount = 5
DailyRaidBossCount = 2
```

### Reward Scaling
```ini
[BountyRewards]
# Token rewards per modifier count [1, 2, 3, 4, 5, 6+]
TokensPerModifier = 5,15,40,80,120,150

# Extra loot rolls per modifier count
ExtraLootMultiplier = 1,2,3,5,7,10

# Quality boost chance per modifier (%)
QualityBoostPctPerModifier = 15

# Bounty-exclusive item drop chance per modifier (%)
ExclusiveItemChancePctPerModifier = 10
```

### Modifier Balance
```ini
[BountyModifiers.Enraged]
Enable = 1
DamagePct = 100  # +100% damage
AttackSpeedPct = 20  # +20% attack speed

[BountyModifiers.Fortified]
Enable = 1
HealthPct = 200  # +200% HP
ArmorPct = 50  # +50% armor

[BountyModifiers.Shielded]
Enable = 1
ImmunityDurationMs = 5000  # 5 seconds
ImmunityIntervalMs = 30000  # Every 30 seconds

[BountyModifiers.Splitting]
Enable = 1
TriggerHealthPct = 50  # Clone spawns at 50% HP
CloneHealthPct = 50  # Clone has 50% of original HP
CloneDamagePct = 50  # Clone deals 50% damage

[BountyModifiers.Regenerating]
Enable = 1
HealPctPerSecond = 2  # 2% HP/sec out of combat

[BountyModifiers.Reflecting]
Enable = 1
ReflectDamagePct = 30  # 30% damage reflected

[BountyModifiers.Vampiric]
Enable = 1
HealPctOfDamage = 20  # Heals 20% of damage dealt

[BountyModifiers.Chaotic]
Enable = 1
SpellPoolSize = 10  # Number of random spells
CastIntervalMs = 15000  # Cast every 15 seconds

[BountyModifiers.LightningTouched]
Enable = 1
ChainLightningDamage = 5000  # Base damage
ChainLightningTargets = 5  # Max targets
CastIntervalMs = 10000  # Every 10 seconds

[BountyModifiers.Unstoppable]
Enable = 1
# No config needed - just sets immunity flags
```

---

## Item Stat Budget Reference

**Item Level:** 200-226 (WotLK heroic dungeon to ICC normal range)
**Required Level:** 70-80

### Weapon DPS Targets (ilvl 200)
- 1H: ~300-350 DPS
- 2H: ~400-500 DPS
- Dagger: ~200-250 DPS

### Armor Stats (ilvl 200, Epic)
- Primary Stat: 80-120
- Secondary Stat: 100-150
- Stamina: 120-180

### Trinket Effects
- On-use: ~30-45sec duration, 2min cooldown
- Passive: ~50-80 stat value
- Proc: ~10-15% proc chance, 10-15sec duration

---

## GM Command Reference

**Format:** `.bounty <subcommand> [args]`

### Boss Management
```
.bounty boss add <entry> <name> <type> [tier] [min_mod] [max_mod]
.bounty boss remove <entry>
.bounty boss enable <entry>
.bounty boss disable <entry>
.bounty boss list [type]
.bounty boss info <entry>
```

### Bounty Control
```
.bounty refresh daily    # Force regenerate daily bounties
.bounty refresh weekly   # Force regenerate weekly bounty
.bounty show daily       # Display current daily bounties
.bounty show weekly      # Display current weekly bounty
```

### Player Management
```
.bounty tokens <player> [amount]     # View or set player tokens
.bounty stats <player>               # View player bounty stats
.bounty award <player> <amount>      # Award tokens to player
.bounty reset <player>               # Reset player weekly claim
```

### Testing
```
.bounty test spawn <entry> <modifiers>   # Spawn boss with specific modifiers (e.g., "1,3,5")
.bounty test kill <entry>                # Simulate bounty boss kill for self
.bounty test loot <modifierCount>        # Test loot generation with X modifiers
```

---

## Next Steps

1. ✅ Content reference complete
2. → Use these IDs in SQL creation scripts
3. → Reference in C++ code (BountyMgr constants)
4. → Validate all IDs before deployment

**See EPIC-01, EPIC-02, and EPIC-03 for implementation tasks using these IDs.**
