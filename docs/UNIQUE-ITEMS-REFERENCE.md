# Boss Bounty System - Unique Items Drop Reference

**Last Updated:** 2025-10-28

---

## Quick Summary

- **15 unique items** drop from bounty bosses based on modifier count and boss tier
- Items now use **valid WotLK 3.3.5a display IDs** (fixed "?" texture issue)
- Drop rates scale with difficulty (more modifiers = better loot)
- Higher tier bosses have bonus drop chances

---

## WEAPONS (Items 99004-99007)

**Drop Requirement:** Bounty boss with **7+ modifiers**

| Item ID | Name | Type | Stats | Base Drop | Tier 4+ Bonus | Model |
|---------|------|------|-------|-----------|---------------|-------|
| 99004 | Bounty: Flamebound Executioner | 2H Mace | 520-780 dmg, +140 STR, +120 STA | 6% | +5% (11% total) | Sulfuras |
| 99005 | Bounty: Frostbite Cleaver | 2H Axe | 490-740 dmg, +140 STR, +120 STA | 6% | +5% (11% total) | Shadowmourne |
| 99006 | Bounty: Shadow's Whisper | Dagger | 250-465 dmg, +140 AGI, +280 AP | 6% | +5% (11% total) | Last Laugh |
| 99007 | Bounty: Lightbringer's Wrath | 1H Mace | 180-335 dmg, +140 INT, +320 SP | 6% | +5% (11% total) | Torch of Holy Fire |

**Example:** Kill **Lich King (Tier 5, 8 modifiers)** = 11% chance for each weapon

---

## ARMOR (Items 99008-99009)

**Drop Requirement:** Bounty boss with **8+ modifiers**

| Item ID | Name | Type | Stats | Base Drop | Tier 5 Bonus | Model |
|---------|------|------|-------|-----------|--------------|-------|
| 99008 | Bounty: Dragonheart Chestguard | Plate Chest | 2850 armor, +180 STA, +140 STR | 5% | +10% (15% total) | Lifeforge Breastplate |
| 99009 | Bounty: Voidwalker's Mantle | Cloth Shoulders | 420 armor, +140 INT, +280 SP | 5% | +10% (15% total) | Soot-Covered Mantle |

**Example:** Kill **Yogg-Saron (Tier 5, 10 modifiers)** = 15% chance for each armor piece

---

## TRINKETS (Items 99010-99011)

**Drop Requirement:** Bounty boss with **6+ modifiers**

| Item ID | Name | Type | Stats | Drop Chance | Model |
|---------|------|------|-------|-------------|-------|
| 99010 | Bounty Token of the Enraged | Haste Trinket | +140 Haste, Use: +20% haste 20s (2m CD) | 12% | Phylactery of the Nameless Lich |
| 99011 | Bounty Mark of the Fortified | Tank Trinket | +180 STA, Use: Damage shield (2m CD) | 12% | Corroded Skeleton Key |

**Example:** Kill **Anub'arak (Tier 4, 6 modifiers)** = 12% chance for each trinket

---

## CONSUMABLES (Items 99012-99014)

**Drop Requirement:** Bounty boss with **3-4+ modifiers**

| Item ID | Name | Effect | Stack | Base Drop | Tier 5 Bonus | Model |
|---------|------|--------|-------|-----------|--------------|-------|
| 99012 | Bounty Hunter's Flask | +100 all stats, 2h, persists | 1-3 | 30% | 100% (2-5 stack) | Flask of the North |
| 99013 | Emergency Bounty Scroll | Teleport group to last bounty | 1-2 | 20% | - | Bethor's Scroll |
| 99014 | Bounty Power Elixir | +50% damage 30s, no CD | 1-2 | 25% | - | Endless Healing Potion |

**Example:** Kill **Baron Rivendare (Tier 2, 4 modifiers)** = 25% elixir, 30% flask, 20% scroll

---

## COSMETIC (Item 99015)

**Drop Requirement:** Bounty boss with **5+ modifiers**

| Item ID | Name | Type | Drop Chance | Model |
|---------|------|------|-------------|-------|
| 99015 | Bounty Hunter's Tabard | Cosmetic | 8% | Argent Crusader's Tabard |

---

## VENDOR SPECIAL (Items 99016-99017)

**Drop Requirement:** Bounty boss with **4-5+ modifiers**

