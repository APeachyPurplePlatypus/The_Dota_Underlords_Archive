#pragma once
// src: RTTI (.?AVCDAC_Modifier_Legion_Commander_Duel@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Standalone Source 2 server CDAC_Modifier_Legion_Commander_Duel header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_lc_duel_ally.h"

// ---- CDAC_Modifier_Legion_Commander_Duel (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Legion_Commander_Duel : public CDAC_Modifier {
public:
    CDAC_NPC* GetForceAttackTarget() override; // server.dll:0x13f8b0 (slot 89)
    void OnIntervalThink() override; // server.dll:0x140d30 (166 B)
    // Modifier-function handlers (registered by DeclareFunctions server.dll:0x140ce0); result / parameter types are
    // defined by work/src/server.dll/include/dac_modifier_events.h.
    CModifierFunctionResult GetModifierForceAttackTarget(const CModifierParams& params); // server.dll:0x142390 MODIFIER_PROPERTY_FORCE_ATTACK_TARGET; guess: name after the enum
    CModifierFunctionResult OnAttack(const CModifierParams& params);                     // server.dll:0x142400 MODIFIER_EVENT_ON_ATTACK

    int32_t m_nRewardDamage;   // +0x840 str "reward_damage" (OnCreated server.dll:0x13fa00; scaled there by a game-rules factor)
    bool m_bCasterAttacked;    // +0x844 guess: name; set by OnAttack once the attacker is both the parent and the caster
    bool m_bDuelResolved;      // +0x845 guess: name; set by OnDeath (server.dll:0x140de0) before the damage-boost reward
    float m_flDuelStartTime;   // +0x848 guess: OnCreated stores GetCurrentTime() here at 0x140b43
    float m_flDuration;        // +0x84c str "duration"
    CBaseHandle m_hPartner;    // +0x850 str "partner"
};
static_assert(offsetof(CDAC_Modifier_Legion_Commander_Duel, m_nRewardDamage) == 0x840, "m_nRewardDamage");
static_assert(offsetof(CDAC_Modifier_Legion_Commander_Duel, m_bCasterAttacked) == 0x844, "m_bCasterAttacked");
static_assert(offsetof(CDAC_Modifier_Legion_Commander_Duel, m_hPartner) == 0x850, "m_hPartner");
