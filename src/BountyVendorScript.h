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

#ifndef MODULE_BOSS_BOUNTY_VENDOR_SCRIPT_H
#define MODULE_BOSS_BOUNTY_VENDOR_SCRIPT_H

#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"

/**
 * @brief CreatureScript for Bounty Token Vendor
 *
 * Sells rewards for Bounty Tokens (item 99001)
 * Uses standard AzerothCore vendor system with extended costs
 */
class BountyVendorScript : public CreatureScript
{
public:
    BountyVendorScript() : CreatureScript("npc_bounty_vendor") {}

    bool OnGossipHello(Player* player, Creature* creature) override;
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override;

private:
    enum GossipActions
    {
        GOSSIP_ACTION_MAIN_MENU = 1,
        GOSSIP_ACTION_BUY_START = 1000  // 1000+ for item purchases
    };

    void ShowPage(Player* player, Creature* creature, uint32 page);
    bool PurchaseItem(Player* player, uint32 itemId, uint32 tokenCost);
};

/**
 * @brief Register BountyVendorScript with script system
 */
void AddSC_BountyVendorScript();

#endif // MODULE_BOSS_BOUNTY_VENDOR_SCRIPT_H
