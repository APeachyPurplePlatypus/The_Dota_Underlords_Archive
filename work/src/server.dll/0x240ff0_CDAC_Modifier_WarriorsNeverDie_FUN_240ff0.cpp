// src: RTTI CDAC_Modifier_WarriorsNeverDie (vtable server.dll:0xd5f7d0; OnCreated slot 68 = 0x240f50)
// src: str "invulnerability_duration" (OnCreated KeyValues key)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_WarriorsNeverDie : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_END; registered at +0x798 by FUN_240fb0
    CModifierFunctionResult FUN_240ff0(const CModifierParams& params);

    float m_flInvulnerabilityDuration; // +0x840 str "invulnerability_duration"
    bool m_bTriggered;                 // +0x844 guess: set by the ON_TAKEDAMAGE_ALWAYS handler 0x2410a0 when it
                                       //        saves the parent from a killing blow (think interval = duration)
};
static_assert(offsetof(CDAC_Modifier_WarriorsNeverDie, m_bTriggered) == 0x844, "+0x844");

// server.dll:0x240ff0 (124 B)
CModifierFunctionResult CDAC_Modifier_WarriorsNeverDie::FUN_240ff0(const CModifierParams& params)
{
    if (m_bTriggered) {
        CDAC_NPC* pParent = GetModifierParent(this);
        if (pParent)
            FUN_2bce50(pParent);
    }
    return 0.0f;
}
