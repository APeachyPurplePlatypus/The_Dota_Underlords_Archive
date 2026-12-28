// src: schema CDAC_ModifierManager; callers server.dll:0x2bc160 (forced attack target), 0x2bf190 (redirected target)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_dac_underlord_thinker.h"

static const uint8_t k_nNoHandlerList = 0xff; // src: value of m_iFunctionHandlerList for a function without handlers

// server.dll:0x2a6e50 (359 B)
void CDAC_ModifierManager::CollectModifiersWithPositiveValue(CUtlVector<CDAC_Modifier*>& vecModifiers, int nFunction, const CModifierParams& params)
{
    uint8_t iList = m_iFunctionHandlerList[nFunction];
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = iList == k_nNoHandlerList ? nullptr : &m_vecFunctionHandlers[iList];
    if (!pHandlers)
        return;
    for (const ModifierFunctionHandler_t& handler : *pHandlers) {
        CDAC_Modifier* pModifier = handler.m_pModifier;
        CModifierFunctionResult result = (pModifier->*handler.m_pfnHandler)(params);
        if (result.m_flValue > 0.0f)
            vecModifiers.AddToTail(pModifier);
    }
}
