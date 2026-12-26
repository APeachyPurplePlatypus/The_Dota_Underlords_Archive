// src: RTTI CDAC_Modifier_AnessixsGift (base CDAC_Modifier); str "keyword_to_add" (OnCreated server.dll:0x34dfd0)
// Linked-group member (work/src/tus/dac_keyword_change_handlers.cpp): the shipped handler calls the out-of-line
// CUtlVector<EUnitKeyword>::AddToTail (server.dll:0x09bbd0), which a build holding a single call site of that
// instantiation expands instead; the other call sites are in the other members of the group.
#pragma once
#include "include/dac_modifier_events.h"

class CDAC_Modifier_AnessixsGift : public CDAC_Modifier {
public:
    EUnitKeyword m_eKeywordToAdd;           // +0x840 str "keyword_to_add"
    CModifierFunctionResult GetModifierKeywordChange(const CModifierParams& params); // guess: name (no public name for this modifierfunction)
};
static_assert(offsetof(CDAC_Modifier_AnessixsGift, m_eKeywordToAdd) == 0x840, "m_eKeywordToAdd");

// server.dll:0x34e030 (111 B)
// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (224; table entry +0x7c8)
CModifierFunctionResult CDAC_Modifier_AnessixsGift::GetModifierKeywordChange(const CModifierParams& params)
{
    CUtlVector<EUnitKeyword>& vecKeywords = const_cast<CModifierParams&>(params).vecKeywords;
    if (vecKeywords.Find(m_eKeywordToAdd) == -1)
        vecKeywords.AddToTail(m_eKeywordToAdd);
    return 0.0f;
}
