// src: RTTI CDAC_Modifier_StonehallCloak (base CDAC_Modifier; vtable server.dll:0xda21e0);
//      str "hp_per_kill", "defensive_hp_per_kill", "offensive_dmg_each_kill", "support_kill_threshold",
//      "support_bonus_armor" (OnCreated server.dll:0x28db50, OnRefresh server.dll:0x28dbf0)
// Same class as work/src/server.dll/0x28d5b0_CDAC_Modifier_StonehallCloak.cpp and 0x28d6a0_CDAC_Modifier_StonehallCloak_OnDeath.cpp.
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/gm1_dac_unit_def.h"   // also brings CDACGameRules / CDACGameMode

class CDAC_Modifier_StonehallCloak : public CDAC_Modifier {
public:
    int32_t m_nHpPerKill;             // +0x840 str "hp_per_kill"
    int32_t m_nDefensiveHpPerKill;    // +0x844 str "defensive_hp_per_kill"
    int32_t m_nOffensiveDmgEachKill;  // +0x848 str "offensive_dmg_each_kill"
    int32_t m_nSupportKillThreshold;  // +0x84c str "support_kill_threshold"
    int32_t m_nSupportBonusArmor;     // +0x850 str "support_bonus_armor"
    int32_t m_nKillCount;             // +0x854 guess: name; incremented by OnDeath, multiplies the per-kill bonuses
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_StonehallCloak, m_nKillCount) == 0x854, "m_nKillCount");

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS (+0x310); registered by FUN_28dc90;
//      schema CDAC_NPC::m_flTotalKills (+0x854)
CModifierFunctionResult CDAC_Modifier_StonehallCloak::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return (float)(m_nDefensiveHpPerKill + m_nHpPerKill) * GetModifierParent(this)->m_flTotalKills;
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    CDAC_NPC* pParent = GetModifierParent(this);
    return pGameMode->GetKillMultiplier() * ((float)m_nHpPerKill * pParent->m_flTotalKills);
}
