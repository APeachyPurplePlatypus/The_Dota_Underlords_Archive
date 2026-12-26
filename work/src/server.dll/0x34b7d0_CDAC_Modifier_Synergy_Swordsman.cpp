// src: RTTI CDAC_Modifier_Synergy_Swordsman (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddc518; OnCreated slot 68 = 0x34b710)
// src: str "synergy_keyword", "damage_bonus_pct" (OnCreated KeyValues keys)
// NOTE: identical code folding: the same body is also the class's SPELL_AMPLIFY_PERCENTAGE handler
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE; registered at +0x1d8 by FUN_34b7b0
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct" (per synergy level)
    int32_t m_nUnitsInRange;                 // +0x868 guess: written by OnIntervalThink 0x34b850 from its unit search; scales the bonus
};
static_assert(offsetof(CDAC_Modifier_Synergy_Swordsman, m_nUnitsInRange) == 0x868, "+0x868");

// server.dll:0x34b7d0 (113 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Swordsman::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    return GetSynergyLevelValue(m_vecDamageBonusPct, GetSynergyLevel()) * m_nUnitsInRange;
}
