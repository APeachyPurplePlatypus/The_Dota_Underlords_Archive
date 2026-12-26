// src: RTTI CDAC_Modifier_Hand_Of_Midas (base CDAC_Modifier; vtable server.dll:0xd87840);
//      str "attack_speed", "gold", "percent_gold", "support_summon_percent_gold", "offensive_target_health_percent",
//      "offensive_percent_crit", "defensive_heal_amount" (OnCreated server.dll:0x26b330, OnRefresh server.dll:0x26b400)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26b4d0, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h1_dac_modifier_helpers.h"

class CDAC_Modifier_Hand_Of_Midas : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;                    // +0x840 str "attack_speed"
    int32_t m_nGold;                           // +0x844 str "gold"
    int32_t m_nPercentGold;                    // +0x848 str "percent_gold"
    int32_t m_nSupportSummonPercentGold;       // +0x84c str "support_summon_percent_gold"
    int32_t m_nOffensiveTargetHealthPercent;   // +0x850 str "offensive_target_health_percent"
    int32_t m_nOffensivePercentCrit;           // +0x854 str "offensive_percent_crit"
    int32_t m_nDefensiveHealAmount;            // +0x858 str "defensive_heal_amount"
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Hand_Of_Midas, m_nDefensiveHealAmount) == 0x858, "m_nDefensiveHealAmount");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE (+0x400); registered by FUN_26b4d0
CModifierFunctionResult CDAC_Modifier_Hand_Of_Midas::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasOffensiveGem())
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget || GetModifierParent(this)->m_iTeamNum == pTarget->m_iTeamNum
        || GetHealthPercent(pTarget) > m_nOffensiveTargetHealthPercent)
        return 0.0f;
    return (float)m_nOffensivePercentCrit;
}
