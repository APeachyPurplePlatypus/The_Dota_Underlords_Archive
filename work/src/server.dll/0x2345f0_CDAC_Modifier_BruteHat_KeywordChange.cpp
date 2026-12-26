// src: RTTI CDAC_Modifier_BruteHat (base CDAC_Modifier); str "health_bonus", "synergy_priority", "add_synergy_on_equip" (OnCreated server.dll:0x234550)
// Linked-group member (work/src/tus/dac_keyword_change_handlers.cpp): the shipped handler calls the out-of-line
// CUtlVector<EUnitKeyword>::AddToTail (server.dll:0x09bbd0), which a build holding a single call site of that
// instantiation expands instead; the other call sites are in the other members of the group.
#pragma once
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BruteHat : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus;                 // +0x840 str "health_bonus"
    int32_t m_nSynergyPriority;             // +0x844 str "synergy_priority"
    EUnitKeyword m_eAddSynergyOnEquip;      // +0x848 str "add_synergy_on_equip"
    CModifierFunctionResult GetModifierKeywordChange(const CModifierParams& params); // guess: name (no public name for this modifierfunction)
};
static_assert(offsetof(CDAC_Modifier_BruteHat, m_eAddSynergyOnEquip) == 0x848, "m_eAddSynergyOnEquip");

// server.dll:0x2345f0 (111 B)
// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (224; table entry +0x7c8)
CModifierFunctionResult CDAC_Modifier_BruteHat::GetModifierKeywordChange(const CModifierParams& params)
{
    CUtlVector<EUnitKeyword>& vecKeywords = const_cast<CModifierParams&>(params).vecKeywords;
    if (vecKeywords.Find(m_eAddSynergyOnEquip) == -1)
        vecKeywords.AddToTail(m_eAddSynergyOnEquip);
    return 0.0f;
}
