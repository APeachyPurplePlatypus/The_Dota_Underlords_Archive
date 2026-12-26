// src: RTTI and strings; server.dll:0x17a210, 0x17a1a0 (OnCreated)

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"

class CDAC_Modifier_DrowRanger_FrostArrow : public CDAC_Modifier {
public:
    CModifierFunctionResult SlowTarget(const CModifierParams& params); // src: server.dll:0x17a210; guess: name

    int32_t m_nMoveSpeedLoss;   // +0x840
    int32_t m_nAttackSpeedLoss; // +0x844
    float m_flSlowDuration;     // +0x848
};
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrow, m_nMoveSpeedLoss) == 0x840, "CDAC_Modifier_DrowRanger_FrostArrow::m_nMoveSpeedLoss offset");
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrow, m_nAttackSpeedLoss) == 0x844, "CDAC_Modifier_DrowRanger_FrostArrow::m_nAttackSpeedLoss offset");
static_assert(offsetof(CDAC_Modifier_DrowRanger_FrostArrow, m_flSlowDuration) == 0x848, "CDAC_Modifier_DrowRanger_FrostArrow::m_flSlowDuration offset");

// Every attack slows its target.
CModifierFunctionResult CDAC_Modifier_DrowRanger_FrostArrow::SlowTarget(const CModifierParams& params) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && pTarget && pAttacker &&
        EntityFromHandle(params.hattacker) == GetModifierParent(this) && pAttacker->m_iTeamNum != pTarget->m_iTeamNum &&
        !FUN_2b1cd0(pAttacker) && !HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE)) {
        KeyValues kv("modifier_drow_ranger_frost_arrows_slow");
        kv.AddInt("move_speed_loss", m_nMoveSpeedLoss);
        kv.AddInt("attack_speed_loss", m_nAttackSpeedLoss);
        kv.AddFloat("duration", m_flSlowDuration);
        pTarget->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_drow_ranger_frost_arrows_slow", &kv, false);
    }
    return 0.0f;
}
