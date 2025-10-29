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

#ifndef MODULE_BOSS_BOUNTY_BOARD_SCRIPT_H
#define MODULE_BOSS_BOUNTY_BOARD_SCRIPT_H

#include "ScriptMgr.h"
#include "Player.h"
#include "ScriptedGossip.h"

/**
 * @brief CreatureScript for Bounty Board NPC
 *
 * Provides a gossip menu showing:
 * - Active daily bounties (up to 7)
 * - Active weekly bounty
 * - Boss details (name, location, modifiers, rewards)
 */
class BountyBoardScript : public CreatureScript
{
public:
    BountyBoardScript() : CreatureScript("npc_bounty_board") {}

    bool OnGossipHello(Player* player, Creature* creature) override;
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override;

private:
    enum GossipActions
    {
        GOSSIP_ACTION_MAIN_MENU = 1,
        GOSSIP_ACTION_VIEW_DAILY_START = 100,   // 100-106 for daily slots
        GOSSIP_ACTION_VIEW_WEEKLY = 200
    };

    void ShowMainMenu(Player* player, Creature* creature);
    void ShowBountyDetails(Player* player, Creature* creature, uint32 creatureEntry);
};

/**
 * @brief Register BountyBoardScript with script system
 */
void AddSC_BountyBoardScript();

#endif // MODULE_BOSS_BOUNTY_BOARD_SCRIPT_H
