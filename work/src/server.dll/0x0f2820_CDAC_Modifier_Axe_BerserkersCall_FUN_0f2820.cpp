// src: RTTI CDAC_Modifier_Axe_BerserkersCall (base CDAC_Modifier; vtable server.dll:0xca4ea0); no KeyValues keys
//      (OnCreated FUN_f2790 reads none)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Axe_BerserkersCall : public CDAC_Modifier {
public:
    CModifierFunctionResult FUN_0f2820(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_PROPERTY_FORCE_ATTACK_TARGET (+0x778); registered by FUN_f2780 (vtable slot 75);
//      identical code folded with CDAC_Modifier_PudgeForceAttackHookedTarget (same registration function)
CModifierFunctionResult CDAC_Modifier_Axe_BerserkersCall::FUN_0f2820(const CModifierParams& params)
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster && pCaster->IsAlive() && !HasModifierState(GetModifierCaster(this), MODIFIER_STATE_UNTARGETABLE))
        return 1.0f;
    return 0.0f;
}
