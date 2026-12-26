// src: RTTI CDAC_Modifier_Synergy_Savage (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdc9e98; OnCreated slot 68 = 0x33ea40)
// src: str "synergy_keyword", "bonus_damage_per_attack" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Savage : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE; registered at +0xc8 by FUN_33ead0
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);

    CUtlVector<int32_t> m_vecBonusDamagePerAttack; // +0x850 str "bonus_damage_per_attack" (per synergy level)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Savage, m_vecBonusDamagePerAttack) == 0x850, "+0x850");

// server.dll:0x33eef0 (139 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Savage::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    int32_t nBonusDamage = GetSynergyLevelValue(m_vecBonusDamagePerAttack, GetSynergyLevel());
    return GetStackCount() * nBonusDamage;
}
