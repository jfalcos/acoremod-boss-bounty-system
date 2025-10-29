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

#include "BountyMgr.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "Log.h"
#include "QueryResult.h"
#include "Random.h"
#include "Timer.h"
#include <algorithm>
#include <sstream>

// ========================================
// Constructor / Destructor
// ========================================

BountyMgr::BountyMgr()
    : _enabled(false)
    , _initialized(false)
    , _dailyResetHour(3)
    , _weeklyResetDay(2)
    , _dailyBountyCount(7)
    , _dailyDungeonCount(5)
    , _dailyRaidCount(2)
    , _nextDailyReset(0)
    , _nextWeeklyReset(0)
{
}

BountyMgr::~BountyMgr()
{
    Shutdown();
}

// ========================================
// Initialization
// ========================================

bool BountyMgr::Initialize()
{
    std::lock_guard<std::mutex> lock(_mutex);

    LOG_INFO("module.bounty", "Boss Bounty System: Initializing...");

    // Load configuration
    if (!LoadConfiguration())
    {
        LOG_ERROR("module.bounty", "Boss Bounty System: Failed to load configuration");
        return false;
    }

    if (!_enabled)
    {
        LOG_INFO("module.bounty", "Boss Bounty System: Disabled in configuration");
        return true; // Not an error, just disabled
    }

    // Load boss pool
    if (!LoadBossPool())
    {
        LOG_ERROR("module.bounty", "Boss Bounty System: Failed to load boss pool");
        return false;
    }

    // Load modifiers
    if (!LoadModifiers())
    {
        LOG_ERROR("module.bounty", "Boss Bounty System: Failed to load modifiers");
        return false;
    }

    // Load active bounties
    if (!LoadActiveBounties())
    {
        LOG_WARN("module.bounty", "Boss Bounty System: No active bounties found, will generate on next reset");
    }

    // Calculate initial reset times
    _nextDailyReset = CalculateResetTime(BOUNTY_TYPE_DAILY);
    _nextWeeklyReset = CalculateResetTime(BOUNTY_TYPE_WEEKLY);

    _initialized = true;

    LOG_INFO("module.bounty", "Boss Bounty System: Initialized successfully");
    LOG_INFO("module.bounty", "  - Boss Pool: {} bosses", _bossPool.size());
    LOG_INFO("module.bounty", "  - Modifiers: {} modifiers", _modifiers.size());
    LOG_INFO("module.bounty", "  - Active Bounties: {}", _activeBounties.size());

    return true;
}

void BountyMgr::Shutdown()
{
    std::lock_guard<std::mutex> lock(_mutex);

    _bossPool.clear();
    _modifiers.clear();
    _activeBounties.clear();
    _tokenRewards.clear();

    _initialized = false;

    LOG_INFO("module.bounty", "Boss Bounty System: Shutdown complete");
}

// ========================================
// Configuration Loading
// ========================================

bool BountyMgr::LoadConfiguration()
{
    _enabled = sConfigMgr->GetOption<bool>("BountySystem.Enable", true);

    if (!_enabled)
    {
        return true;
    }

    _dailyResetHour = sConfigMgr->GetOption<uint8>("BountySystem.DailyResetHour", 3);
    _weeklyResetDay = sConfigMgr->GetOption<uint8>("BountySystem.WeeklyResetDay", 2); // Tuesday
    _dailyBountyCount = sConfigMgr->GetOption<uint8>("BountySystem.DailyBountyCount", 7);
    _dailyDungeonCount = sConfigMgr->GetOption<uint8>("BountySystem.DailyDungeonBossCount", 5);
    _dailyRaidCount = sConfigMgr->GetOption<uint8>("BountySystem.DailyRaidBossCount", 2);

    // Load token rewards array (format: "5,15,40,80,120,150")
    std::string tokenRewardsStr = sConfigMgr->GetOption<std::string>(
        "BountyRewards.TokensPerModifier",
        "5,15,40,80,120,150"
    );

    // Parse comma-separated values
    std::stringstream ss(tokenRewardsStr);
    std::string token;
    while (std::getline(ss, token, ','))
    {
        try
        {
            _tokenRewards.push_back(static_cast<uint16>(std::stoul(token)));
        }
        catch (...)
        {
            LOG_ERROR("module.bounty", "Invalid token reward value: {}", token);
            return false;
        }
    }

    // Validation
    if (_dailyResetHour > 23)
    {
        LOG_ERROR("module.bounty", "Invalid DailyResetHour: {} (must be 0-23)", _dailyResetHour);
        return false;
    }

    if (_weeklyResetDay > 6)
    {
        LOG_ERROR("module.bounty", "Invalid WeeklyResetDay: {} (must be 0-6)", _weeklyResetDay);
        return false;
    }

    // Note: We don't strictly validate that dungeon + raid = total anymore
    // The system will use whatever bosses are available
    if (_dailyDungeonCount + _dailyRaidCount > _dailyBountyCount)
    {
        LOG_WARN("module.bounty", "DailyDungeonBossCount ({}) + DailyRaidBossCount ({}) exceeds DailyBountyCount ({})",
                 _dailyDungeonCount, _dailyRaidCount, _dailyBountyCount);
        LOG_WARN("module.bounty", "System will generate up to {} total bounties", _dailyBountyCount);
    }

    if (_tokenRewards.empty())
    {
        LOG_ERROR("module.bounty", "TokensPerModifier config is empty");
        return false;
    }

    LOG_INFO("module.bounty", "Configuration loaded successfully");
    return true;
}

