// src: RTTI CDAC_Modifier_ChainMail (vtable server.dll:0xd4d4a0; OnCreated slot 68 = 0x235a10)
// src: str "bonus_armor", "defensive_bonus_armor", "offensive_damage_return", "support_aoe_armor", "support_aoe_radius" (OnCreated KeyValues keys)
// src: schema enums DAMAGE_TYPES, DACDamageFlag_t
// NOTE: identical code folding: the same body is the HEALTH_REGEN_CONSTANT handler of CDAC_Modifier_HeaddressBuff and the
// NOTE: HEALTH_BONUS handler of CDAC_Modifier_VitalityBooster
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// NOTE: toolset-sensitive: matches on 14.29.30148 and 14.29.30037 (with and without /Ob3), not on `14.29` (cl 19.29.30159 merges the
// NOTE: second of the two consecutive GetModifierParent lookups, 723/752 B); see work/notes/recipe-adoption-2026-11-28.md.
// NOTE: the sibling handler GetModifierPhysicalArmorBonus (server.dll:0x236060) is recorded from 0x236060_CDAC_Modifier_ChainMail.cpp
// NOTE: (same class declaration; the two files can be folded into one by a rebind).
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ChainMail : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_BEFORE_TAKING_DAMAGE; registered at +0x7a8 by FUN_235d50
    CModifierFunctionResult FUN_235d70(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_235d50 (body: server.dll:0x236060)
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nBonusArmor;            // +0x840 str "bonus_armor"
    int32_t m_nDefensiveBonusArmor;   // +0x844 str "defensive_bonus_armor"
    int32_t m_nOffensiveDamageReturn; // +0x848 str "offensive_damage_return"
};
static_assert(offsetof(CDAC_Modifier_ChainMail, m_nOffensiveDamageReturn) == 0x848, "+0x848");

// server.dll:0x235d70 (752 B): offensive mode returns a share of the damage the parent is about to take
CModifierFunctionResult CDAC_Modifier_ChainMail::FUN_235d70(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!HasOffensiveGem())
        return 0.0f;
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
    float flReturn = m_nOffensiveDamageReturn * params.fDamage * 0.01f;
    if (flReturn < 1.0f)
        return 0.0f;
    FUN_2b65f0(pTarget, pAttacker, GetModifierAbility(this), flReturn, DAMAGE_TYPE_PURE,
               DAC_DAMAGE_FLAG_REFLECTION | DAC_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION | DAC_DAMAGE_FLAG_NO_SPELL_LIFESTEAL, 0);
    return 0.0f;
}
