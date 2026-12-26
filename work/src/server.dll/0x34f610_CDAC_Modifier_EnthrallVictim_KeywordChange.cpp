// src: RTTI CDAC_Modifier_EnthrallVictim (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xddcaf8)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x34f320, vtable slot 75). The same
// code serves CDAC_Modifier_Anessix_EnthrallSpawn MODIFIER_PROPERTY_KEYWORD_CHANGE (folded; vtable server.dll:0xdd9020,
// registered by FUN_3604e0).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI .?AVCDAC_Modifier_Talent@@ (intermediate base of the talent modifiers; adds no members before +0x840 and no
//      virtual slots: the derived vtables have the 93 CDAC_Modifier slots). No shared header declares it yet.
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_EnthrallVictim : public CDAC_Modifier_Talent {
public:
    int32_t m_nBonusPureDamagePct; // +0x840 str "bonus_pure_damage_pct"
    bool m_bDemonDisabled;         // +0x844 guess: OnCreated stores the parent's MODIFIER_STATE_DEMON_DISABLED bit here
    CModifierFunctionResult GetModifierKeywordChange(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (+0x7c8); registered by FUN_34f320
// server.dll:0x34f610 (335 B, 5 chunks)
CModifierFunctionResult CDAC_Modifier_EnthrallVictim::GetModifierKeywordChange(const CModifierParams& params)
{
    if (params.vecKeywords.Find(EUnitKeyword_Demon) == -1)
        const_cast<CModifierParams&>(params).vecKeywords.AddToTail(EUnitKeyword_Demon);
    return 0.0f;
}
