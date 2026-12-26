// src: RTTI CDAC_Modifier_Synergy_Demon (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddbc48)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Demon : public CDAC_Modifier_Synergy {
public:
    void FUN_338ed0(); // src: FUN_338ed0 (called on combat start and on unit summoned)
    CModifierFunctionResult FUN_3385b0(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788) and MODIFIER_EVENT_ON_UNIT_SUMMONED
//      (+0x7a0); registered by FUN_338580 (CDAC_Modifier_Synergy_Demon vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Demon::FUN_3385b0(const CModifierParams& params)
{
    FUN_338ed0();
    return 0.0f;
}