// ========================================
// Database Loading
// ========================================

bool BountyMgr::LoadBossPool()
{
    QueryResult result = WorldDatabase.Query("SELECT entry, name, type, tier, min_modifiers, max_modifiers, weight, enabled FROM bounty_boss_pool");

    if (!result)
    {
        LOG_ERROR("module.bounty", "Failed to load boss pool from database");
        return false;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        BossEntry boss;
        boss.entry = fields[0].Get<uint32>();
        boss.name = fields[1].Get<std::string>();
        boss.type = BossTypeFromString(fields[2].Get<std::string>());
        boss.tier = fields[3].Get<uint8>();
        boss.minModifiers = fields[4].Get<uint8>();
        boss.maxModifiers = fields[5].Get<uint8>();
        boss.weight = fields[6].Get<uint8>();
        boss.enabled = fields[7].Get<bool>();

        _bossPool[boss.entry] = boss;
        ++count;

    } while (result->NextRow());

    LOG_INFO("module.bounty", "Loaded {} bosses from bounty_boss_pool", count);
    return count > 0;
}

bool BountyMgr::LoadModifiers()
{
    QueryResult result = WorldDatabase.Query(
        "SELECT id, name, display_name, rarity, reward_multiplier, description, mechanics_json, enabled "
        "FROM bounty_modifiers"
    );

    if (!result)
    {
        LOG_ERROR("module.bounty", "Failed to load modifiers from database");
        return false;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        ModifierEntry modifier;
        modifier.id = fields[0].Get<uint8>();
        modifier.name = fields[1].Get<std::string>();
        modifier.displayName = fields[2].Get<std::string>();
        modifier.rarity = ModifierRarityFromString(fields[3].Get<std::string>());
        modifier.rewardMultiplier = fields[4].Get<float>();
        modifier.description = fields[5].Get<std::string>();
        modifier.mechanicsJson = fields[6].Get<std::string>();
        modifier.enabled = fields[7].Get<bool>();

        _modifiers[modifier.id] = modifier;
        ++count;

    } while (result->NextRow());

    LOG_INFO("module.bounty", "Loaded {} modifiers from bounty_modifiers", count);
    return count > 0;
}

bool BountyMgr::LoadActiveBounties()
{
    QueryResult result = WorldDatabase.Query(
        "SELECT id, bounty_type, slot, creature_entry, modifier_ids, token_reward, "
        "UNIX_TIMESTAMP(reset_time), first_killer_guid, UNIX_TIMESTAMP(first_kill_time) "
        "FROM bounty_active_bounties "
        "WHERE reset_time > NOW()"
    );

    if (!result)
    {
        // No active bounties - not necessarily an error
        return true;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();

        ActiveBounty bounty;
        bounty.id = fields[0].Get<uint32>();
        bounty.bountyType = static_cast<BountyType>(fields[1].Get<uint8>());
        bounty.slot = fields[2].Get<uint8>();
        bounty.creatureEntry = fields[3].Get<uint32>();

        // Parse modifier IDs (comma-separated string)
        std::string modifierIdsStr = fields[4].Get<std::string>();
        std::stringstream ss(modifierIdsStr);
        std::string token;
        while (std::getline(ss, token, ','))
        {
            bounty.modifierIds.push_back(static_cast<uint8>(std::stoul(token)));
        }

        bounty.tokenReward = fields[5].Get<uint16>();
        bounty.resetTime = fields[6].Get<uint32>();
        bounty.firstKillerGuid = fields[7].Get<uint64>();
        bounty.firstKillTime = fields[8].Get<uint32>();

        _activeBounties[bounty.creatureEntry] = bounty;
        ++count;

    } while (result->NextRow());

    LOG_INFO("module.bounty", "Loaded {} active bounties", count);
    return true;
}

