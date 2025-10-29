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

#ifndef MODULE_BOSS_BOUNTY_MGR_H
#define MODULE_BOSS_BOUNTY_MGR_H

#include "BountyStructs.h"
#include "Define.h"
#include <memory>
#include <unordered_map>
#include <vector>
#include <mutex>

/**
 * @class BountyMgr
 * @brief Singleton manager for Boss Bounty System
 *
 * Responsibilities:
 * - Load and cache boss pool and modifiers from database
 * - Generate daily and weekly bounty rotations
 * - Provide fast lookups for active bounties
 * - Thread-safe access to bounty data
 *
 * Usage:
 * @code
 * BountyMgr* mgr = BountyMgr::instance();
 * if (mgr->IsBountyBoss(creatureEntry)) {
 *     ActiveBounty* bounty = mgr->GetActiveBounty(creatureEntry);
 *     // Process bounty...
 * }
 * @endcode
 */
class BountyMgr
{
public:
    /**
     * @brief Get singleton instance
     * @return Pointer to the singleton instance (never null)
     */
    static BountyMgr* instance()
    {
        static BountyMgr instance;
        return &instance;
    }

    // Delete copy and move constructors/operators (C++11 rule of five)
    BountyMgr(const BountyMgr&) = delete;
    BountyMgr(BountyMgr&&) = delete;
    BountyMgr& operator=(const BountyMgr&) = delete;
    BountyMgr& operator=(BountyMgr&&) = delete;

    /**
     * @brief Initialize the bounty system
     *
     * Loads configuration, boss pool, modifiers, and active bounties.
     * Must be called during server startup (WorldScript::OnStartup).
     *
     * @return true if initialization succeeded, false otherwise
     */
    bool Initialize();

    /**
     * @brief Shutdown and cleanup
     *
     * Called during server shutdown. Clears all cached data.
     */
    void Shutdown();

    /**
     * @brief Check if bounty system is enabled
     * @return true if system is enabled via config
     */
    [[nodiscard]] bool IsEnabled() const { return _enabled; }

    // ========================================
    // Boss Pool Queries
    // ========================================

    /**
     * @brief Get boss entry by creature entry
     * @param entry Creature template entry
     * @return Pointer to BossEntry, or nullptr if not found
     */
    [[nodiscard]] const BossEntry* GetBossEntry(uint32 entry) const;

    /**
     * @brief Get all bosses of a specific type
     * @param type Boss type filter
     * @param enabledOnly Only return enabled bosses
     * @return Vector of boss entries
     */
    [[nodiscard]] std::vector<const BossEntry*> GetBossesByType(
        BossType type,
        bool enabledOnly = true) const;

    /**
     * @brief Get total number of bosses in pool
     * @param enabledOnly Only count enabled bosses
     * @return Boss count
     */
    [[nodiscard]] size_t GetBossPoolSize(bool enabledOnly = true) const;

    // ========================================
    // Modifier Queries
    // ========================================

    /**
     * @brief Get modifier entry by ID
     * @param id Modifier ID (1-10)
     * @return Pointer to ModifierEntry, or nullptr if not found
     */
    [[nodiscard]] const ModifierEntry* GetModifierEntry(uint8 id) const;

    /**
     * @brief Get all modifiers of a specific rarity
     * @param rarity Rarity filter
     * @param enabledOnly Only return enabled modifiers
     * @return Vector of modifier entries
     */
    [[nodiscard]] std::vector<const ModifierEntry*> GetModifiersByRarity(
        ModifierRarity rarity,
        bool enabledOnly = true) const;

    // ========================================
    // Active Bounty Queries
    // ========================================

    /**
     * @brief Check if a creature is currently a bounty boss
     * @param creatureEntry Creature template entry
     * @return true if creature is an active bounty
     */
    [[nodiscard]] bool IsBountyBoss(uint32 creatureEntry) const;

    /**
     * @brief Get active bounty for a creature
     * @param creatureEntry Creature template entry
     * @return Pointer to ActiveBounty, or nullptr if not a bounty
     */
    [[nodiscard]] const ActiveBounty* GetActiveBounty(uint32 creatureEntry) const;

    /**
     * @brief Get all active daily bounties
     * @return Vector of active daily bounties (up to 7)
     */
    [[nodiscard]] std::vector<const ActiveBounty*> GetActiveDailyBounties() const;

    /**
     * @brief Get active weekly bounty
     * @return Pointer to weekly bounty, or nullptr if none active
     */
    [[nodiscard]] const ActiveBounty* GetActiveWeeklyBounty() const;

    // ========================================
    // Bounty Generation
    // ========================================

    /**
     * @brief Generate new daily bounties
     *
     * Selects 7 bosses (5 dungeon, 2 raid) with random modifiers.
     * Clears old bounties and persists new ones to database.
     *
     * @return true if generation succeeded
     */
    bool GenerateDailyBounties();

