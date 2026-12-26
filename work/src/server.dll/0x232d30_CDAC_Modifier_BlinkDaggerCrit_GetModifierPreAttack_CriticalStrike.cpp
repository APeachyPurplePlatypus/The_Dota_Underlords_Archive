// src: RTTI CDAC_Modifier_BlinkDaggerCrit (base CDAC_Modifier; vtable server.dll:0xd4c010);
//      str "offensive_crit_dmg" (OnCreated FUN_232d80, OnRefresh FUN_232db0)
// (tier E sibling sweep: the w196 "ModDestroy?" callee is FUN_2a2d00, declared in include/w189_dac_modifier_decls.h)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: FUN_2a2d00 (ends the modifier; signature as in work/src/server.dll/include/w189_dac_modifier_decls.h)
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

class CDAC_Modifier_BlinkDaggerCrit : public CDAC_Modifier {
public:
    int32_t m_nOffensiveCritDmg; // +0x840 str "offensive_crit_dmg"
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BlinkDaggerCrit, m_nOffensiveCritDmg) == 0x840, "m_nOffensiveCritDmg");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE (+0x400); registered by FUN_232de0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_BlinkDaggerCrit::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    FUN_2a2d00(this, false);
    return (float)m_nOffensiveCritDmg;
}
