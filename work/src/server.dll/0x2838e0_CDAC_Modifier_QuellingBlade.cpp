// src: RTTI CDAC_Modifier_QuellingBlade (base CDAC_Modifier; vtable server.dll:0xda1620; OnCreated slot 68 = 0x2837d0);
//      str "damage", "crit_bonus_vs_neutrals" (OnCreated KeyValues keys); schema CDAC_NPC::m_hSummonOwner (+0x584)
// Two modifier-function handlers of the class (server.dll 0x2838e0, 0x283a40), registered by FUN_283880 (vtable slot 75).
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_QuellingBlade : public CDAC_Modifier {
public:
    int32_t m_nDamage;              // +0x840 str "damage" (OnCreated FUN_2837d0)
    int32_t m_nCritBonusVsNeutrals; // +0x844 str "crit_bonus_vs_neutrals"
    CDAC_NPC* m_pBestTarget;        // +0x848 guess: unit returned by FUN_283b00, stored every interval think (FUN_2838c0)

    // src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE (+0x400)
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID (+0x7d0)
    CModifierFunctionResult FUN_283a40(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_QuellingBlade, m_nCritBonusVsNeutrals) == 0x844, "m_nCritBonusVsNeutrals");
static_assert(offsetof(CDAC_Modifier_QuellingBlade, m_pBestTarget) == 0x848, "m_pBestTarget");

// server.dll:0x2838e0 (347 B): the crit bonus applies to summoned targets (CDAC_NPC::m_hSummonOwner set).
CModifierFunctionResult CDAC_Modifier_QuellingBlade::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget || !EntityFromHandle(pTarget->m_hSummonOwner))
        return 0.0f;
    return (float)m_nCritBonusVsNeutrals;
}

// server.dll:0x283a40 (178 B): reports the attack target invalid when it is not the unit the think picked.
CModifierFunctionResult CDAC_Modifier_QuellingBlade::FUN_283a40(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget || !m_pBestTarget)
        return 0.0f;
    if (pTarget != m_pBestTarget)
        return 1.0f;
    return 0.0f;
}