// ========================================
// Boss Pool Queries
// ========================================

const BossEntry* BountyMgr::GetBossEntry(uint32 entry) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    auto it = _bossPool.find(entry);
    return (it != _bossPool.end()) ? &it->second : nullptr;
}

std::vector<const BossEntry*> BountyMgr::GetBossesByType(BossType type, bool enabledOnly) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    std::vector<const BossEntry*> result;
    result.reserve(_bossPool.size());

    for (const auto& [entry, boss] : _bossPool)
    {
        if (boss.type == type && (!enabledOnly || boss.enabled))
        {
            result.push_back(&boss);
        }
    }

    return result;
}

size_t BountyMgr::GetBossPoolSize(bool enabledOnly) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    if (!enabledOnly)
    {
        return _bossPool.size();
    }

    return std::count_if(_bossPool.begin(), _bossPool.end(),
        [](const auto& pair) { return pair.second.enabled; });
}

// ========================================
// Modifier Queries
// ========================================

const ModifierEntry* BountyMgr::GetModifierEntry(uint8 id) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    auto it = _modifiers.find(id);
    return (it != _modifiers.end()) ? &it->second : nullptr;
}

std::vector<const ModifierEntry*> BountyMgr::GetModifiersByRarity(ModifierRarity rarity, bool enabledOnly) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    std::vector<const ModifierEntry*> result;
    result.reserve(_modifiers.size());

    for (const auto& [id, modifier] : _modifiers)
    {
        if (modifier.rarity == rarity && (!enabledOnly || modifier.enabled))
        {
            result.push_back(&modifier);
        }
    }

    return result;
}

// ========================================
// Active Bounty Queries
// ========================================

bool BountyMgr::IsBountyBoss(uint32 creatureEntry) const
{
    std::lock_guard<std::mutex> lock(_mutex);
    return _activeBounties.find(creatureEntry) != _activeBounties.end();
}

const ActiveBounty* BountyMgr::GetActiveBounty(uint32 creatureEntry) const
{
    std::lock_guard<std::mutex> lock(_mutex);

    auto it = _activeBounties.find(creatureEntry);
    return (it != _activeBounties.end()) ? &it->second : nullptr;
}

std::vector<const ActiveBounty*> BountyMgr::GetActiveDailyBounties() const
{
    std::lock_guard<std::mutex> lock(_mutex);

    std::vector<const ActiveBounty*> result;
    result.reserve(_dailyBountyCount);

    for (const auto& [entry, bounty] : _activeBounties)
    {
        if (bounty.bountyType == BOUNTY_TYPE_DAILY)
        {
            result.push_back(&bounty);
        }
    }

    // Sort by slot number
    std::sort(result.begin(), result.end(),
        [](const ActiveBounty* a, const ActiveBounty* b) { return a->slot < b->slot; });

    return result;
}

const ActiveBounty* BountyMgr::GetActiveWeeklyBounty() const
{
    std::lock_guard<std::mutex> lock(_mutex);

    for (const auto& [entry, bounty] : _activeBounties)
    {
        if (bounty.bountyType == BOUNTY_TYPE_WEEKLY)
        {
            return &bounty;
        }
    }

    return nullptr;
}

// ========================================
// Reward Calculation
// ========================================

uint16 BountyMgr::CalculateTokenReward(uint8 modifierCount) const
{
    // NOTE: No mutex lock here - called from already-locked contexts
    if (modifierCount == 0 || _tokenRewards.empty())
    {
        return 0;
    }

    // Use last value for counts beyond array size
    size_t index = std::min(static_cast<size_t>(modifierCount - 1), _tokenRewards.size() - 1);
    return _tokenRewards[index];
}

