// src: RTTI and strings; server.dll:0x130be0, 0x14edf0

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// Hurts enemies and heals friends.
class CDAC_Modifier_Warlock_Shadow_Word : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x130be0

    int32_t m_nDamageTick;  // +0x840 "damage_tick"
    int32_t m_nHealTick;    // +0x844 "heal_tick"
    float m_flTickInterval; // +0x848 guess: name; OnCreated 0x130880 copies it to m_flThinkInterval
};
static_assert(offsetof(CDAC_Modifier_Warlock_Shadow_Word, m_nDamageTick) == 0x840, "CDAC_Modifier_Warlock_Shadow_Word::m_nDamageTick offset");
static_assert(offsetof(CDAC_Modifier_Warlock_Shadow_Word, m_flTickInterval) == 0x848, "CDAC_Modifier_Warlock_Shadow_Word::m_flTickInterval offset");

const int k_nDamageTypeMagical = 2; // guess: name

void CDAC_Modifier_Warlock_Shadow_Word::OnIntervalThink() {
    if (!LookupModifierParent(this)->InSameTeam(LookupModifierCaster(this))) {
        FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbility(this), m_nDamageTick * m_flTickInterval, k_nDamageTypeMagical, 0, 0);
    } else {
        DAC_HealUnit(GetModifierParent(this), m_nHealTick * m_flTickInterval, GetModifierAbility(this), false, true, GetModifierCaster(this));
    }
}

class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {
public:
    CModifierFunctionResult ApplyMissChance(const CModifierParams& params); // src: server.dll:0x14edf0; guess: name

    int32_t m_nMissChance;        // +0x840 "miss_chance"
    float m_flMissChanceDuration; // +0x844 "miss_chance_duration"
};
static_assert(offsetof(CDAC_Modifier_Spiderling_Passive, m_nMissChance) == 0x840, "CDAC_Modifier_Spiderling_Passive::m_nMissChance offset");

// The attacked unit misses more often for a while.
CModifierFunctionResult CDAC_Modifier_Spiderling_Passive::ApplyMissChance(const CModifierParams& params) {
    if (!DACGameRules()->m_bSuppressZombieCleanup && !DACGameRules()->m_bSuppressAttacks) {
        CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
        if (pAttacker && pAttacker == GetModifierParent(this)) {
            CDAC_NPC* pVictim = ToDACNPC(EntityFromHandle(params.htarget));
            if (pVictim && pVictim->IsAlive()) {
                CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
                KeyValues kv("modifier_spiderlings_miss_chance");
                kv.SetFloat("duration", m_flMissChanceDuration);
                kv.SetInt("miss_chance", m_nMissChance);
                pTarget->AddNewModifier(GetModifierParent(this), nullptr, "modifier_spiderlings_miss_chance", &kv, false);
            }
        }
    }
    return 0.0f;
}