    /**
     * @brief Generate new weekly bounty
     *
     * Selects 1 high-tier raid boss with 4-6 modifiers.
     *
     * @return true if generation succeeded
     */
    bool GenerateWeeklyBounty();

    /**
     * @brief Refresh bounties if needed
     *
     * Checks reset times and regenerates bounties if expired.
     * Called periodically by WorldScript::OnUpdate.
     */
    void RefreshIfNeeded();

    /**
     * @brief Manually activate a bounty for testing (GM command)
     *
     * Adds the bounty to slot 1 of daily bounties, overriding existing slot 1.
     * For testing purposes only.
     *
     * @param bounty The bounty to activate
     * @return true if activation succeeded
     */
    bool ActivateBountyForTesting(const ActiveBounty& bounty);

    // ========================================
    // Reward Calculation
    // ========================================

    /**
     * @brief Calculate token reward for a bounty
     * @param modifierCount Number of modifiers (1-6)
     * @return Token reward amount
     */
    [[nodiscard]] uint16 CalculateTokenReward(uint8 modifierCount) const;

    /**
     * @brief Generate random modifier IDs (for testing/GM commands)
     * @param count Number of modifiers to generate
     * @return Vector of random modifier IDs
     */
    [[nodiscard]] std::vector<uint8> GenerateRandomModifiers(uint8 count) const;

    /**
     * @brief Calculate loot multiplier for a bounty
     * @param modifierCount Number of modifiers (1-6)
     * @return Extra loot rolls to generate
     */
    [[nodiscard]] uint8 CalculateLootMultiplier(uint8 modifierCount) const;

private:
    /**
     * @brief Private constructor (singleton pattern)
     */
    BountyMgr();

    /**
     * @brief Private destructor
     */
    ~BountyMgr();

    // ========================================
    // Initialization Helpers
    // ========================================

    /**
     * @brief Load configuration from BossBounty.conf
     * @return true if config loaded successfully
     */
    bool LoadConfiguration();

    /**
     * @brief Load boss pool from database
     * @return true if load succeeded
     */
    bool LoadBossPool();

    /**
     * @brief Load modifiers from database
     * @return true if load succeeded
     */
    bool LoadModifiers();

    /**
     * @brief Load active bounties from database
     * @return true if load succeeded
     */
    bool LoadActiveBounties();

    // ========================================
    // Generation Helpers
    // ========================================

    /**
     * @brief Select random bosses for daily rotation
     * @param type Boss type to select from
     * @param count Number to select
     * @return Vector of selected boss entries
     */
    std::vector<const BossEntry*> SelectRandomBosses(BossType type, uint8 count);

    /**
     * @brief Assign random modifiers to a boss
     * @param boss Boss to assign modifiers to
     * @return Vector of selected modifier IDs
     */
    std::vector<uint8> AssignRandomModifiers(const BossEntry* boss);

    /**
     * @brief Persist bounty to database
     * @param bounty Bounty to save
     * @return true if save succeeded
     */
    bool SaveBountyToDatabase(const ActiveBounty& bounty);

    /**
     * @brief Clear expired bounties from database
     * @param type Bounty type to clear
     */
    void ClearExpiredBounties(BountyType type);

    /**
     * @brief Calculate reset time for bounties
     * @param type Bounty type
     * @return Unix timestamp for next reset
     */
    [[nodiscard]] time_t CalculateResetTime(BountyType type) const;

    // ========================================
    // Member Variables
    // ========================================

    bool _enabled;                                          ///< System enabled flag
    bool _initialized;                                      ///< Initialization complete flag

    // Configuration values (loaded from .conf)
    uint8 _dailyResetHour;                                  ///< Hour for daily reset (0-23)
    uint8 _weeklyResetDay;                                  ///< Day for weekly reset (0-6, 0=Sunday)
    uint8 _dailyBountyCount;                                ///< Total daily bounties (default 7)
    uint8 _dailyDungeonCount;                               ///< Dungeon bosses per day (default 5)
    uint8 _dailyRaidCount;                                  ///< Raid bosses per day (default 2)
    std::vector<uint16> _tokenRewards;                      ///< Token rewards per modifier count

    // Cached data (loaded from database)
    std::unordered_map<uint32, BossEntry> _bossPool;        ///< Boss pool by creature entry
    std::unordered_map<uint8, ModifierEntry> _modifiers;    ///< Modifiers by ID
    std::unordered_map<uint32, ActiveBounty> _activeBounties; ///< Active bounties by creature entry

    // Thread safety
    mutable std::mutex _mutex;                              ///< Protects all data structures

    // Cached reset times
    time_t _nextDailyReset;                                 ///< Next daily reset time
    time_t _nextWeeklyReset;                                ///< Next weekly reset time
};

/**
 * @brief Macro for easy access to BountyMgr singleton
 */
#define sBountyMgr BountyMgr::instance()

#endif // MODULE_BOSS_BOUNTY_MGR_H