uint8 BountyMgr::CalculateLootMultiplier(uint8 modifierCount) const
{
    // Simple formula: 1 extra roll per modifier
    // Config option: BountyRewards.ExtraLootMultiplier can override this
    uint8 baseMultiplier = sConfigMgr->GetOption<uint8>("BountyRewards.ExtraLootMultiplier", 2);
    return modifierCount * baseMultiplier;
}

std::vector<uint8> BountyMgr::GenerateRandomModifiers(uint8 count) const
{
    std::vector<uint8> result;

    if (count == 0 || _modifiers.empty())
    {
        return result;
    }

    // Build list of enabled modifier IDs
    std::vector<uint8> availableModifiers;
    for (const auto& [id, modifier] : _modifiers)
    {
        if (modifier.enabled)
        {
            availableModifiers.push_back(id);
        }
    }

    if (availableModifiers.empty())
    {
        return result;
    }

    // Ensure count doesn't exceed available modifiers
    count = std::min(count, static_cast<uint8>(availableModifiers.size()));

    // Randomly select modifiers without replacement
    while (result.size() < count)
    {
        size_t index = urand(0, availableModifiers.size() - 1);
        uint8 modifierId = availableModifiers[index];

        // Check if not already selected
        if (std::find(result.begin(), result.end(), modifierId) == result.end())
        {
            result.push_back(modifierId);
        }
    }

    return result;
}

// ========================================
// Helper Implementations (BountyStructs.h)
// ========================================

uint8 BossEntry::RollModifierCount() const
{
    return urand(minModifiers, maxModifiers);
}

bool ActiveBounty::HasModifier(uint8 modifierId) const
{
    return std::find(modifierIds.begin(), modifierIds.end(), modifierId) != modifierIds.end();
}

// ========================================
// Rotation Logic
// ========================================

bool BountyMgr::GenerateDailyBounties()
{
    std::lock_guard<std::mutex> lock(_mutex);

    if (!_enabled || !_initialized)
    {
        return false;
    }

    LOG_INFO("module.bounty", "Generating daily bounties...");

    // Clear existing daily bounties
    ClearExpiredBounties(BOUNTY_TYPE_DAILY);

    // Select dungeon bosses (use what we have, don't require exact count)
    std::vector<const BossEntry*> dungeonBosses = SelectRandomBosses(BOSS_TYPE_DUNGEON, _dailyDungeonCount);
    if (dungeonBosses.empty())
    {
        LOG_WARN("module.bounty", "No dungeon bosses available for daily bounties");
    }
    else if (dungeonBosses.size() < _dailyDungeonCount)
    {
        LOG_WARN("module.bounty", "Only {} dungeon bosses available (wanted {}), using all",
                 dungeonBosses.size(), _dailyDungeonCount);
    }

    // Select raid bosses (use what we have, don't require exact count)
    std::vector<const BossEntry*> raidBosses = SelectRandomBosses(BOSS_TYPE_RAID, _dailyRaidCount);
    if (raidBosses.empty())
    {
        LOG_WARN("module.bounty", "No raid bosses available for daily bounties");
    }
    else if (raidBosses.size() < _dailyRaidCount)
    {
        LOG_WARN("module.bounty", "Only {} raid bosses available (wanted {}), using all",
                 raidBosses.size(), _dailyRaidCount);
    }

    // If we have no bosses at all, that's an error
    if (dungeonBosses.empty() && raidBosses.empty())
    {
        LOG_ERROR("module.bounty", "No bosses available for daily bounties!");
        return false;
    }

    // Calculate reset time
    time_t resetTime = CalculateResetTime(BOUNTY_TYPE_DAILY);

    // Generate bounties for dungeon bosses (slots 1-5)
    uint8 slot = 1;
    for (const BossEntry* boss : dungeonBosses)
    {
        ActiveBounty bounty;
        bounty.bountyType = BOUNTY_TYPE_DAILY;
        bounty.slot = slot++;
        bounty.creatureEntry = boss->entry;
        bounty.modifierIds = AssignRandomModifiers(boss);
        bounty.tokenReward = CalculateTokenReward(bounty.GetModifierCount());
        bounty.resetTime = resetTime;

        if (!SaveBountyToDatabase(bounty))
        {
            LOG_ERROR("module.bounty", "Failed to save daily bounty for boss {}", boss->entry);
            return false;
        }

        _activeBounties[bounty.creatureEntry] = bounty;
    }

    // Generate bounties for raid bosses (slots 6-7)
    for (const BossEntry* boss : raidBosses)
    {
        ActiveBounty bounty;
        bounty.bountyType = BOUNTY_TYPE_DAILY;
        bounty.slot = slot++;
        bounty.creatureEntry = boss->entry;
        bounty.modifierIds = AssignRandomModifiers(boss);
        bounty.tokenReward = CalculateTokenReward(bounty.GetModifierCount());
        bounty.resetTime = resetTime;

        if (!SaveBountyToDatabase(bounty))
        {
            LOG_ERROR("module.bounty", "Failed to save daily bounty for boss {}", boss->entry);
            return false;
        }

        _activeBounties[bounty.creatureEntry] = bounty;
    }

    uint32 totalGenerated = static_cast<uint32>(dungeonBosses.size() + raidBosses.size());
    LOG_INFO("module.bounty", "Generated {} daily bounties successfully ({} dungeon, {} raid)",
             totalGenerated, dungeonBosses.size(), raidBosses.size());
    return true;
}

