// src: RTTI CDAC_Modifier_HornOfTheAlpha (base CDAC_Modifier); class declared in the shared header
//      work/include/source2/server_dac_modifier_horn_alpha.h
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_dac_modifier_horn_alpha.h"
#include "include/dac_modifier_events.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED (+0x7a0); registered by FUN_270880 (vtable slot 75).
// When the parent itself is summoned and no horn summon is alive, the think timer restarts with the summon cooldown.
CModifierFunctionResult CDAC_Modifier_HornOfTheAlpha::FUN_270920(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.htarget));
    if (pUnit && pUnit == GetModifierParent(this) && !EntityFromHandle(m_hSummon)) {
        m_flThinkInterval = m_flSummonCooldown;
        m_flThinkTimeAccumulator = 0.0f;
    }
    return 0.0f;
}
