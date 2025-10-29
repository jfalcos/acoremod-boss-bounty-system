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

#include "BountyLootScript.h"
#include "BountyMgr.h"
#include "BountyStructs.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "Item.h"
#include "Log.h"
#include "LootMgr.h"
#include "Player.h"
#include "World.h"
#include "ObjectGuid.h"
#include "Chat.h"
#include "Mail.h"
#include <unordered_set>
#include <vector>

// Track which creatures we've processed death for
static std::unordered_set<ObjectGuid> g_processedDeaths;

// Hash function for pair<ObjectGuid, uint32>
struct PairHash
{
    std::size_t operator()(const std::pair<ObjectGuid, uint32>& p) const
    {
        return std::hash<uint64>()(p.first.GetRawValue()) ^ std::hash<uint32>()(p.second);
    }
};

// Track which players have been rewarded for which bounty bosses (per active bounty rotation)
// Key: pair<player GUID, creature entry>, Value: true if already rewarded
static std::unordered_map<std::pair<ObjectGuid, uint32>, bool, PairHash> g_playerBountyRewards;

void BountyLootScript::ClearProcessedDeaths()
{
    LOG_INFO("module.bounty", "Clearing processed deaths tracking ({} creature deaths, {} player rewards)",
             g_processedDeaths.size(), g_playerBountyRewards.size());
    g_processedDeaths.clear();
    g_playerBountyRewards.clear(); // Also clear player reward tracking when bounties refresh
}

void BountyLootScript::OnAllCreatureUpdate(Creature* creature, uint32 /*diff*/)
{
    // Defensive null checks
    if (!creature || !sBountyMgr || !sBountyMgr->IsEnabled())
    {
        return;
    }

    // Only process dead creatures
    if (!creature->isDead())
    {
        return;
    }

    // Check if we've already processed this creature's death
    ObjectGuid guid = creature->GetGUID();
    if (g_processedDeaths.find(guid) != g_processedDeaths.end())
    {
        return;
    }

    // ALWAYS mark as processed first to prevent retroactive rewards
    // This must happen BEFORE checking if it's a bounty boss
    g_processedDeaths.insert(guid);

    // Check if this is a bounty boss
    if (!sBountyMgr->IsBountyBoss(creature->GetEntry()))
    {
        return;
    }

    const ActiveBounty* bounty = sBountyMgr->GetActiveBounty(creature->GetEntry());
    if (!bounty)
    {
        return;
    }

    const BossEntry* boss = sBountyMgr->GetBossEntry(creature->GetEntry());
    if (!boss)
    {
        return;
    }

    // Already marked as processed above (before bounty check)

    LOG_INFO("module.bounty", "Bounty boss {} defeated with {} modifiers",
             boss->name, bounty->GetModifierCount());

    // Generate bounty loot
    GenerateBountyLoot(creature, bounty->GetModifierCount(), boss->tier);

    // Distribute token rewards
    DistributeTokenRewards(creature, bounty->tokenReward);

    // Get killer name for announcement
    std::string killerName = "Unknown Hero";
    Unit* killer = creature->GetLootRecipient();
    if (killer && killer->GetTypeId() == TYPEID_PLAYER)
    {
        killerName = killer->ToPlayer()->GetName();
    }

    // Announce completion
    AnnounceBountyCompletion(boss->name, bounty->GetModifierCount(), killerName);
}

