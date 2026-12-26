// src: RTTI CDAC_Modifier_Synergy_Champion (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd0bd8);
//      str "synergy_keyword", "dmg_pct_per_alliance", "hp_pct_per_alliance" (OnCreated FUN_347640)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-level value lookup shared by the synergy handlers (no value for an empty list; the index is the synergy
//        level - 1 clamped to the last entry, a negative index reads the first entry)
class CDAC_Modifier_Synergy_Champion : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecDmgPctPerAlliance;   // +0x850 str "dmg_pct_per_alliance" (per synergy level, int parser FUN_20f210)
    int32_t FUN_347850();
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Champion, m_vecDmgPctPerAlliance) == 0x850, "m_vecDmgPctPerAlliance");

// src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE (+0x1d8); registered by FUN_347710
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Champion::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    int32_t nDmgPct = GetSynergyLevelValue(m_vecDmgPctPerAlliance, GetSynergyLevel());
    return FUN_347850() * nDmgPct;
}
