// src: RTTI CDAC_Modifier_Anessix_Passive (vtable server.dll:0xddd6d0; OnCreated slot 68 = 0x355fb0)
// src: str "tick_amount", "hype_per_demon" (OnCreated KeyValues keys)
// Identical code folding: the same body is CDAC_Modifier_HobgenPassive's ON_COMBAT_END handler (vtable 0xe08578).
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// server.dll:0x2bfd50 (368 B): per-unit update taking the parent unit (null-tested inside); name unknown.
void FUN_2bfd50(CDAC_NPC* pUnit);

class CDAC_Modifier_Anessix_Passive : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_END; registered at +0x798 by FUN_356080
    CModifierFunctionResult FUN_356090(const CModifierParams& params);

    float m_flTickAmount;   // +0x840 str "tick_amount"
    float m_flHypePerDemon; // +0x844 str "hype_per_demon"
};
static_assert(offsetof(CDAC_Modifier_Anessix_Passive, m_flHypePerDemon) == 0x844, "+0x844");

// server.dll:0x356090 (124 B)
CModifierFunctionResult CDAC_Modifier_Anessix_Passive::FUN_356090(const CModifierParams& params)
{
    FUN_2bfd50(GetModifierParent(this));
    return 0.0f;
}
