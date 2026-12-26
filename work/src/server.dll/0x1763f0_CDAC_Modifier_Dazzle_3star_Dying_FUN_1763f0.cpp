// src: RTTI CDAC_Modifier_Dazzle_3star_Dying (base CDAC_Modifier; vtable server.dll:0xcbd928); str "never_die_duration"
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Dazzle_3star_Dying : public CDAC_Modifier {
public:
    float m_flNeverDieDuration; // +0x840 str "never_die_duration" (OnCreated FUN_176260)
    CModifierFunctionResult FUN_1763f0(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Dazzle_3star_Dying, m_flNeverDieDuration) == 0x840, "m_flNeverDieDuration");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_END (+0x798); registered by FUN_1763c0
//      (vtable slot 75); identical code folded with CDAC_Modifier_VestureZombieNeverDie
CModifierFunctionResult CDAC_Modifier_Dazzle_3star_Dying::FUN_1763f0(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (pParent)
        FUN_2bce50(pParent);
    return 0.0f;
}
