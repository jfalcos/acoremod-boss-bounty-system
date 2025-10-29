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

#include "BountyBoardScript.h"
#include "BountyMgr.h"
#include "BountyStructs.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "Creature.h"

// Safety limits for gossip menus
constexpr uint32 MAX_DAILY_BOUNTIES_DISPLAY = 7;   // Max daily bounties to show (safe gossip limit)
constexpr uint32 MAX_MODIFIERS_DISPLAY = 15;       // Max modifiers to show per bounty (prevent overflow)

bool BountyBoardScript::OnGossipHello(Player* player, Creature* creature)
{
    // Defensive null checks
    if (!player || !creature)
    {
        return false;
    }

    if (!sBountyMgr || !sBountyMgr->IsEnabled())
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "The bounty system is currently disabled.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    ShowMainMenu(player, creature);
    return true;
}

bool BountyBoardScript::OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
{
    // Defensive null checks
    if (!player || !creature)
    {
        return false;
    }

    ClearGossipMenuFor(player);

    if (action == GOSSIP_ACTION_MAIN_MENU)
    {
        ShowMainMenu(player, creature);
        return true;
    }

    // View daily bounty details (actions 100-106)
    if (action >= GOSSIP_ACTION_VIEW_DAILY_START && action < GOSSIP_ACTION_VIEW_DAILY_START + 7)
    {
        if (!sBountyMgr)
        {
            CloseGossipMenuFor(player);
            return false;
        }

        auto dailyBounties = sBountyMgr->GetActiveDailyBounties();
        uint32 slot = action - GOSSIP_ACTION_VIEW_DAILY_START;

        // Bounds check
        if (slot < dailyBounties.size())
        {
            ShowBountyDetails(player, creature, dailyBounties[slot]->creatureEntry);
        }
        else
        {
            ShowMainMenu(player, creature);
        }
        return true;
    }

    // View weekly bounty details
    if (action == GOSSIP_ACTION_VIEW_WEEKLY)
    {
        if (!sBountyMgr)
        {
            CloseGossipMenuFor(player);
            return false;
        }

        const ActiveBounty* weeklyBounty = sBountyMgr->GetActiveWeeklyBounty();
        if (weeklyBounty)
        {
            ShowBountyDetails(player, creature, weeklyBounty->creatureEntry);
        }
        else
        {
            ShowMainMenu(player, creature);
        }
        return true;
    }

    CloseGossipMenuFor(player);
    return true;
}

void BountyBoardScript::ShowMainMenu(Player* player, Creature* creature)
{
    // Defensive null checks
    if (!player || !creature)
    {
        return;
    }

    if (!sBountyMgr)
    {
        return;
    }

    AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "|cff8B0000[BOUNTY BOARD]|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Show daily bounties
    auto dailyBounties = sBountyMgr->GetActiveDailyBounties();
    if (dailyBounties.empty())
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cff808080[No daily bounties available]|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    }
    else
    {
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "|cff8B4513DAILY BOUNTIES|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

        // Bounds check: limit to MAX_DAILY_BOUNTIES_DISPLAY to prevent gossip overflow
        size_t displayCount = std::min(dailyBounties.size(), static_cast<size_t>(MAX_DAILY_BOUNTIES_DISPLAY));

        for (size_t i = 0; i < displayCount; ++i)
        {
            const ActiveBounty* bounty = dailyBounties[i];
            if (!bounty)
            {
                continue; // Skip null bounties
            }

            const BossEntry* boss = sBountyMgr->GetBossEntry(bounty->creatureEntry);

            if (boss)
            {
                std::string bossInfo = "|cff00008B" + boss->name + "|r - " +
                                      std::to_string(bounty->GetModifierCount()) + " modifiers (" +
                                      std::to_string(bounty->tokenReward) + " tokens)";
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, bossInfo, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_VIEW_DAILY_START + i);
            }
        }

        // If we had to cap the display, show a warning
        if (dailyBounties.size() > MAX_DAILY_BOUNTIES_DISPLAY)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffFF0000(More bounties hidden - see GM)|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        }
    }

    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Show weekly bounty
    const ActiveBounty* weeklyBounty = sBountyMgr->GetActiveWeeklyBounty();
    if (!weeklyBounty)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cff808080[No weekly bounty available]|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    }
    else
    {
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "|cff8B008BWEEKLY BOUNTY|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

        const BossEntry* boss = sBountyMgr->GetBossEntry(weeklyBounty->creatureEntry);
        if (boss)
        {
            std::string bossInfo = "|cff00008B" + boss->name + "|r - " +
                                  std::to_string(weeklyBounty->GetModifierCount()) + " modifiers (" +
                                  std::to_string(weeklyBounty->tokenReward) + " tokens)";
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, bossInfo, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_VIEW_WEEKLY);
        }
    }

    SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
}

