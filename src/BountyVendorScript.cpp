/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
 * Copyright (C) 2025+ Boss Bounty System
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "BountyVendorScript.h"
#include "BountyMgr.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "Creature.h"
#include "Item.h"
#include "ObjectMgr.h"
#include "Chat.h"

constexpr uint32 BOUNTY_TOKEN_ITEM = 99001;
constexpr uint32 ITEMS_PER_PAGE = 18; // Safe limit: 18 items + 4 UI elements + navigation = ~25 total (well under 32)

// Gossip action constants
constexpr uint32 GOSSIP_ACTION_PAGE_START = 1000;
constexpr uint32 GOSSIP_ACTION_NEXT_PAGE = 2000;
constexpr uint32 GOSSIP_ACTION_PREV_PAGE = 2001;

// Vendor item structure: {itemId, tokenCost}
struct BountyVendorItem
{
    uint32 itemId;
    uint32 tokenCost;
};

// Define all vendor items with their costs
static const std::vector<BountyVendorItem> VENDOR_ITEMS = {
    // ===== UNIQUE BOUNTY CONSUMABLES (10-20 tokens) =====
    {99012, 10},  // Bounty Hunter's Flask (x5) - +100 all stats, 2hr, persists death
    {99013, 15},  // Emergency Bounty Scroll - Teleport to last bounty boss
    {99014, 20},  // Bounty Power Elixir - +50% damage 30sec, no CD restrictions

    // Standard Consumables (5-10 tokens)
    {33448, 5},   // Runic Mana Potion x20
    {33447, 5},   // Runic Healing Potion x20
    {46376, 10},  // Flask of the Frost Wyrm
    {46377, 10},  // Flask of Endless Rage
    {46378, 10},  // Flask of Pure Mojo
    {46379, 10},  // Flask of Stoneblood

    // ===== VENDOR SPECIAL ITEMS (25-30 tokens) =====
    {99016, 25},  // Affix Reroll Token - Reroll ONE affix on item
    {99017, 30},  // Chaos Gamble Box - Random quality (can be great or trash)

    // Basic Materials (25 tokens)
    {36910, 25},  // Titanium Ore x20
    {36860, 25},  // Eternal Fire x10
    {35624, 25},  // Eternal Earth x10

    // ===== COSMETIC REWARDS (50 tokens) =====
    {99015, 50},  // Bounty Hunter's Tabard - Shows veteran status

    // Rare Gems (50 tokens)
    {36918, 50},  // Scarlet Ruby
    {36917, 50},  // Autumn's Glow
    {36920, 50},  // Sky Sapphire
    {34052, 50},  // Dream Shard x10

    // ===== UNIQUE BOUNTY TRINKETS (80 tokens) =====
    {99010, 80},  // Bounty Token of the Enraged - Use: +20% haste 20sec
    {99011, 80},  // Bounty Mark of the Fortified - Use: Damage shield

    // Valuable Materials (100 tokens)
    {34057, 100}, // Abyss Crystal x5
    {47556, 100}, // Crusader Orb

    // ===== UNIQUE BOUNTY WEAPONS (150 tokens) =====
    {99004, 150}, // Bounty: Flamebound Executioner - 2H Mace, fire proc
    {99005, 150}, // Bounty: Frostbite Cleaver - 2H Axe, slow on hit
    {99006, 150}, // Bounty: Shadow's Whisper - Dagger, stealth bonuses
    {99007, 150}, // Bounty: Lightbringer's Wrath - 1H Mace, healing HoT proc

    // Epic Gems (150 tokens)
    {36919, 150}, // Cardinal Ruby
    {36922, 150}, // King's Amber
    {36925, 150}, // Majestic Zircon
    {36923, 150}, // Dreadstone
    {36927, 150}, // Eye of Zul
    {36921, 150}, // Ametrine
    {49040, 150}, // Jeeves

    // ===== UNIQUE BOUNTY ARMOR (180 tokens) =====
    {99008, 180}, // Bounty: Dragonheart Chestguard - Plate chest, fire res, fire breath proc
    {99009, 180}, // Bounty: Voidwalker's Mantle - Cloth shoulders, -5% shadow mana cost

    // Premium Items (200-300 tokens)
    {49908, 200}, // Primordial Saronite
    {41508, 200}, // Mechano-Hog
    {49426, 300}, // Emblem of Frost x5
    {44234, 300}, // Traveler's Tundra Mammoth

    // ===== LEGENDARY GOAL (500 tokens) =====
    {99018, 500}, // Bounty Legendary Box - Guaranteed legendary item
};

bool BountyVendorScript::OnGossipHello(Player* player, Creature* creature)
{
    if (!sBountyMgr || !sBountyMgr->IsEnabled())
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "The bounty system is currently disabled.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    ShowPage(player, creature, 0);
    return true;
}

