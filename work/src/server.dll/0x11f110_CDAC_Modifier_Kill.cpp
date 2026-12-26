// src: RTTI CDAC_Modifier_Kill (base CDAC_Modifier; vtable server.dll:0xcabe78)
// (work/cal/w215/modifier_events_draft.h; base CDAC_Modifier stands for CDAC_Modifier).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Kill : public CDAC_Modifier {
public:
    CModifierFunctionResult GetUnitLifetimeFraction(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_PROPERTY_LIFETIME_FRACTION (+0x6d0); registered by FUN_11f100 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Kill::GetUnitLifetimeFraction(const CModifierParams& params)
{
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    return (GetDieTime() - flCurTime) / GetDuration();
}
