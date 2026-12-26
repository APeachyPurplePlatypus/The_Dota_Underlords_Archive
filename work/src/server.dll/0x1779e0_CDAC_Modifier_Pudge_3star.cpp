// src: RTTI CDAC_Modifier_Pudge_3star (base CDAC_Modifier; vtable server.dll:0xcbe7d8);
//      str "bonus_health_per_death", "magical_resistance", "radius" (OnCreated FUN_177190)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Pudge_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusHealthPerDeath;  // +0x840 str "bonus_health_per_death"
    int32_t m_nMagicalResistance;    // +0x844 str "magical_resistance"
    CModifierFunctionResult GetModifierMagicalResistanceBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Pudge_3star, m_nMagicalResistance) == 0x844, "m_nMagicalResistance");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS (+0x2c8); registered by FUN_177200
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Pudge_3star::GetModifierMagicalResistanceBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int nResistance = GetStackCount() * m_nMagicalResistance;
    if (nResistance < 0)
        nResistance = 0;
    else if (nResistance > 100)
        nResistance = 100;
    return nResistance;
}
