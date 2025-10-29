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

#ifndef MODULE_BOSS_BOUNTY_WORLD_SCRIPT_H
#define MODULE_BOSS_BOUNTY_WORLD_SCRIPT_H

#include "ScriptMgr.h"

/**
 * @brief WorldScript hook for Boss Bounty System initialization and updates
 *
 * Handles:
 * - BountyMgr initialization on server startup
 * - Periodic refresh checks for daily/weekly resets
 * - Cleanup on server shutdown
 */
class BountyWorldScript : public WorldScript
{
public:
    BountyWorldScript() : WorldScript("BountyWorldScript") {}

    /**
     * @brief Initialize BountyMgr on server startup
     *
     * Called once when worldserver finishes loading.
     */
    void OnStartup() override;

    /**
     * @brief Check for bounty resets
     *
     * Called every update tick. Checks if daily/weekly reset time has passed.
     *
     * @param diff Time difference since last update (milliseconds)
     */
    void OnUpdate(uint32 diff) override;

    /**
     * @brief Cleanup on server shutdown
     *
     * Called when worldserver is shutting down.
     */
    void OnShutdown() override;

private:
    uint32 _updateTimer; ///< Timer for periodic refresh checks (milliseconds)
};

/**
 * @brief Register BountyWorldScript with script system
 */
void AddSC_BountyWorldScript();

#endif // MODULE_BOSS_BOUNTY_WORLD_SCRIPT_H
