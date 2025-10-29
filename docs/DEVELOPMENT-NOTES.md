# Boss Bounty System - Defensive Programming Guide

**Purpose:** Document defensive programming patterns used throughout the module to prevent bugs, crashes, and exploits.

---

## Critical Fixes Applied

### 1. Gossip Menu Overflow (CRITICAL - Assertion Failure)

**Bug:** `ASSERTION FAILED: _menuItems.size() <= GOSSIP_MAX_MENU_ITEMS`

**Root Cause:**
- Vendor script was adding 40+ items to a single gossip menu
- AzerothCore limit is `GOSSIP_MAX_MENU_ITEMS` (typically 32)
- Exceeded limit caused assertion failure and server crash

**Fix Applied:**
- Implemented pagination system in `BountyVendorScript.cpp`
- Max 18 items per page + 4 UI elements + navigation = ~25 total (safely under limit)
- Added bounds checking for page numbers
- **File:** `modules/boss-bounty-system/src/BountyVendorScript.cpp` (lines 29, 174-235)

**Code Pattern:**
```cpp
constexpr uint32 ITEMS_PER_PAGE = 18; // Safe limit

void ShowPage(Player* player, Creature* creature, uint32 page)
{
    uint32 totalItems = static_cast<uint32>(VENDOR_ITEMS.size());
    uint32 totalPages = (totalItems + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;

    // Bounds check
    if (page >= totalPages)
    {
        page = 0;
    }

    uint32 startIndex = page * ITEMS_PER_PAGE;
    uint32 endIndex = std::min(startIndex + ITEMS_PER_PAGE, totalItems);

    // Add items for this page only
    for (uint32 i = startIndex; i < endIndex; ++i)
    {
        // ...
    }
}
```

---

### 2. Bounty Refresh Exploit (CRITICAL - Infinite Rewards)

**Bug:** Players could get infinite rewards by running `.bounty refresh` while boss corpse existed

**Root Cause:**
- Loot script tracked processed deaths by creature GUID only
- `.bounty refresh` cleared tracking
- Dead corpses remained in world for ~5 minutes
- After refresh, script would reward same corpse again

**Fix Applied:**
- Added per-player reward tracking map
- Tracks `pair<player GUID, creature entry>` → prevents same player getting rewards twice for same boss
- **File:** `modules/boss-bounty-system/src/BountyLootScript.cpp` (lines 39-49, 318-329, 222-233)

**Code Pattern:**
```cpp
// Track which players have been rewarded for which bounty bosses
static std::unordered_map<std::pair<ObjectGuid, uint32>, bool, PairHash> g_playerBountyRewards;

// Before giving rewards:
std::pair<ObjectGuid, uint32> rewardKey = {player->GetGUID(), creature->GetEntry()};
if (g_playerBountyRewards.find(rewardKey) != g_playerBountyRewards.end())
{
    continue; // Already rewarded
}
g_playerBountyRewards[rewardKey] = true; // Mark as rewarded
```

---

### 3. Bounty Board Overflow (CRITICAL - Potential Assertion Failure)

**Bug:** `ShowBountyDetails()` displayed all modifiers without limit, risking gossip overflow

**Root Cause:**
- Bounty board details loop displayed ALL modifiers for a bounty (lines 172-188)
- If a bounty had 20+ modifiers, would exceed `GOSSIP_MAX_MENU_ITEMS` limit
- Total items: 12 base items + unlimited modifiers
- Would cause same assertion failure as vendor overflow

**Fix Applied:**
- Added `MAX_MODIFIERS_DISPLAY` constant (15 modifiers max)
- Added bounds checking for modifier display loop (lines 237-238)
- Shows warning if modifiers truncated: "(+X more modifiers hidden)"
- Added `MAX_DAILY_BOUNTIES_DISPLAY` constant (7 bounties max)
- Added null checks for player, creature, sBountyMgr in all methods
- **File:** `modules/boss-bounty-system/src/BountyBoardScript.cpp` (lines 27-28, 32-36, 51-55, 116-125, 141, 196-205, 237-263)

**Code Pattern:**
```cpp
constexpr uint32 MAX_MODIFIERS_DISPLAY = 15;       // Max modifiers to show per bounty

void ShowBountyDetails(Player* player, Creature* creature, uint32 creatureEntry)
{
    // Null checks
    if (!player || !creature || !sBountyMgr)
    {
        return;
    }

    // ... header items (7 items)

    // Modifiers - CRITICAL: Limit to prevent overflow
    size_t modifierCount = bounty->modifierIds.size();
    size_t displayCount = std::min(modifierCount, static_cast<size_t>(MAX_MODIFIERS_DISPLAY));

    for (size_t i = 0; i < displayCount; ++i)
    {
        // ... display modifier
    }

    // Show warning if truncated
    if (modifierCount > MAX_MODIFIERS_DISPLAY)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT,
            "|cffFF0000(+" + std::to_string(modifierCount - MAX_MODIFIERS_DISPLAY) + " more modifiers hidden)|r",
            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    }

    // ... rewards and back button (5 items)
    // Total: 7 + 1 + 15 + 1 + 5 = 29 items (safely under 32)
}
```

