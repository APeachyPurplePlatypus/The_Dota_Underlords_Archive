// src: RTTI - CDAC_Ability vtable slot 230; server.dll:0xcdd10

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_dac_underlord_thinker.h"

// As in 0x0ca1e0_CDAC_Ability_GetEffectiveCastPoint.cpp. guess: name
static CUtlVector<ModifierFunctionHandler_t>* GetModifierHandlers(CDAC_ModifierManager* pManager, modifierfunction eFunction) {
    uint8_t iList = pManager->m_iFunctionHandlerList[eFunction];
    return iList == 0xff ? nullptr : &pManager->m_vecFunctionHandlers[iList];
}

// The highest value of the handlers of one modifierfunction, at least 0. guess: name
static float GetMaximumModifierValue(CDAC_ModifierManager* pManager, modifierfunction eFunction, const CModifierParams& params) {
    if (!pManager->HasFunctionHandlers(eFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = GetModifierHandlers(pManager, eFunction);
    if (!pHandlers)
        return 0.0f;
    float flMaximum = 0.0f;
    ModifierFunctionHandler_t* pEnd = pHandlers->Base() + pHandlers->Count();
    for (ModifierFunctionHandler_t* pHandler = pHandlers->Base(); pHandler != pEnd; ++pHandler) {
        CModifierFunctionResult result = (pHandler->m_pModifier->*pHandler->m_pfnHandler)(params);
        flMaximum = fpmax(result.m_flValue, flMaximum);
    }
    return flMaximum;
}

// An ability without a cooldown left can be used, and so can any ability of a caster whose modifiers ignore cooldowns.
bool CDAC_Ability::IsAbilityActivatable() {
    CModifierParams params;
    SetHandlePartsFromEntity(params.hAbility, this);
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (pCaster && GetMaximumModifierValue(pCaster->m_pModifierManager, MODIFIER_PROPERTY_IGNORE_COOLDOWN, params) > 0.0f)
        return true;
    float flRemaining = GetAbilityCaster(this) ? m_fCooldown : 0.0f;
    if (flRemaining > 0.0f || m_bInIndefiniteCooldown)
        return false;
    return true;
}
