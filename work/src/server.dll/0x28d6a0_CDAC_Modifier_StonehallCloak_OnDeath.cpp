// src: RTTI CDAC_Modifier_StonehallCloak (base CDAC_Modifier; vtable server.dll:0xda21e0);
//      str "hp_per_kill", "defensive_hp_per_kill", "offensive_dmg_each_kill", "support_kill_threshold",
//      "support_bonus_armor" (OnCreated server.dll:0x28db50, OnRefresh server.dll:0x28dbf0)
// Same class as work/src/server.dll/0x28d5b0_CDAC_Modifier_StonehallCloak.cpp (its property handlers).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/gm1_dac_unit_def.h"

class CDAC_Modifier_StonehallCloak : public CDAC_Modifier {
public:
    int32_t m_nHpPerKill;             // +0x840 str "hp_per_kill"
    int32_t m_nDefensiveHpPerKill;    // +0x844 str "defensive_hp_per_kill"
    int32_t m_nOffensiveDmgEachKill;  // +0x848 str "offensive_dmg_each_kill"
    int32_t m_nSupportKillThreshold;  // +0x84c str "support_kill_threshold"
    int32_t m_nSupportBonusArmor;     // +0x850 str "support_bonus_armor"
    int32_t m_nKillCount;             // +0x854 guess: name; incremented here, multiplies the per-kill bonuses
    CModifierFunctionResult OnDeath(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_StonehallCloak, m_nKillCount) == 0x854, "m_nKillCount");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH (+0x600); registered by FUN_28dc90; DACUnitDef key
//      "increases_kill_counts"
CModifierFunctionResult CDAC_Modifier_StonehallCloak::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker == GetModifierParent(this)
        && !HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        const DACUnitDef* pUnitDef = GetUnitDef(ToDACNPC(EntityFromHandle(params.hunit)));
        if (pUnitDef && pUnitDef->m_bIncreasesKillCounts)
            ++m_nKillCount;
    }
    return 0.0f;
}
