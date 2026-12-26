// src: RTTI .?AVCDAC_NPC@@ (server.dll:0x2b14d0, vtable slot 221; called by CDAC_NPC::RegenThink 0x2b1680);
//      schema CDAC_NPC::m_pModifierManager (+0x440);
//      schema enum modifierfunction HEALTH_REGEN_PERCENTAGE (71), HEALTH_REGEN_PERCENTAGE_UNIQUE (72);
//      global g_DefaultModifierParams (0x11efc50); callee server.dll:0x2b12a0 (GetHealthRegenAmplifyBonus).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_modifier_events.h"
#include "include/h6_dac_modifier_function_sums.h"
#include "include/dac_modifier_minimum.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50
float GetHealthRegenAmplifyBonus(CDAC_NPC* pUnit); // src: server.dll:0x2b12a0 guess: name

// src: guess - sum of registered handlers' values for a modifier property
inline float GetModifierSum(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    float fl = 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (pHandlers) {
        for (ModifierFunctionHandler_t& handler : *pHandlers)
            fl += (handler.m_pModifier->*handler.m_pfnHandler)(params).m_flValue;
    }
    return fl;
}

// src: guess - maximum value returned by registered handlers for a modifier property, clamped at 0
inline float GetModifierMaximum(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;
    float flMaximum = 0.0f;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        CModifierFunctionResult result = (handler.m_pModifier->*handler.m_pfnHandler)(params);
        flMaximum = fpmax(result.m_flValue, flMaximum);
    }
    return flMaximum;
}

// server.dll:0x2b14d0 (420 B)
float CDAC_NPC::GetHealthRegen()
{
    float flBase = GetConstantBasedHealthRegen() + GetBaseHealthRegen();
    float flPctRegen = GetModifierSum(m_pModifierManager, MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE, g_DefaultModifierParams) * GetMaxHealth();
    float flUniquePctRegen = GetModifierMaximum(m_pModifierManager, MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE_UNIQUE, g_DefaultModifierParams) * GetMaxHealth();
    float flRegen = (flUniquePctRegen + flPctRegen) * 0.01f + flBase;
    return flRegen + GetHealthRegenAmplifyBonus(this);
}