void BountyLootScript::GenerateBountyLoot(Creature* creature, uint8 modifierCount, uint8 bossTier)
{
    // Defensive null checks
    if (!creature || !sBountyMgr)
    {
        return;
    }

    LOG_DEBUG("module.bounty", "Generating bounty loot for {} modifiers, tier {}",
              modifierCount, bossTier);

    // Query loot pools for this modifier count and tier
    QueryResult result = WorldDatabase.Query(
        "SELECT item_entry, drop_chance, stacks_min, stacks_max "
        "FROM bounty_loot_pools "
        "WHERE modifier_min <= {} AND modifier_max >= {} "
        "  AND (boss_tier = {} OR boss_tier = 0) "
        "ORDER BY RAND()",
        modifierCount, modifierCount, bossTier
    );

    if (!result)
    {
        LOG_WARN("module.bounty", "No loot pools found for modifier count {} tier {}",
                 modifierCount, bossTier);
        return;
    }

    // Collect items to give
    std::vector<std::pair<uint32, uint8>> itemsToGive;

    do
    {
        Field* fields = result->Fetch();
        uint32 itemEntry = fields[0].Get<uint32>();
        float dropChance = fields[1].Get<float>();
        uint8 stacksMin = fields[2].Get<uint8>();
        uint8 stacksMax = fields[3].Get<uint8>();

        // Roll for drop chance
        if (frand(0.0f, 100.0f) > dropChance)
        {
            continue;
        }

        // Determine stack size
        uint8 stackSize = urand(stacksMin, stacksMax);

        itemsToGive.push_back({itemEntry, stackSize});

        LOG_DEBUG("module.bounty", "Rolled bounty loot: item {} x{}", itemEntry, stackSize);

    } while (result->NextRow());

    if (itemsToGive.empty())
    {
        LOG_WARN("module.bounty", "No items rolled for bounty loot");
        return;
    }

    // Collect players to reward
    std::vector<Player*> playersToReward;

    // First try threat list (players who participated in combat)
    std::list<HostileReference*> const& threatList = creature->GetThreatMgr().GetThreatList();
    for (HostileReference* ref : threatList)
    {
        if (Unit* unit = ref->GetVictim())
        {
            if (Player* player = unit->ToPlayer())
            {
                playersToReward.push_back(player);
            }
        }
    }

    // If no players in threat list, try loot recipient (the killer)
    if (playersToReward.empty())
    {
        Unit* lootRecipient = creature->GetLootRecipient();
        if (lootRecipient && lootRecipient->GetTypeId() == TYPEID_PLAYER)
        {
            playersToReward.push_back(lootRecipient->ToPlayer());
            LOG_DEBUG("module.bounty", "Using loot recipient for rewards (threat list was empty)");
        }
    }

    // Give items to all eligible players
    if (playersToReward.empty())
    {
        LOG_WARN("module.bounty", "No players found to receive bounty loot");
        return;
    }

    uint32 totalItemsGiven = 0;
    uint32 totalItemsMailed = 0;

    for (Player* player : playersToReward)
    {
        // Check if this player has already been rewarded for this specific bounty boss
        std::pair<ObjectGuid, uint32> rewardKey = {player->GetGUID(), creature->GetEntry()};
        if (g_playerBountyRewards.find(rewardKey) != g_playerBountyRewards.end())
        {
            // Player already received rewards for this bounty boss
            LOG_DEBUG("module.bounty", "Player {} already rewarded for bounty boss {} - skipping loot",
                     player->GetName(), creature->GetEntry());
            continue;
        }

        // Mark player as rewarded for this bounty boss (if not already marked from token distribution)
        g_playerBountyRewards[rewardKey] = true;

        for (auto const& [itemEntry, stackSize] : itemsToGive)
        {
            // Try to add item to inventory
            bool success = player->AddItem(itemEntry, stackSize);

            if (success)
            {
                // Success - item added to inventory
                LOG_INFO("module.bounty", "Gave player {} item {} x{} as bounty loot",
                         player->GetName(), itemEntry, stackSize);
                totalItemsGiven++;
            }
            else
            {
                // Failed - inventory full, send via mail instead
                MailDraft draft("Bounty Reward", "Your bounty rewards have been delivered via mail because your inventory was full.");

                // Create item for mail
                Item* mailItem = Item::CreateItem(itemEntry, stackSize, player);
                if (mailItem)
                {
                    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
                    mailItem->SaveToDB(trans);
                    draft.AddItem(mailItem);
                    draft.SendMailTo(trans, MailReceiver(player), MailSender(MAIL_NORMAL, 0, MAIL_STATIONERY_GM));
                    CharacterDatabase.CommitTransaction(trans);

                    LOG_INFO("module.bounty", "Mailed player {} item {} x{} (inventory was full)",
                             player->GetName(), itemEntry, stackSize);
                    totalItemsMailed++;

                    // Notify player
                    ChatHandler(player->GetSession()).PSendSysMessage("Your bounty reward was sent via mail (inventory full).");
                }
                else
                {
                    LOG_ERROR("module.bounty", "Failed to create item {} for player {} (mail fallback)",
                              itemEntry, player->GetName());
                }
            }
        }
    }

    LOG_INFO("module.bounty", "Distributed {} items directly, {} items via mail to {} players",
             totalItemsGiven, totalItemsMailed, playersToReward.size());
}

