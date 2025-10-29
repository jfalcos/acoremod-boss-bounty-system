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

#include "BountyWorldScript.h"
#include "BountyMgr.h"
#include "Config.h"
#include "Log.h"

// Update check interval: 60 seconds (60000 milliseconds)
constexpr uint32 BOUNTY_UPDATE_INTERVAL = 60000;

void BountyWorldScript::OnStartup()
{
    LOG_INFO("module.bounty", "Boss Bounty System: OnStartup hook triggered");

    // Initialize BountyMgr
    if (!sBountyMgr->Initialize())
    {
        LOG_ERROR("module.bounty", "Boss Bounty System: Failed to initialize!");
        return;
    }

    // Generate initial bounties if needed
    if (sBountyMgr->IsEnabled())
    {
        // Check if we have any active bounties
        auto dailyBounties = sBountyMgr->GetActiveDailyBounties();
        auto weeklyBounty = sBountyMgr->GetActiveWeeklyBounty();

        if (dailyBounties.empty())
        {
            LOG_INFO("module.bounty", "No active daily bounties found, generating...");
            sBountyMgr->GenerateDailyBounties();
        }

        if (!weeklyBounty)
        {
            LOG_INFO("module.bounty", "No active weekly bounty found, generating...");
            sBountyMgr->GenerateWeeklyBounty();
        }
    }

    // Initialize update timer
    _updateTimer = BOUNTY_UPDATE_INTERVAL;

    LOG_INFO("module.bounty", "Boss Bounty System: Startup complete");
}

void BountyWorldScript::OnUpdate(uint32 diff)
{
    if (!sBountyMgr->IsEnabled())
    {
        return;
    }

    // Decrement timer
    if (_updateTimer <= diff)
    {
        // Check for resets
        sBountyMgr->RefreshIfNeeded();

        // Reset timer
        _updateTimer = BOUNTY_UPDATE_INTERVAL;
    }
    else
    {
        _updateTimer -= diff;
    }
}

void BountyWorldScript::OnShutdown()
{
    LOG_INFO("module.bounty", "Boss Bounty System: OnShutdown hook triggered");
    sBountyMgr->Shutdown();
}

void AddSC_BountyWorldScript()
{
    new BountyWorldScript();
}
