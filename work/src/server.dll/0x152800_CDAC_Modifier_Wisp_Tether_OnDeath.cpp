// src: RTTI CDAC_Modifier_Wisp_Tether (base CDAC_Modifier; vtable server.dll:0xcb7820);
//      str "tether_break_distance", "target" (OnCreated server.dll:0x152110)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x152930, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// server.dll:0x2a2d00: removes a modifier (same declaration as work/src/server.dll/include/w189_dac_modifier_decls.h).
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bImmediate);

class CDAC_Modifier_Wisp_Tether : public CDAC_Modifier {
public:
    bool m_bTetherActive;            // +0x840 guess: name; byte flag written by OnCreated
    CHandle<CBaseEntity> m_hTarget;  // +0x844 str "target" (entity index read by OnCreated)
    int32_t m_nTetherBreakDistance;  // +0x848 str "tether_break_distance"
    CModifierFunctionResult OnDeath(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Wisp_Tether, m_nTetherBreakDistance) == 0x848, "m_nTetherBreakDistance");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH (+0x600); registered by FUN_152930
CModifierFunctionResult CDAC_Modifier_Wisp_Tether::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (pUnit == ToDACNPC(EntityFromHandle(m_hTarget)) || pUnit == GetModifierParent(this))
        FUN_2a2d00(this, false);
    return 0.0f;
}
