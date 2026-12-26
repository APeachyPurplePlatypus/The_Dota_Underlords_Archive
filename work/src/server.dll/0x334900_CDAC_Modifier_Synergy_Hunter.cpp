// src: RTTI CDAC_Modifier_Synergy_Hunter (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcd6c8; OnCreated slot 68 = 0x3347e0)
// src: str "synergy_keyword", "chance", "num_attacks", "bonus_attack_speed" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Hunter : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_2f3e30
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    CUtlVector<int32_t> m_vecChance;           // +0x850 str "chance"
    CUtlVector<int32_t> m_vecNumAttacks;       // +0x868 str "num_attacks"
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x880 str "bonus_attack_speed"
    int32_t m_nBonusAttacksLeft;               // +0x898 guess: -1 on create; the ON_ATTACK_START handler 0x3349a0 sets and counts it down
};
static_assert(offsetof(CDAC_Modifier_Synergy_Hunter, m_nBonusAttacksLeft) == 0x898, "+0x898");

// server.dll:0x334900 (148 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Hunter::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (m_nBonusAttacksLeft > 0)
        return GetSynergyLevelValue(m_vecBonusAttackSpeed, GetSynergyLevel());
    return 0.0f;
}
