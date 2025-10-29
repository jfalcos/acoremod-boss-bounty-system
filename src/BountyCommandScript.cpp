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

#include "BountyCommandScript.h"
#include "BountyMgr.h"
#include "BountyStructs.h"
#include "BountyLootScript.h"
#include "Chat.h"
#include "Player.h"
#include "Log.h"
#include <sstream>

using namespace Acore::ChatCommands;

ChatCommandTable BountyCommandScript::GetCommands() const
{
    static ChatCommandTable bountyCommandTable =
    {
        { "list",     HandleBountyListCommand,     SEC_GAMEMASTER,     Console::No },
        { "refresh",  HandleBountyRefreshCommand,  SEC_ADMINISTRATOR,  Console::No },
        { "reload",   HandleBountyReloadCommand,   SEC_ADMINISTRATOR,  Console::No },
        { "info",     HandleBountyInfoCommand,     SEC_GAMEMASTER,     Console::No },
        { "activate", HandleBountyActivateCommand, SEC_GAMEMASTER,     Console::No },
    };

    static ChatCommandTable commandTable =
    {
        { "bounty", bountyCommandTable },
    };

    return commandTable;
}

bool BountyCommandScript::HandleBountyCommand(ChatHandler* handler, char const* /*args*/)
{
    handler->SendSysMessage("Bounty System Commands:");
    handler->SendSysMessage("  .bounty list - Show active bounties");
    handler->SendSysMessage("  .bounty refresh - Force daily/weekly reset");
    handler->SendSysMessage("  .bounty reload - Reload configuration");
    handler->SendSysMessage("  .bounty info <entry> - Show boss bounty details");
    return true;
}

bool BountyCommandScript::HandleBountyListCommand(ChatHandler* handler, char const* /*args*/)
{
    if (!sBountyMgr->IsEnabled())
    {
        handler->PSendSysMessage("|cffff0000Bounty System is disabled.|r");
        return true;
    }

    handler->PSendSysMessage("|cff00ff00=== Active Bounties ===|r");
    handler->PSendSysMessage("");

    // List daily bounties
    auto dailyBounties = sBountyMgr->GetActiveDailyBounties();
    if (dailyBounties.empty())
    {
        handler->PSendSysMessage("|cffff0000No active daily bounties.|r");
    }
    else
    {
        handler->PSendSysMessage("|cffffff00Daily Bounties ({}):|r", dailyBounties.size());
        for (const ActiveBounty* bounty : dailyBounties)
        {
            const BossEntry* boss = sBountyMgr->GetBossEntry(bounty->creatureEntry);
            if (!boss)
            {
                continue;
            }

            std::string modifierNames;
            for (uint8 modId : bounty->modifierIds)
            {
                const ModifierEntry* mod = sBountyMgr->GetModifierEntry(modId);
                if (mod)
                {
                    if (!modifierNames.empty())
                    {
                        modifierNames += ", ";
                    }
                    modifierNames += mod->displayName;
                }
            }

            handler->PSendSysMessage("  Slot {}: |cff00ffff{}|r (Entry: {}) - {} modifiers: {}",
                                   bounty->slot,
                                   boss->name,
                                   bounty->creatureEntry,
                                   bounty->GetModifierCount(),
                                   modifierNames);
            handler->PSendSysMessage("    Reward: |cffffd700{} tokens|r",
                                   bounty->tokenReward);
        }
    }

    handler->PSendSysMessage("");

    // List weekly bounty
    const ActiveBounty* weeklyBounty = sBountyMgr->GetActiveWeeklyBounty();
    if (!weeklyBounty)
    {
        handler->PSendSysMessage("|cffff0000No active weekly bounty.|r");
    }
    else
    {
        const BossEntry* boss = sBountyMgr->GetBossEntry(weeklyBounty->creatureEntry);
        if (boss)
        {
            std::string modifierNames;
            for (uint8 modId : weeklyBounty->modifierIds)
            {
                const ModifierEntry* mod = sBountyMgr->GetModifierEntry(modId);
                if (mod)
                {
                    if (!modifierNames.empty())
                    {
                        modifierNames += ", ";
                    }
                    modifierNames += mod->displayName;
                }
            }

            handler->PSendSysMessage("|cffff00ffWeekly Bounty:|r");
            handler->PSendSysMessage("  |cff00ffff{}|r (Entry: {}) - {} modifiers: {}",
                                   boss->name,
                                   weeklyBounty->creatureEntry,
                                   weeklyBounty->GetModifierCount(),
                                   modifierNames);
            handler->PSendSysMessage("  Reward: |cffffd700{} tokens|r",
                                   weeklyBounty->tokenReward);
        }
    }

    return true;
}

