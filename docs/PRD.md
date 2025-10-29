# PRD #64: Boss Bounty System

**Product Requirements Document**

---

## 1. Overview

### 1.1 The Fantasy

You log in and see the bounty board: "**[BOUNTY] Ragnaros - ENRAGED + FORTIFIED + SPLITTING - 40 Tokens**". Your friend messages you: "Dude, we HAVE to try this. The loot is insane." You teleport to Molten Core, walk in, and Ragnaros is GLOWING with a red aura and a skull above his head. The fight is brutal - he hits twice as hard, has triple health, and spawns a clone at 50% HP. But when you finally kill him? THREE epic drops instead of one, a pile of 40 bounty tokens, and a special "Bounty: Flamebound Executioner" axe that only drops from bounty bosses.

**That's the experience we're building.**

### 1.2 Core Loop

1. Check bounty board → See bosses with modifiers and rewards
2. Prepare (consumables, group composition, strategy)
3. Fight dramatically harder version of boss
4. **Get showered with loot** - more drops, better quality, exclusive items
5. Spend bounty tokens at vendor for unique gear
6. Hunt more bounties

### 1.3 Goals

-   **Make boss farming exciting again** - Even Onyxia becomes thrilling with modifiers
-   **High risk, high reward** - Every modifier = exponentially better loot
-   **Create "fish stories"** - "We barely survived 5-modifier Lich King!"
-   **Reward system** - Tokens let you eventually BUY the item you want

---

## 2. Player Experience

### 2.1 The Bounty Board

**Location:** Major cities (Orgrimmar, Stormwind) - Big dramatic billboard

**What Players See:**

```
╔══════════════════════ DAILY BOUNTIES ══════════════════════╗
║                                                             ║
║  [BOUNTY] Onyxia                                           ║
║  Modifiers: ENRAGED (+100% damage)                         ║
║             SHIELDED (Periodic immunity)                   ║
║  Reward: 15 Tokens | Guaranteed 2 Epic Drops              ║
║  Bonus Loot: Exclusive Bounty Items                        ║
║                                                             ║
║  [BOUNTY] Yogg-Saron                                       ║
║  Modifiers: SPLITTING (Spawns copy at 50%)                 ║
║             CHAOTIC (Random abilities)                     ║
║             REGENERATING (Heals out of combat)             ║
║  Reward: 40 Tokens | Guaranteed 3 Epic Drops              ║
║  Bonus: Access to Legendary Loot Pool                      ║
║                                                             ║
║  [...5 more daily bounties...]                             ║
║                                                             ║
╠═══════════════════ WEEKLY MOST WANTED ═════════════════════╣
║                                                             ║
║  [MOST WANTED] The Lich King                               ║
║  Modifiers: ENRAGED | FORTIFIED | REFLECTING | VAMPIRIC   ║
║             LIGHTNING-TOUCHED | UNSTOPPABLE                ║
║  Reward: 150 Tokens | 5 Guaranteed Epics                  ║
║  Special: Guaranteed Legendary Drop                        ║
║  Status: Not yet defeated this week                        ║
║                                                             ║
╚═════════════════════════════════════════════════════════════╝
```

**NPC Interaction:**

-   "Which bounty interests you, champion?"
-   Click boss → See detailed modifier descriptions
-   "Teleport me there" option (30 min cooldown)
-   "Show me the bounty vendor" → Opens shop
-   "My bounty stats" → Shows your kills, tokens earned

### 2.2 The Hunt

**Visual Indicators:**

-   Boss has **glowing aura** matching modifier theme (red = enraged, blue = shielded, etc.)
-   **Skull icon** floats above boss nameplate
-   Boss name shows: **"[BOUNTY] Ragnaros"**
-   Modifier icons displayed when you target boss

**Combat Experience:**

**Example: 2-Modifier Boss (Enraged + Shielded)**

-   Boss hits HARD - your tank is panicking
-   Every 30 seconds boss becomes immune for 5 seconds
-   You need to time burst damage between shield phases
-   Healer is chugging mana potions
-   Finally kill it → **Rush of excitement**

