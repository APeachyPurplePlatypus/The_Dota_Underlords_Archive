// src: RTTI CDAC_Modifier_Pudge_3star (vtable server.dll:0xcbe7d8; OnCreated slot 68 = 0x177190)
// src: str "bonus_health_per_death", "magical_resistance", "radius" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Pudge_3star : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS; registered at +0x310 by FUN_177200
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params);

    int32_t m_nBonusHealthPerDeath; // +0x840 str "bonus_health_per_death"
};
static_assert(offsetof(CDAC_Modifier_Pudge_3star, m_nBonusHealthPerDeath) == 0x840, "+0x840");

// server.dll:0x177910 (194 B)
CModifierFunctionResult CDAC_Modifier_Pudge_3star::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int32_t nBonusHealth = GetStackCount() * m_nBonusHealthPerDeath;
    if (nBonusHealth < 0)
        nBonusHealth = 0;
    return nBonusHealth;
}