bool BountyVendorScript::OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
{
    if (!player || !creature)
    {
        return false;
    }

    ClearGossipMenuFor(player);

    // Handle page navigation
    if (action >= GOSSIP_ACTION_PAGE_START && action < GOSSIP_ACTION_PAGE_START + 1000)
    {
        uint32 page = action - GOSSIP_ACTION_PAGE_START;
        ShowPage(player, creature, page);
        return true;
    }

    if (action == GOSSIP_ACTION_NEXT_PAGE)
    {
        // Extract page from last interaction (we'll pass it properly)
        ShowPage(player, creature, 1); // This should be improved with state tracking
        return true;
    }

    if (action == GOSSIP_ACTION_PREV_PAGE)
    {
        ShowPage(player, creature, 0);
        return true;
    }

    // Handle purchases (action >= GOSSIP_ACTION_BUY_START)
    if (action >= GOSSIP_ACTION_BUY_START && action < GOSSIP_ACTION_BUY_START + 1000)
    {
        uint32 index = action - GOSSIP_ACTION_BUY_START;
        if (index < VENDOR_ITEMS.size())
        {
            const BountyVendorItem& item = VENDOR_ITEMS[index];
            PurchaseItem(player, item.itemId, item.tokenCost);
            // Return to the same page (simplified: return to page 0)
            ShowPage(player, creature, index / ITEMS_PER_PAGE);
        }
        return true;
    }

    CloseGossipMenuFor(player);
    return true;
}

void BountyVendorScript::ShowPage(Player* player, Creature* creature, uint32 page)
{
    if (!player || !creature)
    {
        return;
    }

    // Count tokens
    uint32 tokenCount = player->GetItemCount(BOUNTY_TOKEN_ITEM);

    // Calculate pagination
    uint32 totalItems = static_cast<uint32>(VENDOR_ITEMS.size());
    uint32 totalPages = (totalItems + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;

    // Bounds check
    if (page >= totalPages)
    {
        page = 0;
    }

    uint32 startIndex = page * ITEMS_PER_PAGE;
    uint32 endIndex = std::min(startIndex + ITEMS_PER_PAGE, totalItems);

    // Header
    AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG, "|cff8B0000[BOUNTY VENDOR]|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "You have |cffFFD700" + std::to_string(tokenCount) + " Bounty Tokens|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Page " + std::to_string(page + 1) + " of " + std::to_string(totalPages), GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Show items for this page
    for (uint32 i = startIndex; i < endIndex; ++i)
    {
        const BountyVendorItem& vendorItem = VENDOR_ITEMS[i];
        const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(vendorItem.itemId);

        if (!itemTemplate)
        {
            continue; // Skip invalid items
        }

        std::string itemName = itemTemplate->Name1;
        std::string costColor = tokenCount >= vendorItem.tokenCost ? "|cff00FF00" : "|cffFF0000";
        std::string displayText = itemName + " - " + costColor + std::to_string(vendorItem.tokenCost) + " tokens|r";

        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, displayText, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_BUY_START + i);
    }

    // Navigation
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    if (page > 0)
    {
        AddGossipItemFor(player, GOSSIP_ICON_TALK, "<< Previous Page", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_PAGE_START + (page - 1));
    }

    if (page < totalPages - 1)
    {
        AddGossipItemFor(player, GOSSIP_ICON_TALK, "Next Page >>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_PAGE_START + (page + 1));
    }

    SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
}

bool BountyVendorScript::PurchaseItem(Player* player, uint32 itemId, uint32 tokenCost)
{
    if (!player)
    {
        return false;
    }

    // Check if player has enough tokens
    uint32 playerTokens = player->GetItemCount(BOUNTY_TOKEN_ITEM);
    if (playerTokens < tokenCost)
    {
        ChatHandler(player->GetSession()).PSendSysMessage("You need %u Bounty Tokens to purchase this item.", tokenCost);
        return false;
    }

    // Validate item exists
    const ItemTemplate* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
    if (!itemTemplate)
    {
        ChatHandler(player->GetSession()).PSendSysMessage("Error: Item does not exist.");
        return false;
    }

    // Remove tokens
    player->DestroyItemCount(BOUNTY_TOKEN_ITEM, tokenCost, true);

    // Give item
    if (player->AddItem(itemId, 1))
    {
        std::string itemName = itemTemplate->Name1;
        ChatHandler(player->GetSession()).PSendSysMessage("You purchased %s for %u Bounty Tokens!", itemName.c_str(), tokenCost);
        return true;
    }
    else
    {
        // Inventory full - refund tokens
        player->AddItem(BOUNTY_TOKEN_ITEM, tokenCost);
        ChatHandler(player->GetSession()).PSendSysMessage("Your inventory is full!");
        return false;
    }
}

void AddSC_BountyVendorScript()
{
    new BountyVendorScript();
}