**Example: 3-Modifier Boss (Fortified + Splitting + Chaos)**

-   Boss has 300% HP - this is a marathon
-   At 50%, spawns a FULL CLONE
-   Boss randomly uses abilities from OTHER bosses (Yogg tentacles during Onyxia fight?!)
-   15-minute epic battle
-   Victory feels EARNED

**Server Announcement When Killed:**

```
[Server]: PlayerName and their group have defeated [BOUNTY] The Lich King with 6 MODIFIERS! (Enraged, Fortified, Reflecting, Vampiric, Lightning-Touched, Unstoppable)
```

Everyone on the server knows you did something INSANE.

### 2.3 The Rewards

**Immediate Loot:**

-   **More items drop** - 2-modifier boss drops 3 items instead of 1
-   **Better quality** - Higher chance for epics with affixes
-   **Bounty tokens** - Currency in your currency tab
-   **Exclusive items** - Some items ONLY drop from bounty bosses

**Opening the Loot:**

```
[Loot: Ragnaros]
- Perdition's Blade (Epic)
- Drillborer Disk (Epic) - WITH 2 AFFIXES!
- Bounty: Flameheart Ring (NEW ITEM)
- 40x Bounty Token
- Sulfuras, Hand of Ragnaros (LEGENDARY - HOLY SHIT!)
```

**Post-Kill High:**

-   Your bags are FULL
-   Friend says "BRO that ring is INSANE"
-   You have enough tokens to buy something from vendor
-   Achievement unlocked: "Bounty Hunter - Kill 10 bounty bosses"

---

## 3. Content Design

### 3.1 Boss Modifiers (What They Feel Like)

**ENRAGED (Common)**

-   **Experience:** "OH GOD HE ONE-SHOT THE TANK"
-   **Mechanics:** Boss hits way harder and faster
-   **Counter-play:** Better gear, defensive cooldowns, kiting
-   **Reward Multiplier:** 2x

**FORTIFIED (Common)**

-   **Experience:** "This fight is taking FOREVER"
-   **Mechanics:** 3x health, more armor
-   **Counter-play:** Sustained DPS, mana management, don't run out of consumables
-   **Reward Multiplier:** 2x

**SHIELDED (Common)**

-   **Experience:** "Stop DPS! He's immune!"
-   **Mechanics:** 5-second immunity shield every 30 seconds
-   **Counter-play:** Timing burst windows, saving cooldowns
-   **Reward Multiplier:** 2x

**SPLITTING (Uncommon)**

-   **Experience:** "THERE'S TWO OF THEM NOW?!"
-   **Mechanics:** At 50% HP, spawns clone with 50% stats
-   **Counter-play:** AoE, crowd control on clone, focus fire
-   **Reward Multiplier:** 3x

**REGENERATING (Uncommon)**

-   **Experience:** "He's healing back to full! BURN HIM!"
-   **Mechanics:** Heals 2% HP/sec when not in combat
-   **Counter-play:** Constant pressure, no wipes or resets
-   **Reward Multiplier:** 3x

**REFLECTING (Uncommon)**

-   **Experience:** "Why am I taking damage?! ...oh"
-   **Mechanics:** 30% of damage reflected to attacker
-   **Counter-play:** Healers focus on DPS, defensive stats matter
-   **Reward Multiplier:** 3x

**VAMPIRIC (Uncommon)**

-   **Experience:** "He's healing faster than we're damaging!"
-   **Mechanics:** Boss heals for 20% of damage dealt
-   **Counter-play:** Burst damage, healing reduction effects, interrupt heals
-   **Reward Multiplier:** 3x

**CHAOTIC (Rare)**

-   **Experience:** "Wait, why is he using YOGG abilities?!"
-   **Mechanics:** Boss randomly casts abilities from other boss encounters
-   **Counter-play:** Adapt on the fly, expect anything
-   **Reward Multiplier:** 4x

