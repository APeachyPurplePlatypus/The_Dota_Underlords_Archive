// src: RTTI .?AVCDAC_NPC@@ (server.dll:0x2b42c0, called by CDAC_Ability::PayManaCost 0x0cb7ce);
//      schema CDAC_NPC::m_flMana (+0x488), m_flMaxMana (+0x48c), m_pModifierManager (+0x440);
//      schema enum modifierfunction MODIFIER_PROPERTY_SPELLS_REQUIRE_HP (195), MODIFIER_EVENT_ON_SPENT_MANA (169);
//      schema enum DAMAGE_TYPES DAMAGE_TYPE_PURE (4), DACDamageFlag_t (0x224);
//      callees server.dll:0x2b65f0 (ApplyDamage), 0x2a5700 (DispatchModifierEvent), CDAC_Ability::GetManaCost (slot 252).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/h6_dac_modifier_function_sums.h"
#include "source2/entity_handle_parts.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50
void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params); // src: server.dll:0x2a5700 guess: name
void ApplyDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags, int nFlags); // src: server.dll:0x2b65f0 guess: name

// src: guess - locate the handler list for a registered modifier property.
static CUtlVector<ModifierFunctionHandler_t>* GetModifierHandlers(CDAC_ModifierManager* pManager, modifierfunction eProperty)
{
    uint8_t nIndex = pManager->m_iFunctionHandlerList[eProperty];
    return nIndex == 0xff ? nullptr : &pManager->m_vecFunctionHandlers[nIndex];
}

// src: guess - sum of values returned by registered handlers for a modifier property.
static float GetModifierPropertySum(CDAC_ModifierManager* pManager, modifierfunction eProperty)
{
    if (!pManager->HasFunctionHandlers(eProperty))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = GetModifierHandlers(pManager, eProperty);
    if (!pHandlers)
        return 0.0f;
    ModifierFunctionHandler_t* pEnd = pHandlers->Base() + pHandlers->Count();
    float flSum = 0.0f;
    for (ModifierFunctionHandler_t* pHandler = pHandlers->Base(); pHandler != pEnd; ++pHandler)
        flSum += (pHandler->m_pModifier->*pHandler->m_pfnHandler)(g_DefaultModifierParams).m_flValue;
    return flSum;
}

// server.dll:0x2b42c0 (699 B, 3 chunks)
// src: guess - CDAC_NPC::SpendMana deducts mana (or deals pure HP-loss damage if SPELLS_REQUIRE_HP > 0) and fires ON_SPENT_MANA
void SpendMana(CDAC_NPC* pUnit, float flMana, CDAC_Ability* pAbility)
{
    if (flMana < 0.0f)
        return;

    float flSpend = fpmin(pUnit->m_flMana, flMana);
    float flHpMult = GetModifierPropertySum(pUnit->m_pModifierManager, MODIFIER_PROPERTY_SPELLS_REQUIRE_HP);
    if (flHpMult > 0.0f) {
        if (pAbility) {
            float flDamage = (float)pAbility->GetManaCost(-1) * flHpMult;
            ApplyDamage(
                pUnit,
                pUnit,
                pAbility,
                flDamage,
                DAMAGE_TYPE_PURE,
                DAC_DAMAGE_FLAG_BYPASSES_INVULNERABILITY | DAC_DAMAGE_FLAG_HPLOSS | DAC_DAMAGE_FLAG_NO_DAMAGE_MULTIPLIERS,
                0);
        }
        return;
    }

    float flNewMana = pUnit->m_flMana - flSpend;
    if (flNewMana > pUnit->m_flMaxMana)
        flNewMana = pUnit->m_flMaxMana;
    else if (flNewMana < 0.0f)
        flNewMana = 0.0f;
    pUnit->m_flMana = flNewMana;

    CModifierParams params;
    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hunit), pUnit);
    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hAbility), pAbility);
    params.nCost = (int)flSpend;
    DispatchModifierEvent(MODIFIER_EVENT_ON_SPENT_MANA, params);
}
