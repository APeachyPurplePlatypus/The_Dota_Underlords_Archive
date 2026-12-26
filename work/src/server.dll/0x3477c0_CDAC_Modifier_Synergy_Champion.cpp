// src: RTTI CDAC_Modifier_Synergy_Champion (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd0bd8; OnCreated slot 68 = 0x347640)
// src: str "synergy_keyword", "dmg_pct_per_alliance", "hp_pct_per_alliance" (OnCreated KeyValues keys)
// NOTE: sibling handler 0x347730 (DAMAGEOUTGOING_PERCENTAGE) is drafted by w215 in its own TU
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Champion : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE; registered at +0x338 by FUN_347710
    CModifierFunctionResult GetModifierExtraHealthPercentage(const CModifierParams& params);
    // server.dll:0x347850: count the per-level values are multiplied by (also used by 0x347730); name unknown.
    int32_t FUN_347850();

    CUtlVector<int32_t> m_vecDmgPctPerAlliance; // +0x850 str "dmg_pct_per_alliance" (per synergy level)
    CUtlVector<int32_t> m_vecHpPctPerAlliance;  // +0x868 str "hp_pct_per_alliance" (per synergy level)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Champion, m_vecHpPctPerAlliance) == 0x868, "+0x868");

// server.dll:0x3477c0 (143 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Champion::GetModifierExtraHealthPercentage(const CModifierParams& params)
{
    int32_t nHpPct = GetSynergyLevelValue(m_vecHpPctPerAlliance, GetSynergyLevel());
    return FUN_347850() * nHpPct * 0.01f;
}
