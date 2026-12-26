// src: RTTI CDAC_Modifier_Legion_Commander_Duel (base CDAC_Modifier; vtable server.dll:0xcb3150)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x140ce0, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_lc_duel.h"

// src: schema enum modifierfunction MODIFIER_PROPERTY_FORCE_ATTACK_TARGET (+0x778); registered by FUN_140ce0
CModifierFunctionResult CDAC_Modifier_Legion_Commander_Duel::GetModifierForceAttackTarget(const CModifierParams& params)
{
    CDAC_NPC* pTarget = GetForceAttackTarget();
    if (pTarget && pTarget->IsAlive() && !HasModifierState(pTarget, MODIFIER_STATE_UNTARGETABLE))
        return 1.0f;
    return 0.0f;
}
