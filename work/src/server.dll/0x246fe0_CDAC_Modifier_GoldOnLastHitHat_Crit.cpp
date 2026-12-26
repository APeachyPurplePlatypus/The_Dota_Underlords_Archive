// src: RTTI CDAC_Modifier_GoldOnLastHitHat (base CDAC_Modifier; vtable server.dll:0xd56d78);
//      str "percent_chance", "gold", "target_health_percent", "target_crit_multiplier" (OnCreated server.dll:0x246ad0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x246b50, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h1_dac_modifier_helpers.h"

class CDAC_Modifier_GoldOnLastHitHat : public CDAC_Modifier {
public:
    int32_t m_nPercentChance;          // +0x840 str "percent_chance"
    int32_t m_nGold;                   // +0x844 str "gold"
    int32_t m_nTargetHealthPercent;    // +0x848 str "target_health_percent"
    int32_t m_nTargetCritMultiplier;   // +0x84c str "target_crit_multiplier"
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_GoldOnLastHitHat, m_nTargetCritMultiplier) == 0x84c, "m_nTargetCritMultiplier");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE (+0x400); registered by FUN_246b50
CModifierFunctionResult CDAC_Modifier_GoldOnLastHitHat::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget || GetModifierParent(this)->m_iTeamNum == pTarget->m_iTeamNum
        || GetHealthPercent(pTarget) > m_nTargetHealthPercent)
        return 0.0f;
    return (float)m_nTargetCritMultiplier;
}
