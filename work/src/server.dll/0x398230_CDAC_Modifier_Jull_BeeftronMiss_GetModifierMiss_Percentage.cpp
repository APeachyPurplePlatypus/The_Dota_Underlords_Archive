// src: RTTI CDAC_Modifier_Jull_BeeftronMiss (base CDAC_Modifier; vtable server.dll:0xe06df0); str "num_attacks" (OnCreated FUN_178ac0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: FUN_2a2d00 (ends the modifier; signature as in work/src/server.dll/include/w189_dac_modifier_decls.h)
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

class CDAC_Modifier_Jull_BeeftronMiss : public CDAC_Modifier {
public:
    int32_t m_nNumAttacks; // +0x840 str "num_attacks"
    CModifierFunctionResult GetModifierMiss_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Jull_BeeftronMiss, m_nNumAttacks) == 0x840, "m_nNumAttacks");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MISS_PERCENTAGE (+0x298); registered by the class's vtable slot 75
CModifierFunctionResult CDAC_Modifier_Jull_BeeftronMiss::GetModifierMiss_Percentage(const CModifierParams& params)
{
    if (--m_nNumAttacks < 0) {
        FUN_2a2d00(this, false);
        return 0.0f;
    }
    return 100.0f;
}