**LIGHTNING-TOUCHED (Rare)**

-   **Experience:** "SPREAD OUT! Chain lightning!"
-   **Mechanics:** Casts chain lightning every 10 seconds hitting whole group
-   **Counter-play:** Positioning, nature resistance, interrupts
-   **Reward Multiplier:** 4x

**UNSTOPPABLE (Rare)**

-   **Experience:** "My stun didn't work... nothing works..."
-   **Mechanics:** Immune to ALL crowd control
-   **Counter-play:** Pure DPS and healing, can't cheese mechanics
-   **Reward Multiplier:** 5x

### 3.2 Bounty Rewards - Exclusive Items

**Philosophy:** Use existing item models from the client but create NEW items with unique stats/names/affixes

**Bounty Weapon Series (Reuse existing models, new stats):**

1. **"Bounty: Flamebound Executioner"**

    - Model: Reuse Sulfuras appearance
    - Stats: 2H Mace, DPS appropriate for level, +STR/STA
    - Special: Equip: Chance on hit to deal fire damage (proc)
    - Only drops from Fire-themed bounty bosses (Ragnaros, etc.)
    - Has 2 guaranteed affixes from affix system

2. **"Bounty: Frostbite Cleaver"**

    - Model: Reuse existing blue-glowing axe
    - Stats: 2H Axe, DPS, +STR/Crit
    - Special: Equip: Attacks slow target by 20% for 5 sec
    - Drops from Frost-themed bounty bosses (Sapphiron, etc.)

