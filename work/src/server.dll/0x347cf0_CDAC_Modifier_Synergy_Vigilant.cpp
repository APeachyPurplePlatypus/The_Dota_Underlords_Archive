// src: RTTI CDAC_Modifier_Synergy_Vigilant (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddc228; OnCreated slot 68 = 0x347c60)
// src: str "synergy_keyword", "damage_percent" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Vigilant : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE; registered at +0x400 by FUN_347c10
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);

    CDAC_NPC* m_pFocusTarget;               // +0x850 guess: unit the VALIDATE_TARGET handler 0x347dc0 compares the target with and clears
    bool m_bCritReady;                      // +0x858 guess: cleared when this crit is used
    CUtlVector<int32_t> m_vecDamagePercent; // +0x860 str "damage_percent" (per synergy level)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Vigilant, m_vecDamagePercent) == 0x860, "+0x860");

// server.dll:0x347cf0 (158 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Vigilant::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (m_bCritReady) {
        m_bCritReady = false;
        return GetSynergyLevelValue(m_vecDamagePercent, GetSynergyLevel()) + 100;
    }
    return 0.0f;
}
