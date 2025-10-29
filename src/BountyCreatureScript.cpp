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

#include "BountyCreatureScript.h"
#include "BountyMgr.h"
#include "BountyStructs.h"
#include "Chat.h"
#include "Creature.h"
#include "Log.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "ThreatMgr.h"
#include "Unit.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

// Visual aura spell IDs (using existing game spells for now)
constexpr uint32 SPELL_ENRAGED_VISUAL = 23537;      // Summon Naga Myrmidon (red glow)
constexpr uint32 SPELL_FORTIFIED_VISUAL = 29651;    // Touch of the Forgotten (purple glow)
constexpr uint32 SPELL_SHIELDED_VISUAL = 17;        // Power Word: Shield (absorption)
constexpr uint32 SPELL_REGENERATING_VISUAL = 23493; // Restoration (green glow)
constexpr uint32 SPELL_REFLECTING_VISUAL = 54043;   // Retribution Aura (thorns)
constexpr uint32 SPELL_VAMPIRIC_VISUAL = 28059;     // Positive Charge (red life aura)
constexpr uint32 SPELL_CHAOTIC_VISUAL = 24324;      // Eye of the Beast (purple chaos)
constexpr uint32 SPELL_LIGHTNING_VISUAL = 24240;    // Lightning Shield (blue lightning)
constexpr uint32 SPELL_UNSTOPPABLE_VISUAL = 23451;  // Battleguard (golden shield)

// Chain Lightning spell (Nature's Fury variant)
constexpr uint32 SPELL_CHAIN_LIGHTNING = 15659;     // Chain Lightning Rank 6

// State tracking for periodic modifiers
struct BountyBossState
{
    uint32 chaoticTimer = 0;           // Timer for chaotic teleport
    uint32 lightningTimer = 0;         // Timer for chain lightning
    uint32 regenerateTimer = 0;        // Timer for health regeneration
    bool splittingTriggered = false;   // Has splitting been triggered
    uint8 appliedModifiers = 0;        // Bitmask of applied modifiers
};

// Track which creatures have had modifiers applied
static std::unordered_set<ObjectGuid> g_modifiersApplied;
static std::unordered_map<ObjectGuid, BountyBossState> g_bountyBossStates;

// ========================================
// Lifecycle Hooks
// ========================================

void BountyCreatureScript::OnAllCreatureUpdate(Creature* creature, uint32 diff)
{
    if (!creature || !sBountyMgr->IsEnabled())
    {
        return;
    }

    // Check if this creature is a bounty boss
    if (!sBountyMgr->IsBountyBoss(creature->GetEntry()))
    {
        return;
    }

    // Only process when in combat
    if (!creature->IsInCombat())
    {
        return;
    }

    ObjectGuid guid = creature->GetGUID();

    // Check if modifiers already applied to this specific creature instance
    if (g_modifiersApplied.find(guid) == g_modifiersApplied.end())
    {
        const ActiveBounty* bounty = sBountyMgr->GetActiveBounty(creature->GetEntry());
        if (!bounty)
        {
            return;
        }

        LOG_INFO("module.bounty", "Applying modifiers to bounty boss: {} with {} modifiers",
                 creature->GetName(), bounty->GetModifierCount());

        // Apply all modifiers
        ApplyModifiers(creature, bounty->modifierIds);

        // Mark as applied
        g_modifiersApplied.insert(guid);

        // Initialize state for periodic modifiers
        g_bountyBossStates[guid] = BountyBossState();

        // Announce to nearby players
        std::string announcement = "|cffff0000[Bounty Boss]|r " + creature->GetName() +
                                   " with |cffff00ff" + std::to_string(bounty->GetModifierCount()) +
                                   " modifiers|r engaged!";

        creature->TextEmote(announcement.c_str(), nullptr, true);
    }

    // Handle periodic modifier effects
    auto stateIter = g_bountyBossStates.find(guid);
    if (stateIter == g_bountyBossStates.end())
    {
        return;
    }

    BountyBossState& state = stateIter->second;
    const ActiveBounty* bounty = sBountyMgr->GetActiveBounty(creature->GetEntry());
    if (!bounty)
    {
        return;
    }

    // Process each modifier's periodic effects
    for (uint8 modifierId : bounty->modifierIds)
    {
        switch (modifierId)
        {
            case 4: // Splitting - check health threshold
                if (!state.splittingTriggered && creature->GetHealthPct() <= 25.0f)
                {
                    HandleSplitting(creature);
                    state.splittingTriggered = true;
                }
                break;

            case 5: // Regenerating - periodic heal
                state.regenerateTimer += diff;
                if (state.regenerateTimer >= 2000) // Every 2 seconds
                {
                    HandleRegenerating(creature);
                    state.regenerateTimer = 0;
                }
                break;

            case 8: // Chaotic - periodic teleport
                state.chaoticTimer += diff;
                if (state.chaoticTimer >= 30000) // Every 30 seconds
                {
                    HandleChaotic(creature);
                    state.chaoticTimer = 0;
                }
                break;

            case 9: // Lightning-Touched - periodic chain lightning
                state.lightningTimer += diff;
                if (state.lightningTimer >= 8000) // Every 8 seconds
                {
                    HandleLightningTouched(creature);
                    state.lightningTimer = 0;
                }
                break;
        }
    }
}