| Item ID | Name | Effect | Drop Chance | Requirement | Model |
|---------|------|--------|-------------|-------------|-------|
| 99016 | Affix Reroll Token | Reroll ONE affix on item | 15% | 4+ mods | Primordial Saronite |
| 99017 | Chaos Gamble Box | Random quality (trash to insane) | 10% | 5+ mods | Tiny Titanium Lockbox |

---

## LEGENDARY (Item 99018)

**Drop Requirement:** Bounty boss with **10+ modifiers** (extremely rare)

| Item ID | Name | Effect | Drop Chance | Model |
|---------|------|--------|-------------|-------|
| 99018 | Bounty Legendary Box | Guaranteed legendary item | 2% | Shadow's Edge |

**Note:** Only bosses with 10+ modifiers can drop this. Expect to see it very rarely.

---

## Drop Mechanics

### How Drops Work

1. **Modifier Check:** System checks bounty boss modifier count
2. **Tier Check:** System checks boss tier (0-5)
3. **Loot Roll:** For each eligible item, rolls drop chance
4. **Multiple Drops:** Can get multiple items from one kill
5. **Distribution:** All players in threat list receive loot (or via mail if inventory full)

### Eligibility Formula

```
Item drops IF:
  modifier_count >= item.modifier_min
  AND modifier_count <= item.modifier_max
  AND (boss_tier == item.boss_tier OR item.boss_tier == 0)
```

### Example Scenarios

**Scenario 1: Low Modifier Boss**
- Boss: Baron Rivendare (Tier 2, 3 modifiers)
- Eligible: Consumables only (99012, 99013)
- Expected: 30% flask, 20% scroll

**Scenario 2: Medium Modifier Boss**
- Boss: Archimonde (Tier 4, 7 modifiers)
- Eligible: All weapons (6% base + 5% tier bonus = 11%), trinkets (12%), consumables (30%/20%/25%), tabard (8%), utility (15%/10%)
- Expected: High chance of consumables, decent chance of trinkets, lower chance of weapons

**Scenario 3: High Modifier Boss**
- Boss: Yogg-Saron (Tier 5, 10 modifiers)
- Eligible: ALL items including legendary
- Expected: 100% flask (2-5 stack), 15% armor, 11% weapons, 12% trinkets, 2% legendary

---

## Troubleshooting

### "I'm not getting unique items!"

**Check:**
1. Does the boss have enough modifiers? (Use `.bounty list` to check)
2. Are you in the threat list when boss dies?
3. Is your inventory full? (Check mail for items)

**Example:** Killing a 2-modifier boss won't drop weapons (requires 7+)

### "Items show with ? texture"

**Fixed:** Display IDs were updated on 2025-10-28. If you still see "?":
1. Restart worldserver
2. Clear WoW cache (`Cache/` folder in WoW directory)
3. Relog your character

### "I only see one item type dropping"

**RNG:** Drop rates are percentage-based. You might:
- Get lucky and get multiple rare items in one kill
- Kill 20 bosses and only get consumables
- Average drop rates over ~100 kills

---

## Testing Commands

```bash
# Check current bounties and their modifiers
.bounty list

# Give yourself a specific unique item for testing
.additem 99004  # Flamebound Executioner
.additem 99012  # Bounty Hunter's Flask

# Check loot pools in database
SELECT * FROM bounty_loot_pools WHERE item_entry BETWEEN 99004 AND 99018;
```

---

## Files Modified

- `bounty_unique_items.sql` - Original item definitions
- `bounty_unique_loot_pools.sql` - Drop conditions and rates
- `fix_bounty_item_displayids.sql` - Fixed "?" texture issue (2025-10-28)

---

## Summary Stats

| Category | Count | Avg Drop Rate | Modifier Req |
|----------|-------|---------------|--------------|
| Weapons | 4 | 6-11% | 7+ |
| Armor | 2 | 5-15% | 8+ |
| Trinkets | 2 | 12% | 6+ |
| Consumables | 3 | 20-30% | 3-4+ |
| Cosmetic | 1 | 8% | 5+ |
| Utility | 2 | 10-15% | 4-5+ |
| Legendary | 1 | 2% | 10+ |
| **TOTAL** | **15** | - | - |

---

**Pro Tip:** Farm Tier 5 bosses with 8-10 modifiers for best overall loot chances!
