// src: RTTI CDAC_Modifier_Synergy_DemonHunter_DemonBuff (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdccaf8);
//      str "synergy_keyword", "damage_bonus_pct" (OnCreated FUN_3393d0)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-level value lookup shared by the synergy handlers (no value for an empty list; the index is the synergy
//        level - 1 clamped to the last entry, a negative index reads the first entry)
class CDAC_Modifier_Synergy_DemonHunter_DemonBuff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecDamageBonusPct;   // +0x850 str "damage_bonus_pct" (per synergy level, int parser FUN_20f210)
    CModifierFunctionResult GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter_DemonBuff, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE (+0x100); registered by FUN_339460
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter_DemonBuff::GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params)
{
    int32_t nDamageBonusPct = GetSynergyLevelValue(m_vecDamageBonusPct, GetSynergyLevel());
    return (int)(nDamageBonusPct * 0.01f * params.fDamage);
}