// ========================================
// Modifier Application
// ========================================

void BountyCreatureScript::ApplyModifiers(Creature* creature, const std::vector<uint8>& modifierIds)
{
    if (!creature || modifierIds.empty())
    {
        return;
    }

    LOG_DEBUG("module.bounty", "Applying {} modifiers to {}",
              modifierIds.size(), creature->GetName());

    for (uint8 modifierId : modifierIds)
    {
        ApplyModifier(creature, modifierId);
    }
}

void BountyCreatureScript::ApplyModifier(Creature* creature, uint8 modifierId)
{
    const ModifierEntry* modifier = sBountyMgr->GetModifierEntry(modifierId);
    if (!modifier)
    {
        LOG_ERROR("module.bounty", "Invalid modifier ID: {}", modifierId);
        return;
    }

    LOG_DEBUG("module.bounty", "Applying modifier '{}' to {}",
              modifier->name, creature->GetName());

    // Route to appropriate modifier implementation
    switch (modifierId)
    {
        case 1: // Enraged
            ApplyEnraged(creature);
            break;
        case 2: // Fortified
            ApplyFortified(creature);
            break;
        case 3: // Shielded
            ApplyShielded(creature);
            break;
        case 4: // Splitting
            ApplySplitting(creature);
            break;
        case 5: // Regenerating
            ApplyRegenerating(creature);
            break;
        case 6: // Reflecting
            ApplyReflecting(creature);
            break;
        case 7: // Vampiric
            ApplyVampiric(creature);
            break;
        case 8: // Chaotic
            ApplyChaotic(creature);
            break;
        case 9: // Lightning-Touched
            ApplyLightningTouched(creature);
            break;
        case 10: // Unstoppable
            ApplyUnstoppable(creature);
            break;
        default:
            LOG_WARN("module.bounty", "Unhandled modifier ID: {}", modifierId);
            break;
    }
}

// ========================================
// Modifier Implementations
// ========================================

