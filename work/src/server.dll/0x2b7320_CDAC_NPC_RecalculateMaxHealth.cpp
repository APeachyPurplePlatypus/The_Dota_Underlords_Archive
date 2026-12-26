// src: server.dll:0x2b7320 (1006 B), called when a unit is spawned, changes rank or gains or loses a modifier. Sets the maximum health
//      from the starting value and the HEALTH_BONUS, EXTRA_HEALTH_BONUS and EXTRA_HEALTH_PERCENTAGE properties, then keeps the
//      share of health the unit had. guess: names of the function and of the three helpers below. Area game.
#include <xmmintrin.h>

#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_minimum.h"

// Plain sum of the handlers' values, 0 when no modifier declares the function.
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

// Result of the handler whose modifier has the highest priority.
inline float GetModifierByPriority(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;
    ModifierFunctionHandler_t* pBest = nullptr;
    int nHighestPriority = -999;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        int nPriority = handler.m_pModifier->GetPriority();
        if (nPriority > nHighestPriority) {
            nHighestPriority = nPriority;
            pBest = &handler;
        }
    }
    if (!pBest)
        return 0.0f;
    CModifierFunctionResult result(0.0f);
    result = (pBest->m_pModifier->*pBest->m_pfnHandler)(params);
    return result.m_flValue;
}

// Highest value of the handlers, not below 0.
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
        flMaximum = Max(result.m_flValue, flMaximum);
    }
    return flMaximum;
}

void CDAC_NPC::RecalculateMaxHealth()
{
    float flHealthFraction = GetMaxHealth() == 0 ? 0.0f : (float)m_iHealth / GetMaxHealth();

    m_flBaseMaxHealth = m_iStartingMaxHealth + GetModifierSum(m_pModifierManager, MODIFIER_PROPERTY_HEALTH_BONUS, g_DefaultModifierParams);
    float flBypassRestrictions =
        GetModifierByPriority(m_pModifierManager, MODIFIER_PROPERTY_BYPASSES_HEALING_RESTRICTIONS, g_DefaultModifierParams);

    float flMaxHealth =
        GetModifierSum(m_pModifierManager, MODIFIER_PROPERTY_EXTRA_HEALTH_BONUS, g_DefaultModifierParams) + m_flBaseMaxHealth;
    flMaxHealth *= GetModifierSum(m_pModifierManager, MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE, g_DefaultModifierParams) + 1.0f;

    m_iMaxHealth = (int)Max(flMaxHealth, 1.0f);

    int nOldHealth = m_iHealth;
    float flHealth = GetMaxHealth() * flHealthFraction;
    int nHealth = _mm_cvtss_si32(_mm_load_ss(&flHealth));
    if (nOldHealth < nHealth) {
        bool bHealingDisabled =
            GetModifierMaximum(m_pModifierManager, MODIFIER_PROPERTY_DISABLE_HEALING, g_DefaultModifierParams) == 1.0f || m_bIsPlaceableItem;
        if (bHealingDisabled && gpGlobals->m_nTickCount >= g_pDACGameRules->m_nCombatStartTick && !(flBypassRestrictions > 0.0f))
            return;
    }
    if (m_lifeState == 0)
        SetHealth(Max(1, nHealth));
}
