// src: RTTI CDAC_Modifier_Synergy_Beast (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdc8fe8; OnCreated slot 68 = 0x333e40)
// src: str "synergy_keyword", "damage_pct" (OnCreated KeyValues keys)
// NOTE: identical code folding: the same body is CDAC_Modifier_Synergy_Healer's HP_REGEN_AMPLIFY_PERCENTAGE handler
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Beast : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE; registered at +0x1d8 by FUN_333f40
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);

    CUtlVector<int32_t> m_vecDamagePct; // +0x850 str "damage_pct" (per synergy level, int parser FUN_20f210)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Beast, m_vecDamagePct) == 0x850, "+0x850");

// server.dll:0x333ed0 (106 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Beast::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    return GetSynergyLevelValue(m_vecDamagePct, GetSynergyLevel());
}