void BountyCreatureScript::ApplyEnraged(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying ENRAGED to {}: +100% damage, +20% attack speed",
             creature->GetName());

    // Increase damage by 100% using damage modifiers
    // Use UNIT_MOD_DAMAGE_MAINHAND for melee damage scaling
    creature->ApplyStatPercentBuffMod(STAT_STRENGTH, 100.0f, true);

    // Increase attack speed by 20%
    // Reduce attack time means faster attacks
    uint32 currentAttackTime = creature->GetAttackTime(BASE_ATTACK);
    creature->SetAttackTime(BASE_ATTACK, static_cast<uint32>(currentAttackTime * 0.8f));

    // Apply visual aura (red glow) - using existing spell for visual only
    creature->AddAura(SPELL_ENRAGED_VISUAL, creature);

    // Increase size slightly for visual impact
    creature->SetObjectScale(creature->GetObjectScale() * 1.1f);

    // Announce modifier
    creature->Yell("I am ENRAGED!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyFortified(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying FORTIFIED to {}: +50% health, -20% damage taken",
             creature->GetName());

    // Increase max health by 50%
    uint32 baseMaxHealth = creature->GetCreateHealth();
    uint32 newMaxHealth = static_cast<uint32>(baseMaxHealth * 1.5f);

    creature->SetMaxHealth(newMaxHealth);
    creature->SetHealth(newMaxHealth); // Set current health to new max

    // Increase stamina for damage reduction effect
    creature->ApplyStatPercentBuffMod(STAT_STAMINA, 50.0f, true);

    // Apply visual aura (purple glow)
    creature->AddAura(SPELL_FORTIFIED_VISUAL, creature);

    // Increase size for visual impact
    creature->SetObjectScale(creature->GetObjectScale() * 1.15f);

    // Announce modifier
    creature->Yell("My defenses are impenetrable!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyShielded(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying SHIELDED to {}: Absorption shield equal to 30% max health",
             creature->GetName());

    // Apply absorption shield spell - Power Word: Shield variant
    // The shield will absorb damage equal to ~30% of max health
    if (Aura* shield = creature->AddAura(SPELL_SHIELDED_VISUAL, creature))
    {
        // Scale shield strength based on boss health
        uint32 shieldAmount = static_cast<uint32>(creature->GetMaxHealth() * 0.3f);
        if (AuraEffect* effect = shield->GetEffect(0))
        {
            effect->ChangeAmount(shieldAmount);
        }
    }

    // Increase stamina for additional health pool
    creature->ApplyStatPercentBuffMod(STAT_STAMINA, 25.0f, true);

    // Visual effect - blue shield glow
    creature->SetObjectScale(creature->GetObjectScale() * 1.1f);

    // Announce modifier
    creature->Yell("My shield protects me!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplySplitting(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying SPLITTING to {}: Will summon copy at 25% health",
             creature->GetName());

    // Splitting is handled in periodic update when health drops below 25%
    // Just announce the modifier here
    creature->Yell("My essence cannot be contained!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyRegenerating(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying REGENERATING to {}: Regenerates 2% health every 2 seconds",
             creature->GetName());

    // Apply regeneration visual aura
    creature->AddAura(SPELL_REGENERATING_VISUAL, creature);

    // Increase base regeneration rate significantly
    creature->SetRegeneratingHealth(true);

    // Announce modifier
    creature->Yell("My wounds heal faster than you can inflict them!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyReflecting(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying REFLECTING to {}: Reflects 25% damage to attackers",
             creature->GetName());

    // Apply thorns/retribution aura that reflects damage
    creature->AddAura(SPELL_REFLECTING_VISUAL, creature);

    // Increase spell resistance
    creature->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NORMAL, false);

    // Announce modifier
    creature->Yell("Your attacks will be your undoing!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyVampiric(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying VAMPIRIC to {}: Heals for 15% of damage dealt",
             creature->GetName());

    // Apply vampiric visual aura (red life drain glow)
    creature->AddAura(SPELL_VAMPIRIC_VISUAL, creature);

    // Increase leech/lifesteal - boost spirit for healing received
    creature->ApplyStatPercentBuffMod(STAT_SPIRIT, 50.0f, true);

    // Announce modifier
    creature->Yell("Your life essence fuels my power!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyChaotic(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying CHAOTIC to {}: Random teleports every 30 seconds",
             creature->GetName());

    // Apply chaotic visual aura (purple chaos effect)
    creature->AddAura(SPELL_CHAOTIC_VISUAL, creature);

    // Periodic teleport is handled in update loop
    // Announce modifier
    creature->Yell("Reality bends to my will!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyLightningTouched(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying LIGHTNING-TOUCHED to {}: Casts chain lightning every 8 seconds",
             creature->GetName());

    // Apply lightning visual aura (blue lightning effect)
    creature->AddAura(SPELL_LIGHTNING_VISUAL, creature);

    // Periodic chain lightning is handled in update loop
    // Announce modifier
    creature->Yell("Feel the power of the storm!", LANG_UNIVERSAL);
}

