# Boss Bounty System - Implementation Overview

**Module:** mod-boss-bounty
**Version:** 1.0.0
**Last Updated:** 2025-10-26

---

## Project Summary

The Boss Bounty System transforms regular boss encounters into high-reward challenges by applying random combat modifiers. Players hunt empowered bosses for enhanced loot and Bounty Tokens, which can be exchanged for exclusive gear at bounty vendors.

---

## Implementation Approach

### Content Reuse Strategy
✅ **100% existing client assets** - No custom models, textures, or patches required
✅ **Existing boss creature entries** - Hook into current encounters
✅ **Existing item displayIDs** - Reuse legendary/epic weapon models
✅ **Existing spell visuals** - Reference spell effects for auras

### Technical Architecture
- **Module-based**: Self-contained in `modules/mod-boss-bounty/`
- **Database-driven**: Boss pool managed via SQL, no code changes to add/remove bosses
- **Hook-based**: Uses AzerothCore script hooks (CreatureScript, PlayerScript, WorldScript)
- **Configuration-first**: All balance values in `.conf` file

### Database Strategy
- **acore_world**: Static data (boss pool, modifiers, items, NPCs)
- **acore_characters**: Player progression (tokens, stats, kills)
- **Entry ID Ranges**:
  - Items: 60000-60020
  - NPCs: 60021-60024
  - Custom Spells: 60100-60150 (if needed)

---

## Epic Breakdown (9 Epics)

| Epic | Title | Phase | Priority | Est. Days |
|------|-------|-------|----------|-----------|
| EPIC-01 | Core Foundation | Phase 1 | Critical | 3 days |
| EPIC-02 | Modifier System | Phase 1-2 | Critical | 4 days |
| EPIC-03 | Boss Integration | Phase 2 | Critical | 3 days |
| EPIC-04 | Bounty Board NPC | Phase 2 | High | 2 days |
| EPIC-05 | Token System | Phase 2 | High | 2 days |
| EPIC-06 | Bounty Vendor | Phase 3 | High | 3 days |
| EPIC-07 | Weekly Most Wanted | Phase 4 | Medium | 2 days |
| EPIC-08 | Achievements & Leaderboards | Phase 5 | Low | 3 days |
| EPIC-09 | GM Commands & Tools | All | High | 2 days |

**Total Estimated Timeline:** 24 development days (~5 weeks with testing/iteration)

---

## Key Design Decisions

### 1. Boss Pool Management
**Decision:** Database-driven with GM commands
**Rationale:** Easy to add/remove bosses without code changes or restarts
**Implementation:** `bounty_boss_pool` table + `.bounty boss add/remove` commands

### 2. Modifier Application
**Decision:** Apply modifiers on creature spawn, not on template modification
**Rationale:** Doesn't affect non-bounty spawns; allows same boss to be normal or bounty
**Implementation:** CreatureScript::OnSpawn hook checks active bounties

### 3. Token Currency
**Decision:** Store as item in bags + database balance tracking
**Rationale:** Visible to players, integrates with existing inventory system
**Implementation:** Item entry 60000 + `character_bounty_tokens` table

### 4. Loot Enhancement
**Decision:** Extra loot rolls on existing loot table, not replacement
**Rationale:** Preserves normal loot, adds bonus; cleaner integration
**Implementation:** Multiple `GenerateLoot()` calls with quality boost

### 5. Visual Indicators
**Decision:** Nameplate prefix + spell auras (no client modification)
**Rationale:** Works with vanilla client, clear visual distinction
**Implementation:** `SetName("[BOUNTY] Boss")` + `AddAura(visualSpellId)`

### 6. Weekly Boss
**Decision:** Token reward once per week per player, kills unlimited
**Rationale:** Prevents token farming, allows practice runs
**Implementation:** `last_weekly_claim` timestamp check

---

## Content Reuse Reference

### Boss Creature Entries
See: `docs/02-CONTENT-REFERENCE.md` section "Boss Creature Entries"

**Summary:**
- 15+ raid/dungeon bosses with exact creature entry IDs
- World bosses: Azuregos (6109), Lord Kazzak (12397)
- All entries validated against `creature_template` table

### Item Display IDs
See: `docs/02-CONTENT-REFERENCE.md` section "Item Display IDs"

**Summary:**
- Legendary models: Sulfuras (29698), Shadowmourne (65153), Thunderfury (30606)
- Epic armor models: Various display IDs from existing items
- Trinket icons: Darkmoon Cards, raid trinkets

### Spell Visual Effects
See: `docs/02-CONTENT-REFERENCE.md` section "Spell References"

**Summary:**
- Chain Lightning: 74622
- Immunity mechanics: Divine Shield/Ice Block systems
- Custom auras will reference these visual IDs

---

## Module File Structure

