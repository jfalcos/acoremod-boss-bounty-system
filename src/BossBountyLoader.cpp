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

/**
 * @file BossBountyLoader.cpp
 * @brief Module loader for Boss Bounty System
 *
 * This file serves as the entry point for the Boss Bounty System module.
 * It registers all scripts and hooks with AzerothCore's script system.
 *
 * @note This is invoked automatically by the script loader during
 *       worldserver startup. Do not call manually.
 */

#include "ScriptMgr.h"

// Forward declarations of script registration functions
void AddSC_BountyWorldScript();
void AddSC_BountyCreatureScript();
void AddSC_BountyCommandScript();
void AddSC_BountyLootScript();
void AddSC_BountyBoardScript();
void AddSC_BountyVendorScript();

/**
 * @brief Module loader function called by AzerothCore
 *
 * This function is automatically invoked during worldserver initialization.
 * It registers all Boss Bounty System scripts with the script manager.
 *
 * Function naming convention:
 * - Must match AC_ADD_SCRIPT_LOADER name in CMakeLists.txt
 * - Pattern: Add{LoaderName}Scripts()
 * - For "BossBountyLoader" → AddBossBountyLoaderScripts()
 *
 * @note Add new script registration calls here as the module expands:
 *       - AddSC_BountyBoardNPC()        // EPIC-04
 *       - AddSC_BountyVendorNPC()       // EPIC-06
 */
void AddBossBountyLoaderScripts()
{
    // EPIC-01: Core Foundation
    AddSC_BountyWorldScript();

    // EPIC-02: Modifier System
    AddSC_BountyCreatureScript();

    // EPIC-03: Loot System
    AddSC_BountyLootScript();

    // GM Commands (for testing)
    AddSC_BountyCommandScript();

    // EPIC-04 - Bounty Board NPC
    AddSC_BountyBoardScript();

    // EPIC-06 - Bounty Vendor
    AddSC_BountyVendorScript();
}