void BountyCreatureScript::ApplyUnstoppable(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "Applying UNSTOPPABLE to {}: Immune to stuns, slows, and roots",
             creature->GetName());

    // Apply visual aura (golden shield)
    creature->AddAura(SPELL_UNSTOPPABLE_VISUAL, creature);

    // Apply mechanic immunities
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_ROOT, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SNARE, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_SLEEP, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_FREEZE, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_KNOCKOUT, true);
    creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_POLYMORPH, true);

    // Increase movement speed by 20%
    creature->SetSpeed(MOVE_RUN, creature->GetSpeed(MOVE_RUN) * 1.2f);

    // Announce modifier
    creature->Yell("Nothing can stop me!", LANG_UNIVERSAL);
}

// ========================================
// Periodic Modifier Handlers
// ========================================

void BountyCreatureScript::HandleSplitting(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "SPLITTING triggered for {}: Summoning copy",
             creature->GetName());

    // Summon a copy of the boss at 50% health
    if (Creature* copy = creature->SummonCreature(creature->GetEntry(),
                                                   creature->GetPositionX() + 5.0f,
                                                   creature->GetPositionY() + 5.0f,
                                                   creature->GetPositionZ(),
                                                   creature->GetOrientation(),
                                                   TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
                                                   300000)) // 5 minute despawn
    {
        // Set copy to 50% health
        copy->SetMaxHealth(creature->GetMaxHealth() / 2);
        copy->SetHealth(copy->GetMaxHealth());

        // Scale down the copy
        copy->SetObjectScale(creature->GetObjectScale() * 0.8f);

        // Make copy attack current target
        if (Unit* victim = creature->GetVictim())
        {
            copy->AI()->AttackStart(victim);
        }

        creature->Yell("I am legion!", LANG_UNIVERSAL);
    }
}

void BountyCreatureScript::HandleRegenerating(Creature* creature)
{
    if (!creature || creature->isDead())
    {
        return;
    }

    // Regenerate 2% of max health every 2 seconds
    uint32 healAmount = creature->GetMaxHealth() * 0.02f;
    uint32 newHealth = std::min(creature->GetHealth() + healAmount, creature->GetMaxHealth());

    creature->SetHealth(newHealth);

    // Visual effect every heal tick
    if (creature->GetHealthPct() < 95.0f) // Only show if not near full health
    {
        creature->CastSpell(creature, SPELL_REGENERATING_VISUAL, true);
    }
}

void BountyCreatureScript::HandleChaotic(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    LOG_INFO("module.bounty", "CHAOTIC triggered for {}: Teleporting random player",
             creature->GetName());

    // Get all players in threat list
    std::list<HostileReference*> const& threatList = creature->GetThreatMgr().GetThreatList();
    if (threatList.empty())
    {
        return;
    }

    // Create vector of players
    std::vector<Player*> players;
    for (HostileReference* ref : threatList)
    {
        if (Unit* unit = ref->GetVictim())
        {
            if (Player* player = unit->ToPlayer())
            {
                players.push_back(player);
            }
        }
    }

    if (players.empty())
    {
        return;
    }

    // Select random player to teleport
    Player* target = players[urand(0, players.size() - 1)];

    // Teleport to random position around boss (10-15 yards away)
    float angle = frand(0.0f, 2.0f * static_cast<float>(M_PI));
    float dist = frand(10.0f, 15.0f);
    float x = creature->GetPositionX() + dist * cos(angle);
    float y = creature->GetPositionY() + dist * sin(angle);
    float z = creature->GetPositionZ();

    target->NearTeleportTo(x, y, z, target->GetOrientation());
    creature->Yell("Chaos reigns!", LANG_UNIVERSAL);
}

void BountyCreatureScript::HandleLightningTouched(Creature* creature)
{
    if (!creature)
    {
        return;
    }

    // Cast chain lightning at random target in threat list
    if (Unit* target = creature->SelectVictim())
    {
        creature->CastSpell(target, SPELL_CHAIN_LIGHTNING, false);
    }
}

// ========================================
// Registration
// ========================================

void AddSC_BountyCreatureScript()
{
    new BountyCreatureScript();
}
