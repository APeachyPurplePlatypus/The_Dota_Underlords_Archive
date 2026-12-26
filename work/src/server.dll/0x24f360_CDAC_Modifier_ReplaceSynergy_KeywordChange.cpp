// src: RTTI CDAC_Modifier_ReplaceSynergy (base CDAC_Modifier; vtable server.dll:0xd5b410);
//      str "synergy_priority", "keyword_to_add", "keyword_to_remove" (OnCreated server.dll:0x24f2b0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x24f350, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ReplaceSynergy : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority;        // +0x840 str "synergy_priority"
    EUnitKeyword m_nKeywordToAdd;      // +0x844 str "keyword_to_add"
    EUnitKeyword m_nKeywordToRemove;   // +0x848 str "keyword_to_remove"
    CModifierFunctionResult GetModifierKeywordChange(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_ReplaceSynergy, m_nKeywordToRemove) == 0x848, "m_nKeywordToRemove");

// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (+0x7c8); registered by FUN_24f350
// server.dll:0x24f360 (268 B)
CModifierFunctionResult CDAC_Modifier_ReplaceSynergy::GetModifierKeywordChange(const CModifierParams& params)
{
    int iRemove = params.vecKeywords.Find(m_nKeywordToRemove);
    if (iRemove != -1) {
        if (params.vecKeywords.Find(m_nKeywordToAdd) == -1)
            const_cast<CModifierParams&>(params).vecKeywords[iRemove] = m_nKeywordToAdd;
        else
            const_cast<CModifierParams&>(params).vecKeywords.Remove(iRemove);
    }
    return 0.0f;
}
