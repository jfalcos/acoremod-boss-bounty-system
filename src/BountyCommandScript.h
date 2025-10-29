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

#ifndef MODULE_BOSS_BOUNTY_COMMAND_SCRIPT_H
#define MODULE_BOSS_BOUNTY_COMMAND_SCRIPT_H

#include "ScriptMgr.h"
#include "Chat.h"

using namespace Acore::ChatCommands;

/**
 * @brief CommandScript for GM bounty system testing commands
 *
 * Provides commands:
 * - .bounty list - Show active bounties
 * - .bounty refresh - Force daily/weekly reset
 * - .bounty reload - Reload configuration and data
 * - .bounty info <entry> - Show bounty details for a boss
 */
class BountyCommandScript : public CommandScript
{
public:
    BountyCommandScript() : CommandScript("BountyCommandScript") {}

    ChatCommandTable GetCommands() const override;

private:
    /**
     * @brief Handle .bounty command
     */
    static bool HandleBountyCommand(ChatHandler* handler, char const* args);

    /**
     * @brief Handle .bounty list command
     */
    static bool HandleBountyListCommand(ChatHandler* handler, char const* args);

    /**
     * @brief Handle .bounty refresh command
     */
    static bool HandleBountyRefreshCommand(ChatHandler* handler, char const* args);

    /**
     * @brief Handle .bounty reload command
     */
    static bool HandleBountyReloadCommand(ChatHandler* handler, char const* args);

    /**
     * @brief Handle .bounty info command
     */
    static bool HandleBountyInfoCommand(ChatHandler* handler, char const* args);

    /**
     * @brief Handle .bounty activate command
     */
    static bool HandleBountyActivateCommand(ChatHandler* handler, char const* args);
};

/**
 * @brief Register BountyCommandScript with script system
 */
void AddSC_BountyCommandScript();

#endif // MODULE_BOSS_BOUNTY_COMMAND_SCRIPT_H