bool BountyMgr::GenerateWeeklyBounty()
{
    std::lock_guard<std::mutex> lock(_mutex);

    if (!_enabled || !_initialized)
    {
        return false;
    }

    LOG_INFO("module.bounty", "Generating weekly bounty...");

    // Clear existing weekly bounty
    ClearExpiredBounties(BOUNTY_TYPE_WEEKLY);

    // Get high-tier raid bosses (tier 4-5)
    std::vector<const BossEntry*> eligibleBosses;
    for (const auto& [entry, boss] : _bossPool)
    {
        if (boss.type == BOSS_TYPE_RAID && boss.tier >= 4 && boss.enabled)
        {
            eligibleBosses.push_back(&boss);
        }
    }

    if (eligibleBosses.empty())
    {
        LOG_ERROR("module.bounty", "No eligible high-tier raid bosses for weekly bounty");
        return false;
    }

    // Select random boss (weighted)
    uint32 totalWeight = 0;
    for (const BossEntry* boss : eligibleBosses)
    {
        totalWeight += boss->weight;
    }

    uint32 roll = urand(0, totalWeight - 1);
    const BossEntry* selectedBoss = nullptr;
    uint32 currentWeight = 0;

    for (const BossEntry* boss : eligibleBosses)
    {
        currentWeight += boss->weight;
        if (roll < currentWeight)
        {
            selectedBoss = boss;
            break;
        }
    }

    if (!selectedBoss)
    {
        LOG_ERROR("module.bounty", "Failed to select weekly boss");
        return false;
    }

    // Create weekly bounty with 4-6 modifiers
    ActiveBounty bounty;
    bounty.bountyType = BOUNTY_TYPE_WEEKLY;
    bounty.slot = 0; // Weekly has no slot
    bounty.creatureEntry = selectedBoss->entry;

    // Assign 4-6 modifiers
    uint8 modifierCount = urand(4, 6);
    modifierCount = std::min(modifierCount, selectedBoss->maxModifiers);
    modifierCount = std::max(modifierCount, selectedBoss->minModifiers);

    bounty.modifierIds = AssignRandomModifiers(selectedBoss);
    // Ensure we have the right count (AssignRandomModifiers uses boss min/max, we want 4-6)
    while (bounty.modifierIds.size() < modifierCount && bounty.modifierIds.size() < _modifiers.size())
    {
        uint8 randomModifierId = urand(1, static_cast<uint8>(_modifiers.size()));
        if (std::find(bounty.modifierIds.begin(), bounty.modifierIds.end(), randomModifierId) == bounty.modifierIds.end())
        {
            auto it = _modifiers.find(randomModifierId);
            if (it != _modifiers.end() && it->second.enabled)
            {
                bounty.modifierIds.push_back(randomModifierId);
            }
        }
    }

    bounty.tokenReward = CalculateTokenReward(bounty.GetModifierCount());
    bounty.resetTime = CalculateResetTime(BOUNTY_TYPE_WEEKLY);

    if (!SaveBountyToDatabase(bounty))
    {
        LOG_ERROR("module.bounty", "Failed to save weekly bounty for boss {}", selectedBoss->entry);
        return false;
    }

    _activeBounties[bounty.creatureEntry] = bounty;

    LOG_INFO("module.bounty", "Generated weekly bounty: {} with {} modifiers",
             selectedBoss->name, bounty.GetModifierCount());
    return true;
}

