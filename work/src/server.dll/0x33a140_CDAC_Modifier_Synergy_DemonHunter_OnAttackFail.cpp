// src: RTTI CDAC_Modifier_Synergy_DemonHunter (bases CDAC_Modifier_Synergy, CDAC_Modifier); class declared in the shared
//      header work/include/source2/server_dac_modifier_dtors.h
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_dac_modifier_dtors.h"
#include "include/dac_modifier_events.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_FAIL (+0x570); registered by FUN_339700 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter::OnAttackFail(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (m_bCritAttack && pAttacker && pTarget) {
        CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hattacker));
        if (pUnit && pUnit == GetModifierParent(this) && pAttacker != pTarget)
            m_bCritAttack = false;
    }
    return 0.0f;
}
