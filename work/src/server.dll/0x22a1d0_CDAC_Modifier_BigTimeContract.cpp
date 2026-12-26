// src: RTTI CDAC_Modifier_BigTimeContract (vtable server.dll:0xd40480; OnCreated slot 68 = 0x22a100)
// src: str "defensive_health_bonus" (OnCreated KeyValues keys)
// NOTE: sibling handler 0x22a3b0 (KEYWORD_CHANGE) is not drafted (inline CUtlVector::Find, see parked.json)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BigTimeContract : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS; registered at +0x310 by FUN_22a1a0
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params);

    int32_t m_nDefensiveHealthBonus; // +0x840 str "defensive_health_bonus"
};
static_assert(offsetof(CDAC_Modifier_BigTimeContract, m_nDefensiveHealthBonus) == 0x840, "+0x840");

// server.dll:0x22a1d0 (227 B)
CModifierFunctionResult CDAC_Modifier_BigTimeContract::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return (float)m_nDefensiveHealthBonus;
    return 0.0f;
}
