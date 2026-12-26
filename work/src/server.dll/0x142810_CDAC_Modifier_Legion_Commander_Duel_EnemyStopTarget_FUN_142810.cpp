// src: RTTI CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget (base CDAC_Modifier; vtable server.dll:0xcb3730)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget : public CDAC_Modifier {
public:
    CModifierFunctionResult FUN_142810(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_PROPERTY_BEST_TARGET (+0x7c0); registered by FUN_142990 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget::FUN_142810(const CModifierParams& params)
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster && pCaster->IsAlive())
        return 8.0f;
    return 0.0f;
}