bool BountyMgr::ActivateBountyForTesting(const ActiveBounty& bounty)
{
    std::lock_guard<std::mutex> lock(_mutex);

    // Save to database
    if (!SaveBountyToDatabase(bounty))
    {
        LOG_ERROR("module.bounty", "Failed to save test bounty for boss {}", bounty.creatureEntry);
        return false;
    }

    // Add to active bounties
    _activeBounties[bounty.creatureEntry] = bounty;

    LOG_INFO("module.bounty", "Activated test bounty: creature {} with {} modifiers",
             bounty.creatureEntry, bounty.GetModifierCount());
    return true;
}

void BountyMgr::RefreshIfNeeded()
{
    std::lock_guard<std::mutex> lock(_mutex);

    if (!_enabled || !_initialized)
    {
        return;
    }

    time_t now = time(nullptr);

    // Check daily reset
    if (now >= _nextDailyReset)
    {
        LOG_INFO("module.bounty", "Daily reset triggered");
        GenerateDailyBounties();
        _nextDailyReset = CalculateResetTime(BOUNTY_TYPE_DAILY);
    }

    // Check weekly reset
    if (now >= _nextWeeklyReset)
    {
        LOG_INFO("module.bounty", "Weekly reset triggered");
        GenerateWeeklyBounty();
        _nextWeeklyReset = CalculateResetTime(BOUNTY_TYPE_WEEKLY);
    }
}

// ========================================
// Generation Helpers
// ========================================

std::vector<const BossEntry*> BountyMgr::SelectRandomBosses(BossType type, uint8 count)
{
    std::vector<const BossEntry*> result;

    // Get all eligible bosses of this type
    std::vector<const BossEntry*> eligible;
    uint32 totalWeight = 0;

    for (const auto& [entry, boss] : _bossPool)
    {
        if (boss.type == type && boss.enabled)
        {
            eligible.push_back(&boss);
            totalWeight += boss.weight;
        }
    }

    if (eligible.empty())
    {
        LOG_WARN("module.bounty", "No eligible bosses of type {}", static_cast<uint8>(type));
        return result;
    }

    if (eligible.size() < count)
    {
        LOG_WARN("module.bounty", "Not enough bosses of type {} (need {}, have {})",
                 static_cast<uint8>(type), count, eligible.size());
        count = static_cast<uint8>(eligible.size());
    }

    // Select bosses using weighted random without replacement
    for (uint8 i = 0; i < count; ++i)
    {
        if (eligible.empty())
        {
            break;
        }

        // Recalculate total weight
        totalWeight = 0;
        for (const BossEntry* boss : eligible)
        {
            totalWeight += boss->weight;
        }

        // Weighted random selection
        uint32 roll = urand(0, totalWeight - 1);
        uint32 currentWeight = 0;
        const BossEntry* selected = nullptr;
        size_t selectedIndex = 0;

        for (size_t j = 0; j < eligible.size(); ++j)
        {
            currentWeight += eligible[j]->weight;
            if (roll < currentWeight)
            {
                selected = eligible[j];
                selectedIndex = j;
                break;
            }
        }

        if (selected)
        {
            result.push_back(selected);
            eligible.erase(eligible.begin() + selectedIndex);
        }
    }

    return result;
}

