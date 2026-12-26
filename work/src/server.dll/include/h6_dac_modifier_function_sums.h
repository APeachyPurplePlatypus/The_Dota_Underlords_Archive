#pragma once
// ============================================================================================================
// Inline sums over the registered handlers of one modifierfunction (CDAC_ModifierManager function lists).
// Owner: modifier event-handler lane (h6, 2026-11-29). Include after dac_modifier_events.h.
// src: server.dll:0x298f20 (CDAC_ModifierManager::GetFunctionHandlers), inline expansions server.dll:0x29087f..0x290903
//      (CDAC_Modifier_TankBuster) and the other 35 call sites of 0x298f20.
// ============================================================================================================
#include "dac_modifier_events.h"
#include "../../../include/source2/server_dac_underlord_thinker.h"

// Percentage property of a unit as a factor: (100 + sum of the handlers' values) / 100, 1.0 when no modifier
// declares the function.
// guess: name; inline accessor expanded in its callers (server.dll:0x290700 with
//        MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE; constants 100.0f / 0.01f / 1.0f).
inline float GetModifierPercentageFactor(CDAC_ModifierManager* pManager, modifierfunction eFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(eFunction))
        return 1.0f;
    CUtlVector<ModifierFunctionHandler_t>& vecHandlers = pManager->GetFunctionHandlers(eFunction);
    ModifierFunctionHandler_t* pEnd = vecHandlers.Base() + vecHandlers.Count();
    float flPercent = 100.0f;
    for (ModifierFunctionHandler_t* pHandler = vecHandlers.Base(); pHandler != pEnd; ++pHandler)
        flPercent += (pHandler->m_pModifier->*pHandler->m_pfnHandler)(params).m_flValue;
    return flPercent * 0.01f;
}
