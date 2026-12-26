// src: RTTI CDAC_Modifier_Hood_Of_Defiance (base CDAC_Modifier; vtable server.dll:0xd892c8);
//      str "bonus_magical_resistance", "defensive_health_regen", "health_regen", "defensive_bonus_magical_resistance"
//      (OnCreated FUN_26f780, OnRefresh FUN_26fa30)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance;           // +0x840 str "bonus_magical_resistance"
    int32_t m_nDefensiveHealthRegen;             // +0x844 str "defensive_health_regen"
    int32_t m_nHealthRegen;                      // +0x848 str "health_regen"
    int32_t m_nDefensiveBonusMagicalResistance;  // +0x84c str "defensive_bonus_magical_resistance"
    CModifierFunctionResult GetModifierMagicalResistanceBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance, m_nDefensiveBonusMagicalResistance) == 0x84c, "m_nDefensiveBonusMagicalResistance");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS (+0x2c8); registered by FUN_26faf0
//      (vtable slot 75); identical code folded with CDAC_Modifier_Vanguard (MODIFIER_PROPERTY_HEALTH_BONUS)
CModifierFunctionResult CDAC_Modifier_Hood_Of_Defiance::GetModifierMagicalResistanceBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return m_nBonusMagicalResistance + m_nDefensiveBonusMagicalResistance;
    return m_nBonusMagicalResistance;
}
