// src: RTTI .?AVCDAC_ModifierManager@@ (schema CDAC_ModifierManager, sizeof 0x140); callee server.dll:0x298f20
//      (CDAC_ModifierManager::GetFunctionHandlers); callers server.dll:0x2b28b0 (status-resisted duration), 0x2b239f,
//      0xce046, 0x2b8cb1 pass the unit's manager (+0x440), a modifierfunction and a CModifierParams.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_underlord_thinker.h"

// server.dll:0xc8a20 (268 B, 5 chunks)
// guess: name. Percentages of one modifierfunction stacked multiplicatively.
float CDAC_ModifierManager::GetDiminishingPercentageFactor(int nFunction, const CModifierParams& params)
{
    if (!HasFunctionHandlers(nFunction))
        return 1.0f;
    CUtlVector<ModifierFunctionHandler_t>& vecHandlers = GetFunctionHandlers(nFunction);
    ModifierFunctionHandler_t* pEnd = vecHandlers.Base() + vecHandlers.Count();
    float flRemaining = 1.0f;
    for (ModifierFunctionHandler_t* pHandler = vecHandlers.Base(); pHandler != pEnd; ++pHandler) {
        float flValue = (pHandler->m_pModifier->*pHandler->m_pfnHandler)(params).m_flValue;
        if (flValue > 99.99f)
            flRemaining = 0.0f;
        else
            flRemaining *= 1.0f - flValue * 0.01f;
    }
    return 1.0f - flRemaining + 1.0f;
}