---

## Defensive Programming Patterns

### Pattern 1: Null Pointer Checks

**Always check pointers before use:**

```cpp
bool BountyVendorScript::OnGossipHello(Player* player, Creature* creature)
{
    // Check both parameters
    if (!player || !creature)
    {
        return false;
    }

    // Check singletons
    if (!sBountyMgr || !sBountyMgr->IsEnabled())
    {
        return true;
    }

    // ...
}
```

**Applied in:**
- `BountyVendorScript.cpp` (lines 115, 128, 176, 239)
- `BountyBoardScript.cpp` (lines 32-36, 51-55, 116-125, 196-205)
- `BountyLootScript.cpp` (lines 62, 128, 287)

---

### Pattern 2: Bounds Checking

**Always validate array/vector indices:**

```cpp
uint32 index = action - GOSSIP_ACTION_BUY_START;
if (index < VENDOR_ITEMS.size())  // Bounds check
{
    const BountyVendorItem& item = VENDOR_ITEMS[index];
    PurchaseItem(player, item.itemId, item.tokenCost);
}
```

**Applied in:**
- `BountyVendorScript.cpp` (line 160, 189)
- `BountyBoardScript.cpp` (lines 141, 237-238 - limits daily bounties and modifiers)

---

### Pattern 3: Item Template Validation

**Always validate items exist before use:**

```cpp
const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
if (!itemTemplate)
{
    ChatHandler(player->GetSession()).PSendSysMessage("Error: Item does not exist.");
    return false;
}
```

**Applied in:**
- `BountyVendorScript.cpp` (lines 207, 253)

---

### Pattern 4: Transaction Rollback on Failure

**Refund resources if operation fails:**

```cpp
// Remove tokens
player->DestroyItemCount(BOUNTY_TOKEN_ITEM, tokenCost, true);

// Give item
if (player->AddItem(itemId, 1))
{
    // Success
    return true;
}
else
{
    // REFUND tokens on failure
    player->AddItem(BOUNTY_TOKEN_ITEM, tokenCost);
    ChatHandler(player->GetSession()).PSendSysMessage("Your inventory is full!");
    return false;
}
```

**Applied in:**
- `BountyVendorScript.cpp` (lines 261-276)
- `BountyLootScript.cpp` (lines 177-178)

---

### Pattern 5: Gossip Item Count Limits

**Never exceed GOSSIP_MAX_MENU_ITEMS (typically 32):**

**Safe Limits:**
- Main menu with list: Max 25 items total (header + items + navigation)
- Use pagination for large lists
- Count ALL gossip items including headers, spacers, navigation

**Calculation Example:**
```
Header items: 4
Items per page: 18
Navigation: 2 (prev/next)
Spacers: 1
Total: 25 (safely under 32)
```

---

### Pattern 6: SQL Injection Prevention

**Use parameterized queries (format strings), never string concatenation:**

**SAFE:**
```cpp
WorldDatabase.Query("SELECT * FROM bounty_loot_pools WHERE modifier_min <= {} AND modifier_max >= {}", modCount, modCount);
```

**UNSAFE (DO NOT USE):**
```cpp
// NEVER DO THIS:
std::string query = "SELECT * FROM bounty_loot_pools WHERE modifier_min <= " + std::to_string(modCount);
WorldDatabase.Query(query.c_str());
```

**Applied in:**
- `BountyLootScript.cpp` (lines 120-126) - Uses parameterized query

---

### Pattern 7: Static Data Validation

**Skip invalid items in loops instead of crashing:**

```cpp
for (uint32 i = startIndex; i < endIndex; ++i)
{
    const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(vendorItem.itemId);

    if (!itemTemplate)
    {
        continue; // Skip invalid items instead of crashing
    }

    // ... use itemTemplate safely
}
```

**Applied in:**
- `BountyVendorScript.cpp` (lines 207-212)

---

## Remaining TODOs

### High Priority

1. ~~**Add null checks to BountyBoardScript.cpp**~~ ✅ COMPLETED
   - ~~Check `player` and `creature` in all methods~~
   - ~~Check `sBountyMgr` before use~~

2. ~~**Add bounds checking to BountyBoardScript.cpp**~~ ✅ COMPLETED
   - ~~Limit max daily bounties shown (safety cap at 7)~~
   - ~~Limit max modifiers shown in details (safety cap at 15)~~

3. ~~**Audit BountyLootScript.cpp**~~ ✅ COMPLETED
   - ~~Add null checks for `sBountyMgr` in all methods~~
   - ~~Validate creature pointer before use~~

4. **Audit BountyMgr.cpp**
   - Add bounds checking for modifier generation
   - Validate boss pool isn't empty before selection

### Medium Priority