```
modules/mod-boss-bounty/
├── CMakeLists.txt
├── conf/
│   └── BossBounty.conf.dist
├── data/sql/
│   ├── db_world/
│   │   ├── bounty_tables.sql
│   │   ├── bounty_boss_pool.sql
│   │   ├── bounty_modifiers.sql
│   │   ├── bounty_items.sql
│   │   └── bounty_npcs.sql
│   └── db_characters/
│       └── bounty_character_tables.sql
├── src/
│   ├── BountyMgr.h / .cpp
│   ├── BountyModifier.h / .cpp
│   ├── Modifiers/
│   │   ├── EnragedModifier.cpp
│   │   ├── FortifiedModifier.cpp
│   │   ├── ShieldedModifier.cpp
│   │   ├── SplittingModifier.cpp
│   │   ├── RegeneratingModifier.cpp
│   │   ├── ReflectingModifier.cpp
│   │   ├── VampiricModifier.cpp
│   │   ├── ChaoticModifier.cpp
│   │   ├── LightningTouchedModifier.cpp
│   │   └── UnstoppableModifier.cpp
│   ├── BountyCreatureScript.cpp
│   ├── BountyPlayerScript.cpp
│   ├── BountyWorldScript.cpp
│   ├── BountyCommandScript.cpp
│   ├── BountyBoardGossip.cpp
│   ├── BountyVendorScript.cpp
│   └── ModEntry.cpp
└── docs/
    ├── 00-OVERVIEW.md (this file)
    ├── 01-DATABASE-SCHEMA.md
    ├── 02-CONTENT-REFERENCE.md
    └── epics/ (see below)
```

---

## Implementation Sequence

### Week 1: Foundation (Phase 1)
1. Database schema
2. BountyMgr singleton
3. Configuration loading
4. Daily rotation logic
5. Basic modifiers (Enraged, Fortified)

### Week 2: Boss Hooks (Phase 2)
1. CreatureScript hooks
2. Modifier application on spawn
3. Death rewards (tokens + loot)
4. Bounty Board NPC
5. Token currency system

### Week 3: Vendor & Items (Phase 3)
1. Create 13+ bounty items
2. Bounty Vendor NPC
3. Token-based purchasing
4. Remaining modifiers (Chaotic, etc.)

### Week 4: Weekly Boss (Phase 4)
1. Weekly rotation
2. First-kill tracking
3. Server announcements
4. Legendary guarantees

### Week 5: Polish (Phase 5)
1. Achievement integration
2. Leaderboards
3. GM commands refinement
4. Balance testing
5. Bug fixes

---

## Testing Strategy

### Unit Testing
- Rotation algorithm (verify correct boss selection)
- Modifier application (verify stat changes)
- Token distribution (verify correct amounts)
- Loot generation (verify extra rolls)

### Integration Testing
- Boss spawn → modifier applied → visual indicators present
- Boss kill → tokens awarded → loot enhanced
- Vendor purchase → tokens deducted → item received
- Daily reset → new bounties generated

### Balance Testing
- 1-modifier boss: Completable by average player with bots
- 2-modifier boss: Challenging but fair
- 3+ modifier boss: Requires good gear/skill/group
- Weekly boss: Server-level challenge

### Edge Cases
- Boss dies before modifiers applied (spawn timing)
- Player disconnects during bounty kill
- Token overflow (INT limits)
- Multiple bounty kills simultaneously

---

## Success Criteria

### MVP (Minimum Viable Product)
✅ Daily bounty rotation functional
✅ 5 basic modifiers working (Enraged, Fortified, Shielded, Splitting, Regenerating)
✅ Bounty Board NPC displays active bounties
✅ Tokens awarded and storable
✅ Bounty Vendor sells at least 5 items
✅ Boss management via GM commands

### Full Launch
✅ All 10 modifiers implemented
✅ Weekly Most Wanted boss
✅ 13+ unique bounty items
✅ Achievements and titles
✅ Leaderboards functional
✅ Server announcements for major kills
✅ Balanced and tested at all modifier levels

---

## Dependencies

### External Systems
- **Affix System** (if exists): Bounty items can have affixes
- **Achievement System**: Required for EPIC-08
- **Currency System**: Token storage (custom implementation)

### Code Dependencies
- AzerothCore master branch
- C++17 compiler
- MySQL 8.4+ (for JSON support if used)

### Optional Dependencies
- **mod-playerbots**: For solo testing bounties
- **mod-fortress** or similar: Example of existing module patterns

---

## Risks & Mitigations

| Risk | Impact | Probability | Mitigation |
|------|--------|-------------|------------|
| Chaotic modifier too complex | High | Medium | Implement as final modifier; use simple spell pool |
| Loot quality scaling unclear | Medium | High | Define clear math: extra rolls + % boost per modifier |
| Performance issues with frequent DB queries | Medium | Low | Cache active bounties in memory; only query on reset |
| Balance: modifiers too easy/hard | High | Medium | Make all values configurable; iterate based on testing |
| Clone spawning (Splitting) buggy | Medium | Low | Use existing SummonCreature() API; reference other cloning bosses |

---

## Next Steps

1. ✅ Review and approve epic structure
2. → Implement EPIC-01 (Core Foundation)
3. → Implement EPIC-02 (Modifier System)
4. → Continue sequential implementation
5. → Iterate on balance based on testing

---

**Ready for implementation!** See individual epic folders for detailed task breakdowns.
