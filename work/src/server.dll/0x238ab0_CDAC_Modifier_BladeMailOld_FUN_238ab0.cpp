// src: RTTI CDAC_Modifier_BladeMailOld (vtable server.dll:0xd4f7e0; OnCreated slot 68 = 0x238a40)
// src: str "damage_taken_reflect_percentage" (OnCreated KeyValues key); schema enums DAMAGE_TYPES, DACDamageFlag_t
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// NOTE: toolset-sensitive: matches on 14.29.30148 and 14.29.30037 (with and without /Ob3), not on `14.29` (cl 19.29.30159 merges the
// NOTE: second of the two consecutive GetModifierParent lookups, 696/725 B); see work/notes/recipe-adoption-2026-11-28.md.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BladeMailOld : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_BEFORE_TAKING_DAMAGE; registered at +0x7a8 by FUN_238aa0
    CModifierFunctionResult FUN_238ab0(const CModifierParams& params);

    int32_t m_nDamageTakenReflectPercentage; // +0x840 str "damage_taken_reflect_percentage"
};
static_assert(offsetof(CDAC_Modifier_BladeMailOld, m_nDamageTakenReflectPercentage) == 0x840, "+0x840");

// server.dll:0x238ab0 (725 B): reflects a percentage of the damage the parent is about to take back to the attacker.
CModifierFunctionResult CDAC_Modifier_BladeMailOld::FUN_238ab0(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget)
        return 0.0f;
    if (pTarget != GetModifierParent(this))
        return 0.0f;
    if (pAttacker == GetModifierParent(this))
        return 0.0f;
    if (pAttacker->m_iTeamNum == pTarget->m_iTeamNum)
        return 0.0f;
    if (HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE))
        return 0.0f;
    if (FUN_2b1cd0(pAttacker))
        return 0.0f;
    if (HasModifierState(pTarget, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (params.nDamageflags & DAC_DAMAGE_FLAG_REFLECTION)
        return 0.0f;
    if (params.fDamage < 1.0f)
        return 0.0f;
    float flReflect = m_nDamageTakenReflectPercentage * params.fDamage * 0.01f;
    if (flReflect < 1.0f)
        return 0.0f;
    FUN_2b65f0(pTarget, pAttacker, GetModifierAbility(this), flReflect, DAMAGE_TYPE_PURE,
               DAC_DAMAGE_FLAG_REFLECTION | DAC_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION | DAC_DAMAGE_FLAG_NO_SPELL_LIFESTEAL, 0);
    return 0.0f;
}