std::vector<uint8> BountyMgr::AssignRandomModifiers(const BossEntry* boss)
{
    std::vector<uint8> result;

    if (!boss)
    {
        return result;
    }

    // Roll modifier count for this boss
    uint8 modifierCount = boss->RollModifierCount();

    // Build weighted modifier pool by rarity
    struct WeightedModifier
    {
        uint8 id;
        uint8 weight;
    };

    std::vector<WeightedModifier> pool;

    for (const auto& [id, modifier] : _modifiers)
    {
        if (!modifier.enabled)
        {
            continue;
        }

        // Rarity-based weights: common=100, uncommon=50, rare=20
        uint8 weight = 100;
        switch (modifier.rarity)
        {
            case MODIFIER_RARITY_UNCOMMON:
                weight = 50;
                break;
            case MODIFIER_RARITY_RARE:
                weight = 20;
                break;
            default:
                weight = 100;
                break;
        }

        pool.push_back({id, weight});
    }

    if (pool.empty())
    {
        LOG_WARN("module.bounty", "No enabled modifiers in pool");
        return result;
    }

    // Select modifiers without replacement
    for (uint8 i = 0; i < modifierCount && !pool.empty(); ++i)
    {
        // Calculate total weight
        uint32 totalWeight = 0;
        for (const auto& mod : pool)
        {
            totalWeight += mod.weight;
        }

        // Weighted random selection
        uint32 roll = urand(0, totalWeight - 1);
        uint32 currentWeight = 0;
        size_t selectedIndex = 0;

        for (size_t j = 0; j < pool.size(); ++j)
        {
            currentWeight += pool[j].weight;
            if (roll < currentWeight)
            {
                result.push_back(pool[j].id);
                selectedIndex = j;
                break;
            }
        }

        // Remove selected modifier from pool
        pool.erase(pool.begin() + selectedIndex);
    }

    return result;
}

bool BountyMgr::SaveBountyToDatabase(const ActiveBounty& bounty)
{
    // Convert modifier IDs to comma-separated string
    std::string modifierIdsStr;
    for (size_t i = 0; i < bounty.modifierIds.size(); ++i)
    {
        if (i > 0)
        {
            modifierIdsStr += ",";
        }
        modifierIdsStr += std::to_string(bounty.modifierIds[i]);
    }

    // Insert or update bounty
    WorldDatabase.Execute(
        "INSERT INTO bounty_active_bounties "
        "(bounty_type, slot, creature_entry, modifier_ids, token_reward, reset_time) "
        "VALUES ({}, {}, {}, '{}', {}, FROM_UNIXTIME({})) "
        "ON DUPLICATE KEY UPDATE "
        "modifier_ids = VALUES(modifier_ids), "
        "token_reward = VALUES(token_reward), "
        "reset_time = VALUES(reset_time)",
        static_cast<uint8>(bounty.bountyType),
        bounty.slot,
        bounty.creatureEntry,
        modifierIdsStr,
        bounty.tokenReward,
        bounty.resetTime
    );

    return true;
}

void BountyMgr::ClearExpiredBounties(BountyType type)
{
    // Remove from database
    WorldDatabase.Execute(
        "DELETE FROM bounty_active_bounties WHERE bounty_type = {} AND reset_time <= NOW()",
        static_cast<uint8>(type)
    );

    // Remove from cache
    auto it = _activeBounties.begin();
    while (it != _activeBounties.end())
    {
        if (it->second.bountyType == type && it->second.IsExpired())
        {
            it = _activeBounties.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

time_t BountyMgr::CalculateResetTime(BountyType type) const
{
    time_t now = time(nullptr);
    struct tm tmNow;

#ifdef _WIN32
    localtime_s(&tmNow, &now);
#else
    localtime_r(&now, &tmNow);
#endif

    if (type == BOUNTY_TYPE_DAILY)
    {
        // Calculate next daily reset at configured hour
        struct tm resetTm = tmNow;
        resetTm.tm_hour = _dailyResetHour;
        resetTm.tm_min = 0;
        resetTm.tm_sec = 0;

        time_t resetTime = mktime(&resetTm);

        // If reset time is in the past, add 24 hours
        if (resetTime <= now)
        {
            resetTime += 24 * 60 * 60;
        }

        return resetTime;
    }
    else // BOUNTY_TYPE_WEEKLY
    {
        // Calculate next weekly reset on configured day at configured hour
        struct tm resetTm = tmNow;
        resetTm.tm_hour = _dailyResetHour;
        resetTm.tm_min = 0;
        resetTm.tm_sec = 0;

        // Calculate days until next reset day
        int currentDay = tmNow.tm_wday; // 0-6, 0=Sunday
        int daysUntilReset = (_weeklyResetDay - currentDay + 7) % 7;

        // If it's reset day but past reset hour, reset next week
        if (daysUntilReset == 0)
        {
            time_t todayReset = mktime(&resetTm);
            if (todayReset <= now)
            {
                daysUntilReset = 7;
            }
        }

        time_t resetTime = mktime(&resetTm) + (daysUntilReset * 24 * 60 * 60);
        return resetTime;
    }
}
