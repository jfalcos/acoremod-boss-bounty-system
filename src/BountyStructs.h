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

#ifndef MODULE_BOSS_BOUNTY_STRUCTS_H
#define MODULE_BOSS_BOUNTY_STRUCTS_H

#include "Define.h"
#include <string>
#include <vector>

/**
 * @brief Boss type categorization for bounty selection
 */
enum BossType : uint8
{
    BOSS_TYPE_DUNGEON = 0,
    BOSS_TYPE_RAID    = 1,
    BOSS_TYPE_WORLD   = 2,

    MAX_BOSS_TYPES
};

/**
 * @brief Bounty type (daily vs weekly rotation)
 */
enum BountyType : uint8
{
    BOUNTY_TYPE_DAILY  = 0,
    BOUNTY_TYPE_WEEKLY = 1,

    MAX_BOUNTY_TYPES
};

/**
 * @brief Modifier rarity level
 */
enum ModifierRarity : uint8
{
    MODIFIER_RARITY_COMMON   = 0,
    MODIFIER_RARITY_UNCOMMON = 1,
    MODIFIER_RARITY_RARE     = 2,

    MAX_MODIFIER_RARITIES
};

/**
 * @brief Boss entry from bounty_boss_pool table
 *
 * Represents a boss that can be selected for bounties.
 * Immutable after loading from database.
 */
struct BossEntry
{
    uint32 entry;               ///< Creature template entry
    std::string name;           ///< Display name
    BossType type;              ///< Dungeon/Raid/World
    uint8 tier;                 ///< Difficulty tier (1-5)
    uint8 minModifiers;         ///< Minimum modifiers allowed
    uint8 maxModifiers;         ///< Maximum modifiers allowed
    uint8 weight;               ///< Selection weight (default 100)
    bool enabled;               ///< Whether boss is eligible for selection

    BossEntry()
        : entry(0), type(BOSS_TYPE_DUNGEON), tier(1),
          minModifiers(1), maxModifiers(3), weight(100), enabled(true)
    {}

    /**
     * @brief Check if this boss can have the specified modifier count
     */
    [[nodiscard]] bool CanHaveModifiers(uint8 count) const
    {
        return count >= minModifiers && count <= maxModifiers;
    }

    /**
     * @brief Get a random modifier count for this boss
     */
    [[nodiscard]] uint8 RollModifierCount() const;
};

/**
 * @brief Modifier definition from bounty_modifiers table
 *
 * Defines behavior and rewards for a boss modifier.
 * Immutable after loading from database.
 */
struct ModifierEntry
{
    uint8 id;                   ///< Modifier ID (1-10)
    std::string name;           ///< Internal name (e.g., "ENRAGED")
    std::string displayName;    ///< Display name (e.g., "Enraged")
    ModifierRarity rarity;      ///< Common/Uncommon/Rare
    float rewardMultiplier;     ///< Loot/token multiplier
    std::string description;    ///< Player-facing description
    std::string mechanicsJson;  ///< JSON config for mechanics
    bool enabled;               ///< Whether modifier is active

    ModifierEntry()
        : id(0), rarity(MODIFIER_RARITY_COMMON),
          rewardMultiplier(2.0f), enabled(true)
    {}
};

/**
 * @brief Active bounty instance
 *
 * Represents a currently active bounty (daily or weekly).
 * Created during rotation, persisted in database.
 */
struct ActiveBounty
{
    uint32 id;                          ///< Database row ID
    BountyType bountyType;              ///< Daily or Weekly
    uint8 slot;                         ///< Slot number (1-7 for daily, 0 for weekly)
    uint32 creatureEntry;               ///< Boss creature entry
    std::vector<uint8> modifierIds;     ///< Active modifier IDs
    uint16 tokenReward;                 ///< Token reward for completion
    time_t resetTime;                   ///< When bounty expires
    uint64 firstKillerGuid;             ///< First player to kill (weekly only)
    time_t firstKillTime;               ///< Time of first kill (weekly only)

    ActiveBounty()
        : id(0), bountyType(BOUNTY_TYPE_DAILY), slot(0),
          creatureEntry(0), tokenReward(0), resetTime(0),
          firstKillerGuid(0), firstKillTime(0)
    {}

    /**
     * @brief Check if bounty has expired
     */
    [[nodiscard]] bool IsExpired() const
    {
        return time(nullptr) >= resetTime;
    }

    /**
     * @brief Get number of modifiers
     */
    [[nodiscard]] uint8 GetModifierCount() const
    {
        return static_cast<uint8>(modifierIds.size());
    }

    /**
     * @brief Check if a specific modifier is active
     */
    [[nodiscard]] bool HasModifier(uint8 modifierId) const;
};

/**
 * @brief Bounty kill statistics for a player
 */
struct PlayerBountyStats
{
    uint64 guid;                    ///< Character GUID
    uint32 totalKills;              ///< Total bounty bosses killed
    uint16 dailyKills;              ///< Kills today
    uint16 weeklyKills;             ///< Kills this week
    uint8 highestModifierCount;     ///< Highest modifier boss killed
    time_t lastWeeklyClaim;         ///< Last weekly boss token claim
    uint16 weeklyBossLifetimeKills; ///< Total weekly boss kills

    PlayerBountyStats()
        : guid(0), totalKills(0), dailyKills(0), weeklyKills(0),
          highestModifierCount(0), lastWeeklyClaim(0),
          weeklyBossLifetimeKills(0)
    {}
};

/**
 * @brief Helper function to convert string to BossType
 */
inline BossType BossTypeFromString(std::string_view str)
{
    if (str == "dungeon") return BOSS_TYPE_DUNGEON;
    if (str == "raid") return BOSS_TYPE_RAID;
    if (str == "world") return BOSS_TYPE_WORLD;
    return BOSS_TYPE_DUNGEON;
}

/**
 * @brief Helper function to convert BossType to string
 */
inline std::string_view BossTypeToString(BossType type)
{
    switch (type)
    {
        case BOSS_TYPE_DUNGEON: return "dungeon";
        case BOSS_TYPE_RAID:    return "raid";
        case BOSS_TYPE_WORLD:   return "world";
        default:                return "unknown";
    }
}

/**
 * @brief Helper function to convert string to ModifierRarity
 */
inline ModifierRarity ModifierRarityFromString(std::string_view str)
{
    if (str == "common") return MODIFIER_RARITY_COMMON;
    if (str == "uncommon") return MODIFIER_RARITY_UNCOMMON;
    if (str == "rare") return MODIFIER_RARITY_RARE;
    return MODIFIER_RARITY_COMMON;
}

#endif // MODULE_BOSS_BOUNTY_STRUCTS_H