5. **Add input validation to command scripts**
   - Validate entry IDs are non-zero and reasonable
   - Validate string inputs for SQL queries

6. **Add error logging**
   - Log when items fail to create
   - Log when gossip menus exceed safe limits
   - Log when database queries fail

### Low Priority

7. **Add config value validation**
   - Ensure daily bounty count doesn't exceed safe gossip limits
   - Ensure modifier counts are within reasonable ranges
   - Validate token costs are positive

---

## Testing Checklist

### Before Every Build

- [ ] Count maximum gossip items in each menu (must be < 32)
- [ ] Test with invalid item IDs
- [ ] Test with null player/creature pointers (if possible)
- [ ] Test exploit: kill boss, refresh, check no double rewards
- [ ] Test vendor pagination works correctly
- [ ] Test inventory full scenarios

### After Config Changes

- [ ] Verify daily bounty count doesn't exceed gossip limit
- [ ] Verify modifier count doesn't cause overflow in board details
- [ ] Test with extreme values (0, max uint32, negative)

---

## Code Review Guidelines

### Before Committing Any Change

1. **Null Check:** Does this code dereference pointers? Are they checked?
2. **Bounds Check:** Does this code index arrays/vectors? Is index validated?
3. **Gossip Count:** Does this add gossip items? Count total items (must be < 32)
4. **SQL Injection:** Does this query DB? Is it parameterized?
5. **Transaction Safety:** If operation fails, are resources refunded/cleaned up?

---

## Examples of Defensive Patterns in Module

### Good Example: Vendor Purchase with Full Safety

```cpp
bool BountyVendorScript::PurchaseItem(Player* player, uint32 itemId, uint32 tokenCost)
{
    if (!player)  // 1. Null check
    {
        return false;
    }

    uint32 playerTokens = player->GetItemCount(BOUNTY_TOKEN_ITEM);
    if (playerTokens < tokenCost)  // 2. Resource validation
    {
        ChatHandler(player->GetSession()).PSendSysMessage("You need %u tokens.", tokenCost);
        return false;
    }

    const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
    if (!itemTemplate)  // 3. Data validation
    {
        ChatHandler(player->GetSession()).PSendSysMessage("Error: Item does not exist.");
        return false;
    }

    player->DestroyItemCount(BOUNTY_TOKEN_ITEM, tokenCost, true);

    if (player->AddItem(itemId, 1))
    {
        ChatHandler(player->GetSession()).PSendSysMessage("Purchased %s!", itemTemplate->Name1.c_str());
        return true;
    }
    else
    {
        player->AddItem(BOUNTY_TOKEN_ITEM, tokenCost);  // 4. Transaction rollback
        ChatHandler(player->GetSession()).PSendSysMessage("Your inventory is full!");
        return false;
    }
}
```

### Good Example: Safe Pagination

```cpp
void ShowPage(Player* player, Creature* creature, uint32 page)
{
    if (!player || !creature)  // 1. Null checks
    {
        return;
    }

    uint32 totalItems = static_cast<uint32>(VENDOR_ITEMS.size());
    uint32 totalPages = (totalItems + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;

    if (page >= totalPages)  // 2. Bounds check
    {
        page = 0;
    }

    uint32 startIndex = page * ITEMS_PER_PAGE;
    uint32 endIndex = std::min(startIndex + ITEMS_PER_PAGE, totalItems);  // 3. Prevent overflow

    // 4. Count items being added (must stay < 32)
    // Header: 4 items
    // Items: max 18
    // Navigation: max 2
    // Spacers: 1
    // Total: ~25 (safe)

    for (uint32 i = startIndex; i < endIndex; ++i)
    {
        const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(VENDOR_ITEMS[i].itemId);

        if (!itemTemplate)  // 5. Skip invalid data
        {
            continue;
        }

        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, displayText, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_BUY_START + i);
    }

    SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
}
```

---

## Summary of Protections Added

| Protection | Files | Status |
|------------|-------|--------|
| Gossip overflow prevention (vendor) | BountyVendorScript.cpp | ✅ Fixed |
| Gossip overflow prevention (board) | BountyBoardScript.cpp | ✅ Fixed |
| Per-player reward tracking | BountyLootScript.cpp | ✅ Fixed |
| Null pointer checks | BountyVendorScript.cpp | ✅ Added |
| Null pointer checks | BountyBoardScript.cpp | ✅ Added |
| Null pointer checks | BountyLootScript.cpp | ✅ Added |
| Bounds checking (pagination) | BountyVendorScript.cpp | ✅ Added |
| Bounds checking (modifiers/bounties) | BountyBoardScript.cpp | ✅ Added |
| Item validation | BountyVendorScript.cpp | ✅ Added |
| Transaction rollback | BountyVendorScript.cpp, BountyLootScript.cpp | ✅ Added |
| SQL injection prevention | BountyLootScript.cpp | ✅ Safe |
| Error logging | All scripts | ⚠️ TODO |

---

**Last Updated:** 2025-10-27
