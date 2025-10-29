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

#ifndef MODULE_BOSS_BOUNTY_LOOT_SCRIPT_H
#define MODULE_BOSS_BOUNTY_LOOT_SCRIPT_H

#include "ScriptMgr.h"
#include "Creature.h"

/**
 * @brief AllCreatureScript for handling bounty boss loot generation
 *
 * Hooks into creature death events to:
 * - Generate custom bounty loot based on modifier count
 * - Distribute token rewards to nearby players
 * - Announce bounty completions
 */
class BountyLootScript : public AllCreatureScript
{
public:
    BountyLootScript() : AllCreatureScript("BountyLootScript") {}

    /**
     * @brief Called on all creature updates
     *
     * Checks if creature just died and is a bounty boss, then generates loot
     *
     * @param creature The creature being updated
     * @param diff Time since last update
     */
    // Fixed: removed override keyword that was causing compilation error
    void OnAllCreatureUpdate(Creature* creature, uint32 diff);

    /**
     * @brief Clear the processed deaths tracking
     *
     * Should be called when bounties are refreshed to prevent retroactive
     * rewards for creatures that died before becoming bounty bosses
     */
    static void ClearProcessedDeaths();

private:
    /**
     * @brief Generate bounty loot for a killed bounty boss
     *
     * @param creature The bounty boss that died
     * @param modifierCount Number of modifiers the boss had
     * @param bossTier Tier of the boss (1-5)
     */
    void GenerateBountyLoot(Creature* creature, uint8 modifierCount, uint8 bossTier);

    /**
     * @brief Distribute token rewards to players who participated
     *
     * @param creature The bounty boss that died
     * @param tokenReward Amount of tokens to distribute
     */
    void DistributeTokenRewards(Creature* creature, uint16 tokenReward);

    /**
     * @brief Announce bounty completion to the server
     *
     * @param bossName Name of the defeated boss
     * @param modifierCount Number of modifiers
     * @param playerName Name of the player who got killing blow
     */
    void AnnounceBountyCompletion(const std::string& bossName, uint8 modifierCount, const std::string& playerName);
};

/**
 * @brief Register BountyLootScript with script system
 */
void AddSC_BountyLootScript();

#endif // MODULE_BOSS_BOUNTY_LOOT_SCRIPT_H