void BountyLootScript::DistributeTokenRewards(Creature* creature, uint16 tokenReward)
{
    // Defensive null checks
    if (!creature || !sBountyMgr || tokenReward == 0)
    {
        return;
    }

    // Bounty Token item entry
    constexpr uint32 BOUNTY_TOKEN_ITEM = 99001;

    // Get all players in threat list (participated in the fight)
    std::list<HostileReference*> const& threatList = creature->GetThreatMgr().GetThreatList();

    std::vector<Player*> playersToReward;

    // Collect players from threat list
    for (HostileReference* ref : threatList)
    {
        if (Unit* unit = ref->GetVictim())
        {
            if (Player* player = unit->ToPlayer())
            {
                playersToReward.push_back(player);
            }
        }
    }

    // If no players in threat list, try loot recipient
    if (playersToReward.empty())
    {
        Unit* lootRecipient = creature->GetLootRecipient();
        if (lootRecipient && lootRecipient->GetTypeId() == TYPEID_PLAYER)
        {
            playersToReward.push_back(lootRecipient->ToPlayer());
            LOG_DEBUG("module.bounty", "Using loot recipient for token rewards (threat list was empty)");
        }
    }

    if (playersToReward.empty())
    {
        LOG_WARN("module.bounty", "No players found to receive token rewards");
        return;
    }

    uint32 totalTokensGiven = 0;
    uint32 totalTokensMailed = 0;

    for (Player* player : playersToReward)
    {
        // Check if this player has already been rewarded for this specific bounty boss
        std::pair<ObjectGuid, uint32> rewardKey = {player->GetGUID(), creature->GetEntry()};
        if (g_playerBountyRewards.find(rewardKey) != g_playerBountyRewards.end())
        {
            // Player already received rewards for this bounty boss
            LOG_DEBUG("module.bounty", "Player {} already rewarded for bounty boss {} - skipping",
                     player->GetName(), creature->GetEntry());
            continue;
        }

        // Mark player as rewarded for this bounty boss
        g_playerBountyRewards[rewardKey] = true;

        // Try to add tokens to inventory
        bool success = player->AddItem(BOUNTY_TOKEN_ITEM, tokenReward);

        if (success)
        {
            // Success - tokens added to inventory
            LOG_INFO("module.bounty", "Gave player {} {} bounty tokens",
                     player->GetName(), tokenReward);
            totalTokensGiven += tokenReward;

            // Send message to player
            std::string message = "You have been awarded " + std::to_string(tokenReward) + " Bounty Tokens!";
            ChatHandler(player->GetSession()).PSendSysMessage(message.c_str());
        }
        else
        {
            // Failed - inventory full, send via mail instead
            MailDraft draft("Bounty Tokens", "Your bounty token rewards have been delivered via mail because your inventory was full.");

            // Create token item for mail
            Item* tokenItem = Item::CreateItem(BOUNTY_TOKEN_ITEM, tokenReward, player);
            if (tokenItem)
            {
                CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
                tokenItem->SaveToDB(trans);
                draft.AddItem(tokenItem);
                draft.SendMailTo(trans, MailReceiver(player), MailSender(MAIL_NORMAL, 0, MAIL_STATIONERY_GM));
                CharacterDatabase.CommitTransaction(trans);

                LOG_INFO("module.bounty", "Mailed player {} {} bounty tokens (inventory was full)",
                         player->GetName(), tokenReward);
                totalTokensMailed += tokenReward;

                // Notify player
                ChatHandler(player->GetSession()).PSendSysMessage("Your bounty tokens were sent via mail (inventory full).");
            }
            else
            {
                LOG_ERROR("module.bounty", "Failed to create {} bounty tokens for player {} (mail fallback)",
                          tokenReward, player->GetName());
            }
        }
    }

    LOG_INFO("module.bounty", "Distributed {} tokens directly, {} tokens via mail to {} players",
             totalTokensGiven, totalTokensMailed, playersToReward.size());
}

void BountyLootScript::AnnounceBountyCompletion(const std::string& bossName, uint8 modifierCount, const std::string& playerName)
{
    std::string announcement = "|cffff0000[Bounty Completed]|r |cff00ffff" + bossName +
                               "|r with |cffff00ff" + std::to_string(modifierCount) +
                               " modifiers|r has been defeated by |cffffff00" + playerName + "|r!";

    // Announce to all players
    ChatHandler(nullptr).PSendSysMessage(announcement.c_str());

    LOG_INFO("module.bounty", "Bounty completed: {} ({} modifiers) by {}",
             bossName, modifierCount, playerName);
}

void AddSC_BountyLootScript()
{
    new BountyLootScript();
}
