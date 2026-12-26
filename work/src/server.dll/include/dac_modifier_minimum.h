#pragma once
// The lowest value that the handlers of one modifierfunction return, zero values left out.
// src: expanded in server.dll:0x2b7710 (MODIFIER_PROPERTY_MIN_HEALTH) and 0x0ca1e0 (MODIFIER_PROPERTY_CASTTIME_PERCENTAGE)
#include <float.h>

#include "dac_modifier_events.h"
#include "../../../include/source2/tier0/basetypes.h"
#include "../../../include/source2/server_dac_underlord_thinker.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50

// The handler list of one modifierfunction, null when the function has none.
// guess: name (same helper as in work/src/server.dll/0x2b1200_CDAC_NPC_GetConstantBasedHealthRegen.cpp)
inline CUtlVector<ModifierFunctionHandler_t>* FindFunctionHandlers(CDAC_ModifierManager* pManager, int nFunction)
{
    uint8_t iList = pManager->m_iFunctionHandlerList[nFunction];
    if (iList == 0xff)
        return nullptr;
    return &pManager->m_vecFunctionHandlers[iList];
}

// guess: name
inline float GetModifierMinimum(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;

    float flMinimum = FLT_MAX;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        float flValue = (handler.m_pModifier->*handler.m_pfnHandler)(params).m_flValue;
        if (flValue != 0.0f)
            flMinimum = Min(flMinimum, flValue);
    }
    return flMinimum == FLT_MAX ? 0.0f : flMinimum;
}