void BountyBoardScript::ShowBountyDetails(Player* player, Creature* creature, uint32 creatureEntry)
{
    // Defensive null checks
    if (!player || !creature)
    {
        return;
    }

    if (!sBountyMgr)
    {
        return;
    }

    const ActiveBounty* bounty = sBountyMgr->GetActiveBounty(creatureEntry);
    const BossEntry* boss = sBountyMgr->GetBossEntry(creatureEntry);

    if (!bounty || !boss)
    {
        ShowMainMenu(player, creature);
        return;
    }

    // Header
    AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "|cff00008B" + boss->name + "|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Boss type and tier
    std::string typeStr;
    switch (boss->type)
    {
        case BOSS_TYPE_DUNGEON: typeStr = "Dungeon"; break;
        case BOSS_TYPE_RAID: typeStr = "Raid"; break;
        case BOSS_TYPE_WORLD: typeStr = "World Boss"; break;
        default: typeStr = "Unknown"; break;
    }

    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Type: |cffB8860B" + typeStr + "|r (Tier " + std::to_string(boss->tier) + ")", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Entry: |cff808080" + std::to_string(creatureEntry) + "|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Modifiers - CRITICAL: Limit to MAX_MODIFIERS_DISPLAY to prevent gossip overflow
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffD2691EMODIFIERS:|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    size_t modifierCount = bounty->modifierIds.size();
    size_t displayCount = std::min(modifierCount, static_cast<size_t>(MAX_MODIFIERS_DISPLAY));

    for (size_t i = 0; i < displayCount; ++i)
    {
        uint8 modId = bounty->modifierIds[i];
        const ModifierEntry* mod = sBountyMgr->GetModifierEntry(modId);
        if (mod)
        {
            std::string rarityColor;
            switch (mod->rarity)
            {
                case MODIFIER_RARITY_COMMON: rarityColor = "|cff404040"; break;      // Dark gray
                case MODIFIER_RARITY_UNCOMMON: rarityColor = "|cff228B22"; break;    // Forest green
                case MODIFIER_RARITY_RARE: rarityColor = "|cff00008B"; break;        // Dark blue
                default: rarityColor = "|cff404040"; break;
            }

            AddGossipItemFor(player, GOSSIP_ICON_CHAT, rarityColor + mod->displayName + "|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        }
    }

    // If we had to cap the display, show a warning
    if (modifierCount > MAX_MODIFIERS_DISPLAY)
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffFF0000(+" + std::to_string(modifierCount - MAX_MODIFIERS_DISPLAY) + " more modifiers hidden)|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    }

    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    // Rewards
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffB8860BREWARDS:|r", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, std::to_string(bounty->tokenReward) + " Bounty Tokens", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Enhanced loot (x" + std::to_string(sBountyMgr->CalculateLootMultiplier(bounty->GetModifierCount())) + " multiplier)", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

    AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
    AddGossipItemFor(player, GOSSIP_ICON_TALK, "<< Back to Bounty Board", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_MAIN_MENU);

    SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
}

void AddSC_BountyBoardScript()
{
    new BountyBoardScript();
}
