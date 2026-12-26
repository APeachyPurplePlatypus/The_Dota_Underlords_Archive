// src: RTTI CDAC_Modifier_HypeBreaker (base CDAC_Modifier; vtable server.dll:0xd5cba0);
//      str "hype_burn" (OnCreated server.dll:0x2530f0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x253170, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/gm1_dac_unit_def.h"

class CDAC_Modifier_HypeBreaker : public CDAC_Modifier {
public:
    int32_t m_nHypeBurn;        // +0x840 str "hype_burn"
    bool m_bCanBurnHype;        // +0x844 guess: name; refreshed by OnIntervalThink (server.dll:0x2531a0) from FUN_2535f0
    CModifierFunctionResult FUN_2537d0(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_HypeBreaker, m_bCanBurnHype) == 0x844, "m_bCanBurnHype");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID (+0x7d0); registered by FUN_253170
CModifierFunctionResult CDAC_Modifier_HypeBreaker::FUN_2537d0(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(LookupEntity(params.htarget));
    if (!pTarget)
        return 0.0f;
    const DACUnitDef* pUnitDef = GetUnitDef(pTarget);
    bool bIsUnderlord = pUnitDef ? pUnitDef->m_bIsUnderlord : false;
    if (bIsUnderlord)
        return 0.0f;
    return (float)(m_bCanBurnHype != false);   // shipped compares the flag (cmp/setne) before converting
}
