// src: schema CDAC_ModifierManager; server.dll:0x2a6840 (called for the health regeneration of a unit, 0x2b13ae)

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/server_dac_underlord_thinker.h"

// As in 0x0ca1e0_CDAC_Ability_GetEffectiveCastPoint.cpp. guess: name
static CUtlVector<ModifierFunctionHandler_t>* GetModifierHandlers(CDAC_ModifierManager* pManager, modifierfunction eFunction) {
    uint8_t iList = pManager->m_iFunctionHandlerList[eFunction];
    return iList == 0xff ? nullptr : &pManager->m_vecFunctionHandlers[iList];
}

// The highest value of the handlers of one modifierfunction, at least 0. guess: name. Unlike the copy in
// server_dac_ability_cooldown.cpp, a missing list does not return early: shipped code goes on to the caller's product.
static float GetMaximumModifierValue(CDAC_ModifierManager* pManager, modifierfunction eFunction, const CModifierParams& params) {
    if (!pManager->HasFunctionHandlers(eFunction))
        return 0.0f;
    float flMaximum = 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = GetModifierHandlers(pManager, eFunction);
    if (pHandlers) {
        ModifierFunctionHandler_t* pEnd = pHandlers->Base() + pHandlers->Count();
        for (ModifierFunctionHandler_t* pHandler = pHandlers->Base(); pHandler != pEnd; ++pHandler) {
            CModifierFunctionResult result = (pHandler->m_pModifier->*pHandler->m_pfnHandler)(params);
            flMaximum = fpmax(result.m_flValue, flMaximum);
        }
    }
    return flMaximum;
}

float CDAC_ModifierManager::GetSourceAmplifiedSum(int nFunction) {
    if (!HasFunctionHandlers(nFunction))
        return 0.0f;
    CModifierParams params;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = GetModifierHandlers(this, (modifierfunction)nFunction);
    if (!pHandlers)
        return 0.0f;
    float flSum = 0.0f;
    ModifierFunctionHandler_t* pEnd = pHandlers->Base() + pHandlers->Count();
    for (ModifierFunctionHandler_t* pHandler = pHandlers->Base(); pHandler != pEnd; ++pHandler) {
        CDAC_Modifier* pModifier = pHandler->m_pModifier;
        CDAC_NPC* pCaster = GetModifierCaster(pModifier);
        if (!pCaster)
            continue;
        float flAmplify =
            GetMaximumModifierValue(pCaster->m_pModifierManager, MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE_SOURCE, params) * 0.01f;
        if (flAmplify > 0.0f) {
            CModifierFunctionResult result = (pModifier->*pHandler->m_pfnHandler)(params);
            result.m_flValue *= flAmplify;
            flSum += result.m_flValue;
        }
    }
    return flSum;
}