bool BountyCommandScript::HandleBountyRefreshCommand(ChatHandler* handler, char const* args)
{
    if (!sBountyMgr->IsEnabled())
    {
        handler->PSendSysMessage("|cffff0000Bounty System is disabled.|r");
        return true;
    }

    // Clear processed deaths to prevent retroactive rewards for existing corpses
    BountyLootScript::ClearProcessedDeaths();
    handler->PSendSysMessage("Cleared death tracking (prevents old corpses from being rewarded)");

    std::string argStr = args ? args : "";

    if (argStr == "daily" || argStr.empty())
    {
        handler->PSendSysMessage("Generating new daily bounties...");
        if (sBountyMgr->GenerateDailyBounties())
        {
            handler->PSendSysMessage("|cff00ff00Daily bounties regenerated successfully!|r");
        }
        else
        {
            handler->PSendSysMessage("|cffff0000Failed to regenerate daily bounties.|r");
        }
    }

    if (argStr == "weekly" || argStr.empty())
    {
        handler->PSendSysMessage("Generating new weekly bounty...");
        if (sBountyMgr->GenerateWeeklyBounty())
        {
            handler->PSendSysMessage("|cff00ff00Weekly bounty regenerated successfully!|r");
        }
        else
        {
            handler->PSendSysMessage("|cffff0000Failed to regenerate weekly bounty.|r");
        }
    }

    return true;
}

bool BountyCommandScript::HandleBountyReloadCommand(ChatHandler* handler, char const* /*args*/)
{
    handler->PSendSysMessage("Reloading Bounty System...");

    // Shutdown and reinitialize
    sBountyMgr->Shutdown();

    if (sBountyMgr->Initialize())
    {
        handler->PSendSysMessage("|cff00ff00Bounty System reloaded successfully!|r");
        handler->PSendSysMessage("  Boss Pool: {} bosses", sBountyMgr->GetBossPoolSize());
        handler->PSendSysMessage("  Active Bounties: {}",
                               sBountyMgr->GetActiveDailyBounties().size() + (sBountyMgr->GetActiveWeeklyBounty() ? 1 : 0));
    }
    else
    {
        handler->PSendSysMessage("|cffff0000Failed to reload Bounty System!|r");
    }

    return true;
}

bool BountyCommandScript::HandleBountyInfoCommand(ChatHandler* handler, char const* args)
{
    if (!args || !*args)
    {
        handler->PSendSysMessage("Usage: .bounty info <creature_entry>");
        return true;
    }

    uint32 entry = static_cast<uint32>(atoi(args));
    if (entry == 0)
    {
        handler->PSendSysMessage("Invalid creature entry.");
        return true;
    }

    // Check if this is a bounty boss
    if (!sBountyMgr->IsBountyBoss(entry))
    {
        handler->PSendSysMessage("Creature {} is not currently a bounty boss.", entry);

        // Check if it's in the boss pool
        const BossEntry* boss = sBountyMgr->GetBossEntry(entry);
        if (boss)
        {
            handler->PSendSysMessage("However, it exists in the boss pool:");
            handler->PSendSysMessage("  Name: {}", boss->name);
            handler->PSendSysMessage("  Type: {}", BossTypeToString(boss->type));
            handler->PSendSysMessage("  Tier: {}", boss->tier);
            handler->PSendSysMessage("  Modifier Range: {}-{}", boss->minModifiers, boss->maxModifiers);
            handler->PSendSysMessage("  Weight: {}", boss->weight);
            handler->PSendSysMessage("  Enabled: {}", boss->enabled ? "Yes" : "No");
        }

        return true;
    }

    // Get active bounty
    const ActiveBounty* bounty = sBountyMgr->GetActiveBounty(entry);
    const BossEntry* boss = sBountyMgr->GetBossEntry(entry);

    if (!bounty || !boss)
    {
        handler->PSendSysMessage("Error retrieving bounty information.");
        return true;
    }

    handler->PSendSysMessage("|cff00ff00=== Bounty Boss Info ===|r");
    handler->PSendSysMessage("Name: |cff00ffff{}|r", boss->name);
    handler->PSendSysMessage("Entry: {}", entry);
    handler->PSendSysMessage("Type: {} (Tier {})", BossTypeToString(boss->type), boss->tier);
    handler->PSendSysMessage("Bounty Type: {}", bounty->bountyType == BOUNTY_TYPE_DAILY ? "Daily" : "Weekly");

    if (bounty->bountyType == BOUNTY_TYPE_DAILY)
    {
        handler->PSendSysMessage("Slot: {}", bounty->slot);
    }

    handler->PSendSysMessage("");
    handler->PSendSysMessage("|cffffff00Modifiers ({}):|r", bounty->GetModifierCount());

    for (uint8 modId : bounty->modifierIds)
    {
        const ModifierEntry* mod = sBountyMgr->GetModifierEntry(modId);
        if (mod)
        {
            handler->PSendSysMessage("  [{}] {} ({}) - {}",
                                   mod->id,
                                   mod->displayName,
                                   mod->rarity == MODIFIER_RARITY_COMMON ? "Common" :
                                   mod->rarity == MODIFIER_RARITY_UNCOMMON ? "Uncommon" : "Rare",
                                   mod->description);
        }
    }

    handler->PSendSysMessage("");
    handler->PSendSysMessage("Token Reward: |cffffd700{}|r", bounty->tokenReward);
    handler->PSendSysMessage("Extra Loot Multiplier: {}x", sBountyMgr->CalculateLootMultiplier(bounty->GetModifierCount()));

    return true;
}