3. **"Bounty: Shadow's Whisper"**

    - Model: Reuse dark/purple dagger model
    - Stats: 1H Dagger, +AGI/AP
    - Special: Equip: Increases stealth detection and movement speed in stealth
    - Drops from Shadow-themed bosses (Yogg, C'thun, etc.)

4. **"Bounty: Lightbringer's Wrath"**
    - Model: Reuse paladin-style hammer
    - Stats: 1H Mace, +INT/SP
    - Special: Healing spells have chance to grant HoT
    - Drops from Undead bounty bosses (Lich King, Anub, etc.)

**Bounty Armor Series:**

5. **"Bounty: Dragonheart Chestguard"**

    - Model: Reuse dragon-themed chest model (multiple exist)
    - Stats: Plate chest, +STR/STA, sockets
    - Special: Equip: +Fire resistance, Chance when hit to breathe fire
    - Drops from Dragon bounty bosses

6. **"Bounty: Voidwalker's Mantle"**
    - Model: Reuse purple/void shoulder model
    - Stats: Cloth shoulders, +INT/SP
    - Special: Equip: Shadow spells cost 5% less mana
    - Drops from Void/Old God bounty bosses

**Bounty Trinkets (Most flexible - any icon works):**

7. **"Bounty Token of the Enraged"**

    - Model/Icon: Use existing trinket icon
    - Effect: Use - Gain 20% haste for 20 seconds (2 min CD)
    - Drops from bosses with Enraged modifier

8. **"Bounty Mark of the Fortified"**
    - Model/Icon: Use shield icon
    - Effect: Passive +Stamina, Use - Gain damage shield (2 min CD)
    - Drops from bosses with Fortified modifier

**Bounty Consumables:**

9. **"Bounty Hunter's Flask"** (Stack of 5)

    - Model: Use existing flask model, different icon color
    - Effect: +100 all stats for 2 hours, persists through death
    - Purchase from bounty vendor: 10 tokens

10. **"Emergency Bounty Scroll"** (3 charges)

    - Model: Use scroll model
    - Effect: Teleport group to entrance of last bounty boss killed
    - Purchase: 15 tokens

11. **"Bounty Power Elixir"** (1 use)
    - Model: Reuse elixir model
    - Effect: +50% damage for 30 seconds, NO cooldown restrictions during buff
    - Purchase: 20 tokens
    - For clutch moments in hard bounty fights

**Cosmetic Rewards:**

12. **"Bounty Hunter's Tabard"**

    -   Model: Existing tabard with skull icon
    -   Requirement: Kill 100 bounty bosses
    -   Shows you're a veteran

13. **Titles:**
    -   "the Bounty Hunter" - Kill 50 bounty bosses
    -   "the Most Wanted" - Kill Weekly boss 10 times
    -   "Apex Predator" - Kill a boss with 5+ modifiers

### 3.3 Bounty Vendor Rewards

**Bounty Vendor Location:** Next to bounty board in capitals

**Vendor Inventory (Token Costs):**

**Weapons & Armor:**

-   Guaranteed Epic weapon of your choice (any slot) - **80 tokens**
-   Guaranteed Epic armor piece (specific slot) - **60 tokens**
-   Random Epic with 2 affixes - **100 tokens**
-   Choice of Bounty unique weapon (from list above) - **150 tokens**

**Consumables:**

-   Bounty Hunter's Flask (x5) - **10 tokens**
-   Emergency Bounty Scroll (x3) - **15 tokens**
-   Bounty Power Elixir (x1) - **20 tokens**
-   Supreme Mana Potion (x20) - **5 tokens**
-   Supreme Healing Potion (x20) - **5 tokens**

**Reroll Items (Gambling):**

-   Affix Reroll Token - Reroll ONE affix on an item - **25 tokens**
-   Chaos Gamble Box - Random quality item (can be insane or trash) - **30 tokens**

**Convenience:**

-   Dungeon Teleport Tome - Reset teleport cooldown - **5 tokens**
-   Raid Repair Kit - Automatically repairs all gear - **3 tokens**

**Cosmetics:**

-   Bounty Hunter's Tabard - **50 tokens**
-   Glowing Weapon Enchant (various colors) - **40 tokens** each
-   Bounty Hunter Pet - **100 tokens**

**Long-Term Goals:**

-   "Bounty Legendary Box" - Guaranteed legendary item - **500 tokens**
-   This gives casual players a path to legendaries through token grinding

### 3.4 Boss Selection Pool

**Dungeon Bosses (Daily Bounty Pool):**

-   Stratholme: Baron Rivendare
-   Scholomance: Darkmaster Gandling
-   UBRS: General Drakkisath
-   BRD: Emperor Dagran Thaurissan
-   All Heroic dungeon final bosses

**Raid Bosses (Daily + Weekly Pool):**

-   MC: Ragnaros, Majordomo
-   BWL: Nefarian, Chromaggus
-   AQ40: C'Thun, Twin Emperors
-   Naxx: Kel'Thuzad, Sapphiron, 4 Horsemen
-   Ulduar: Yogg-Saron, Mimiron, Thorim
-   ICC: Lich King, Sindragosa, Blood Princes

**World Bosses (Apex Bounties - Optional):**

-   Azuregos
-   Lord Kazzak
-   Emeriss, Lethon, Taerar, Ysondre (Green Dragons)

---

## 4. System Flow

### 4.1 Daily Bounties

**Reset Time:** 3 AM server time (configurable)

**Selection Process:**

-   System randomly picks 7 bosses (5 dungeon, 2 raid)
-   Each boss gets 1-3 modifiers (weighted random)
-   Modifiers persist for 24 hours
-   Token rewards scale with modifier count

**Player Flow:**

1. Log in, check bounty board
2. "Oh nice, Ragnaros has 2 modifiers today"
3. Gather friends or use companion bots
4. Teleport to MC (or fly there)
5. Fight buffed Ragnaros
6. Claim rewards
7. Repeat with other bounties or farm this one multiple times

**Why Daily Reset:**

-   Creates routine: "Log in, check bounties, hunt"
-   Variety: Different bosses each day
-   FOMO: "Rag with good modifiers today!"
-   Social: "Anyone want to do bounties tonight?"

### 4.2 Weekly "Most Wanted"

**Reset Time:** Tuesday, 3 AM server time (configurable)

**Selection Process:**

-   System picks ONE major raid boss
-   Gets 4-6 modifiers (HARD)
-   Resets weekly
-   First kill gets server announcement
-   Unlimited kills per week but each player only gets token reward once

**Player Experience:**

-   This is THE weekly challenge
-   Coordinate with friends
-   Prepare heavily (consumables, strategy)
-   Multiple attempts expected
-   Victory is glorious
-   Server-wide recognition

**Example Weekly Boss:**

```
[MOST WANTED] The Lich King
Modifiers:
- ENRAGED (+100% damage)
- FORTIFIED (+200% HP)
- REFLECTING (30% damage reflection)
- VAMPIRIC (heals 20% of damage)
- LIGHTNING-TOUCHED (chain lightning)
- UNSTOPPABLE (immune to CC)

Reward:
- 150 Bounty Tokens (once per week per player)
- 5 Guaranteed Epic drops
- Guaranteed Legendary from LK loot table
- Exclusive cosmetic: Glowing Frostmourne Illusion (1% drop)

Current Week Status:
- 0 kills
- First kill this week will be announced server-wide!
```

### 4.3 Scaling & Balance

**Modifier Stacking:**

-   1 modifier = 2x difficulty, 2x loot quality
-   2 modifiers = 3x difficulty, 4x loot quality
-   3 modifiers = 5x difficulty, 8x loot quality
-   4+ modifiers = Exponential (for Weekly boss)

**Token Rewards:**

-   1 modifier = 5 tokens
-   2 modifiers = 15 tokens
-   3 modifiers = 40 tokens
-   4 modifiers = 80 tokens
-   5+ modifiers = 120+ tokens

**"Difficulty" Definition:**

-   More HP, more damage, new mechanics
-   Should feel HARD but not impossible
-   2-modifier boss = challenging for average group
-   3-modifier boss = requires good group and preparation
-   5+ modifier boss = server challenge, bragging rights

**Solo vs Group:**

-   Solo players can do 1-modifier bosses with bots
-   2+ modifiers encourage grouping
-   Weekly boss essentially requires 3-4 real players (or really good solo player with perfect gear/bots)

---

## 5. Long-Term Engagement

### 5.1 Achievement System

**"Bounty Hunter" Track:**

-   Bounty Novice - Kill 10 bounty bosses
-   Bounty Hunter - Kill 50 bounty bosses
-   Bounty Master - Kill 100 bounty bosses
-   Bounty Legend - Kill 500 bounty bosses

**"High Stakes" Track:**

-   Risk Taker - Kill a 3-modifier boss
-   Thrill Seeker - Kill a 4-modifier boss
-   Death Wish - Kill a 5-modifier boss
-   Suicidal - Kill a 6-modifier boss

**"Weekly Warrior" Track:**

-   Most Wanted I - Kill 1 weekly boss
-   Most Wanted V - Kill 5 weekly bosses
-   Most Wanted X - Kill 10 weekly bosses

**Rewards:**

-   Titles after each tier
-   Small cosmetic rewards
-   Some achievements unlock special vendor items

### 5.2 Leaderboards

**Tracked Stats:**

-   Most bounty bosses killed (all-time)
-   Most bounty bosses killed (this week)
-   Highest modifier count defeated
-   Most tokens earned
-   Fastest bounty kill times

**Display:**

-   In-game command: `.bounty leaderboard`
-   At bounty board NPC
-   Maybe website integration (future)

**Why Leaderboards:**

-   Competition with friends
-   Server recognition
-   Goals to chase
-   "I want to be #1 this week!"

### 5.3 Seasonal Integration

**When Seasons Reset (Feature #12):**

-   Bounty kills reset
-   Leaderboards reset
-   New exclusive bounty items added to vendor
-   Themed modifiers (e.g., "Frozen" theme = all modifiers ice-themed)

**Season Rewards:**

-   Top bounty hunter each season gets exclusive cosmetic
-   Season-specific bounty items
-   "Season 1 Bounty Hunter" title

---

## 6. Success Metrics

### 6.1 Player Engagement

-   Are players checking bounty board daily?
-   How many bounty bosses killed per day?
-   Are players grouping for bounties?
-   Token economy healthy? (People earning and spending)

### 6.2 Fun Factor

-   "This boss is impossible!" → Adjust modifiers
-   "This boss is too easy!" → Add more modifier combinations
-   "The rewards aren't worth it!" → Buff token rewards or vendor items
-   "I love bounty hunting!" → Success!

### 6.3 Balance Check

-   Are certain modifiers never selected (too easy/hard)?
-   Are certain bosses avoided (not worth the effort)?
-   Are tokens inflating or scarce?
-   Is weekly boss being killed consistently?

---

## 7. Implementation Phases

### Phase 1: Core System (Week 1)

-   Database tables for bounties, modifiers, tokens
-   Daily bounty rotation system
-   Basic 5-6 modifiers implemented
-   Bounty board NPC
-   Token currency

### Phase 2: Boss Integration (Week 2)

-   Hook boss deaths to check for bounty status
-   Apply modifiers to bosses on spawn
-   Visual indicators (nameplate, aura)
-   Reward distribution (tokens, extra loot)
-   Server announcements

### Phase 3: Vendor & Rewards (Week 2-3)

-   Bounty vendor NPC
-   Create 10-15 unique bounty items (reuse models)
-   Consumables for purchase
-   Affix reroll system integration

### Phase 4: Weekly Boss (Week 3)

-   Weekly "Most Wanted" rotation
-   4-6 modifier combination system
-   First-kill tracking
-   Legendary reward guarantee

### Phase 5: Polish (Week 4)

-   Achievement integration
-   Leaderboards
-   Balance tuning
-   Player feedback iteration

---

## 8. Open Questions

1. **Should bounty bosses give normal loot PLUS bounty rewards, or ONLY bounty loot?**

    - Recommendation: Both - Normal drops + bonus rolls + tokens

2. **Can players fight non-bounty version of same boss for normal loot?**

    - Recommendation: Yes - Bounty is opt-in by entering that day

3. **Should Weekly boss lock to one kill per week per player or unlimited?**

    - Recommendation: Unlimited kills, but token reward only once per week per player

4. **What if no one can kill Weekly boss?**

    - Recommendation: It rolls over to next week with same modifiers (escalates FOMO)

5. **Should world bosses have bounties?**

    - Recommendation: Optional "Apex Bounties" that rotate every 6 hours

6. **How many tokens for typical legendary item?**
    - Recommendation: 500 tokens = ~12-15 weeks of casual play or 3-4 weeks of hardcore farming

---

## 9. Player Stories (Success Scenarios)

### Story 1: The Casual Player

Sarah logs in once a week. She checks bounty board, sees a 1-modifier dungeon boss. She teleports there with her companion bots, kills it in 20 minutes, gets 5 tokens and a decent epic. After 10 weeks, she has 50 tokens and buys her first bounty weapon. She feels accomplished.

### Story 2: The Hardcore Player

Mike logs in daily. He hunts ALL 7 daily bounties. He earns 100+ tokens per week. He's saving for the 500-token legendary box. Meanwhile, he buys consumables and reroll tokens to perfect his gear. He's #3 on the leaderboard and wants #1.

### Story 3: The Group

Three friends coordinate to tackle the Weekly Most Wanted. It takes them 5 attempts over 3 days. On the 5th attempt, they nail the strategy, and barely win. Server announcement goes out. They each get 150 tokens, legendaries, and bragging rights. They screenshot it. Best gaming moment this month.

### Story 4: The Achievement Hunter

Alex doesn't care about loot - he wants titles. He systematically kills every bounty boss, working toward "Bounty Master" title. He attempts increasingly difficult modifier combinations just for the achievement. When he finally kills a 6-modifier boss, he gets "Suicidal" title and wears it proudly.

---

**Document Version:** 1.0  
**Last Updated:** 2025-10-26  
**Focus:** Player experience, content design, reward structure  
**Status:** Ready for Implementation Planning
