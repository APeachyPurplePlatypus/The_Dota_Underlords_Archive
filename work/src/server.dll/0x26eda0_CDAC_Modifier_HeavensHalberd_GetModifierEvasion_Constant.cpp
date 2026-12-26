// src: RTTI CDAC_Modifier_HeavensHalberd (vtable server.dll:0xd88ce8; OnCreated slot 68 = 0x26ed50)
// src: str "evasion_pct" (OnCreated KeyValues key)
// Identical code folding: the same body is CDAC_Modifier_Evasion's EVASION_CONSTANT handler (vtable 0xdc57c8, which
// shares OnCreated 0x26ed50).
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_HeavensHalberd : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT; registered at +0x260 by FUN_26ed80
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);

    int32_t m_nEvasionPct; // +0x840 str "evasion_pct"
};
static_assert(offsetof(CDAC_Modifier_HeavensHalberd, m_nEvasionPct) == 0x840, "+0x840");

// server.dll:0x26eda0 (561 B): no evasion while the parent's passives are disabled or it is rooted, blind, hexed or
// stunned; a full parent lookup is expanded for each state test.
CModifierFunctionResult CDAC_Modifier_HeavensHalberd::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_ROOTED) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_BLIND) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED))
        return 0.0f;
    return (float)m_nEvasionPct;
}
