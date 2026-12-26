// src: schema CDAC_NPC (m_flMana +0x488, m_flMaxMana +0x48c, manager +0x440); schema enum modifierfunction
//      MODIFIER_PROPERTY_MANA_REDUCTION_AMPLIFY_PERCENTAGE (141); callee server.dll:0x298f20.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h6_dac_modifier_function_sums.h"

// server.dll:0x11efc50: the CModifierParams object passed where a property is summed without an event.
// guess: name
extern CModifierParams g_DefaultModifierParams;

// server.dll:0x2b4780 (240 B, 5 chunks): takes flMana from the unit's mana after the unit's mana-reduction
// percentage; the result stays within [0, m_flMaxMana].
// guess: free-function form and name (the lane declares the CDAC_NPC helpers it calls as FUN_<rva>(CDAC_NPC*, ...)).
void FUN_2b4780(CDAC_NPC* pUnit, float flMana)
{
    flMana *= GetModifierPercentageFactor(pUnit->m_pModifierManager, MODIFIER_PROPERTY_MANA_REDUCTION_AMPLIFY_PERCENTAGE,
                                          g_DefaultModifierParams);
    if (flMana > 0.0f) {
        float flNewMana = pUnit->m_flMana - flMana;
        pUnit->m_flMana = flNewMana > pUnit->m_flMaxMana ? pUnit->m_flMaxMana : fpmax(flNewMana, 0.0f);
    }
}