bool BountyCommandScript::HandleBountyActivateCommand(ChatHandler* handler, char const* args)
{
    if (!sBountyMgr->IsEnabled())
    {
        handler->PSendSysMessage("|cffff0000Bounty System is disabled.|r");
        return true;
    }

    if (!args || !*args)
    {
        handler->PSendSysMessage("Usage: .bounty activate <creature_entry>");
        handler->PSendSysMessage("Manually activates a boss as a daily bounty (for testing).");
        return true;
    }

    uint32 entry = static_cast<uint32>(atoi(args));
    if (entry == 0)
    {
        handler->PSendSysMessage("Invalid creature entry.");
        return true;
    }

    // Check if this boss exists in the pool
    const BossEntry* boss = sBountyMgr->GetBossEntry(entry);
    if (!boss)
    {
        handler->PSendSysMessage("Creature {} is not in the boss pool.", entry);
        return true;
    }

    if (!boss->enabled)
    {
        handler->PSendSysMessage("Boss {} ({}) is disabled in the configuration.", boss->name, entry);
        return true;
    }

    // Check if already active
    if (sBountyMgr->IsBountyBoss(entry))
    {
        handler->PSendSysMessage("Boss {} ({}) is already an active bounty!", boss->name, entry);
        return true;
    }

    // Clear processed deaths to prevent retroactive rewards
    BountyLootScript::ClearProcessedDeaths();

    // Manually create an active bounty
    ActiveBounty bounty;
    bounty.creatureEntry = entry;
    bounty.bountyType = BOUNTY_TYPE_DAILY;
    bounty.slot = 1; // Use slot 1 for manual activations

    // Generate random modifiers
    uint8 modifierCount = urand(boss->minModifiers, boss->maxModifiers);
    bounty.modifierIds = sBountyMgr->GenerateRandomModifiers(modifierCount);

    // Calculate token reward
    bounty.tokenReward = sBountyMgr->CalculateTokenReward(modifierCount);

    // Add to active bounties (this is a test/GM command, so we'll just add it to slot 1)
    if (sBountyMgr->ActivateBountyForTesting(bounty))
    {
        handler->PSendSysMessage("|cff00ff00Boss {} ({}) activated as bounty!|r", boss->name, entry);
        handler->PSendSysMessage("  Modifiers: {}", modifierCount);
        handler->PSendSysMessage("  Token Reward: {}", bounty.tokenReward);

        // List the modifiers
        for (uint8 modId : bounty.modifierIds)
        {
            const ModifierEntry* mod = sBountyMgr->GetModifierEntry(modId);
            if (mod)
            {
                handler->PSendSysMessage("    - {}", mod->displayName);
            }
        }
    }
    else
    {
        handler->PSendSysMessage("|cffff0000Failed to activate bounty.|r");
    }

    return true;
}

void AddSC_BountyCommandScript()
{
    new BountyCommandScript();
}
