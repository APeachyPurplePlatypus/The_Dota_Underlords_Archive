// src: RTTI CDAC_Modifier_WarriorsNeverDie_Hat (base CDAC_Modifier; vtable server.dll:0xd600a8);
//      str "invulnerability_duration", "bonus_armor"
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_WarriorsNeverDie_Hat : public CDAC_Modifier {
public:
    float m_flInvulnerabilityDuration; // +0x840 str "invulnerability_duration" (FUN_241700 / FUN_241750)
    int32_t m_nBonusArmor;             // +0x844 str "bonus_armor"
    bool m_bTriggered;                 // +0x848 guess: set once the never-die effect fires (FUN_2418b0, with
                                       //        "particles/items/warriors_never_die/warriors_never_die.vpcf")
    CModifierFunctionResult FUN_241800(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_WarriorsNeverDie_Hat, m_bTriggered) == 0x848, "m_bTriggered");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_END (+0x798); registered by FUN_2417b0 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_WarriorsNeverDie_Hat::FUN_241800(const CModifierParams& params)
{
    if (m_bTriggered) {
        CDAC_NPC* pParent = GetModifierParent(this);
        if (pParent)
            FUN_2bce50(pParent);
    }
    return 0.0f;
}
