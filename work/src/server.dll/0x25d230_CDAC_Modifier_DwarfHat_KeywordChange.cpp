// src: RTTI CDAC_Modifier_DwarfHat (base CDAC_Modifier); str "synergy_priority", "add_synergy_on_equip", "pierce_damage_pct" (OnCreated server.dll:0x25d1a0)
// Linked-group member (work/src/tus/dac_keyword_change_handlers.cpp): the shipped handler calls the out-of-line
// CUtlVector<EUnitKeyword>::AddToTail (server.dll:0x09bbd0), which a build holding a single call site of that
// instantiation expands instead; the other call sites are in the other members of the group.
#pragma once
#include "include/dac_modifier_events.h"

class CDAC_Modifier_DwarfHat : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority;             // +0x840 str "synergy_priority"
    EUnitKeyword m_eAddSynergyOnEquip;      // +0x844 str "add_synergy_on_equip"
    int32_t m_nPierceDamagePct;             // +0x848 str "pierce_damage_pct"
    CModifierFunctionResult GetModifierKeywordChange(const CModifierParams& params); // guess: name (no public name for this modifierfunction)
};
static_assert(offsetof(CDAC_Modifier_DwarfHat, m_eAddSynergyOnEquip) == 0x844, "m_eAddSynergyOnEquip");

// server.dll:0x25d230 (111 B)
// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (224; table entry +0x7c8)
CModifierFunctionResult CDAC_Modifier_DwarfHat::GetModifierKeywordChange(const CModifierParams& params)
{
    CUtlVector<EUnitKeyword>& vecKeywords = const_cast<CModifierParams&>(params).vecKeywords;
    if (vecKeywords.Find(m_eAddSynergyOnEquip) == -1)
        vecKeywords.AddToTail(m_eAddSynergyOnEquip);
    return 0.0f;
}
