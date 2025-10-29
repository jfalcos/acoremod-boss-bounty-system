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

#ifndef MODULE_BOSS_BOUNTY_CREATURE_SCRIPT_H
#define MODULE_BOSS_BOUNTY_CREATURE_SCRIPT_H

#include "ScriptMgr.h"
#include "Creature.h"

/**
 * @brief AllCreatureScript for applying bounty modifiers to bosses
 *
 * Hooks into creature events to:
 * - Detect when a bounty boss spawns
 * - Apply modifier effects when entering combat
 * - Handle modifier-specific mechanics during combat
 */
class BountyCreatureScript : public AllCreatureScript
{
public:
    BountyCreatureScript() : AllCreatureScript("BountyCreatureScript") {}

    /**
     * @brief Called on all creature updates
     *
     * Used to detect when a bounty boss enters combat and apply modifiers.
     *
     * @param creature The creature being updated
     * @param diff Time since last update
     */
    void OnAllCreatureUpdate(Creature* creature, uint32 diff) override;

private:
    /**
     * @brief Apply all modifiers to a bounty boss
     *
     * @param creature The bounty boss
     * @param modifierIds List of modifier IDs to apply
     */
    void ApplyModifiers(Creature* creature, const std::vector<uint8>& modifierIds);

    /**
     * @brief Apply a single modifier to a boss
     *
     * @param creature The bounty boss
     * @param modifierId The modifier ID to apply (1-10)
     */
    void ApplyModifier(Creature* creature, uint8 modifierId);

    // ========================================
    // Modifier Implementations
    // ========================================

    /**
     * @brief Apply Enraged modifier
     *
     * Effects: +100% damage, +20% attack speed
     *
     * @param creature The bounty boss
     */
    void ApplyEnraged(Creature* creature);

    /**
     * @brief Apply Fortified modifier
     *
     * Effects: +50% health, -20% damage taken
     *
     * @param creature The bounty boss
     */
    void ApplyFortified(Creature* creature);

    /**
     * @brief Apply Shielded modifier
     *
     * Effects: Damage absorption shield
     *
     * @param creature The bounty boss
     */
    void ApplyShielded(Creature* creature);

    /**
     * @brief Apply Splitting modifier
     *
     * Effects: Summons copies at 25% health
     *
     * @param creature The bounty boss
     */
    void ApplySplitting(Creature* creature);

    /**
     * @brief Apply Regenerating modifier
     *
     * Effects: Health regeneration over time
     *
     * @param creature The bounty boss
     */
    void ApplyRegenerating(Creature* creature);

    /**
     * @brief Apply Reflecting modifier
     *
     * Effects: Reflects damage back to attackers
     *
     * @param creature The bounty boss
     */
    void ApplyReflecting(Creature* creature);

    /**
     * @brief Apply Vampiric modifier
     *
     * Effects: Lifesteals on attacks
     *
     * @param creature The bounty boss
     */
    void ApplyVampiric(Creature* creature);

    /**
     * @brief Apply Chaotic modifier
     *
     * Effects: Random effects every 30 seconds
     *
     * @param creature The bounty boss
     */
    void ApplyChaotic(Creature* creature);

    /**
     * @brief Apply Lightning-Touched modifier
     *
     * Effects: Chain lightning attacks
     *
     * @param creature The bounty boss
     */
    void ApplyLightningTouched(Creature* creature);

    /**
     * @brief Apply Unstoppable modifier
     *
     * Effects: Immune to stuns/slows
     *
     * @param creature The bounty boss
     */
    void ApplyUnstoppable(Creature* creature);

    // ========================================
    // Periodic Modifier Handlers
    // ========================================

    /**
     * @brief Handle Splitting periodic effect
     *
     * Summons a copy of the boss when health drops to 25%
     *
     * @param creature The bounty boss
     */
    void HandleSplitting(Creature* creature);

    /**
     * @brief Handle Regenerating periodic effect
     *
     * Regenerates 2% health every 2 seconds
     *
     * @param creature The bounty boss
     */
    void HandleRegenerating(Creature* creature);

    /**
     * @brief Handle Chaotic periodic effect
     *
     * Teleports random player every 30 seconds
     *
     * @param creature The bounty boss
     */
    void HandleChaotic(Creature* creature);

    /**
     * @brief Handle Lightning-Touched periodic effect
     *
     * Casts chain lightning every 8 seconds
     *
     * @param creature The bounty boss
     */
    void HandleLightningTouched(Creature* creature);
};

/**
 * @brief Register BountyCreatureScript with script system
 */
void AddSC_BountyCreatureScript();

#endif // MODULE_BOSS_BOUNTY_CREATURE_SCRIPT_H
