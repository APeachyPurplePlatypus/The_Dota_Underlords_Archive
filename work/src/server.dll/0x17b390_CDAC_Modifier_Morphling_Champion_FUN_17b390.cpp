// src: RTTI CDAC_Modifier_Morphling_Champion (base CDAC_Modifier; vtable server.dll:0xcc8580; no OnCreated override);
//      protobuf enum EUnitKeyword (50 = EUnitKeyword_Champion)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Morphling_Champion : public CDAC_Modifier {
public:
    bool m_bActivated; // +0x840 guess: set once by OnIntervalThink (FUN_17b4c0), which then only slows its think interval
    CModifierFunctionResult FUN_17b390(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Morphling_Champion, m_bActivated) == 0x840, "m_bActivated");

// src: schema enum modifierfunction MODIFIER_PROPERTY_KEYWORD_CHANGE (+0x7c8); registered by FUN_17b260 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Morphling_Champion::FUN_17b390(const CModifierParams& params)
{
    if (m_bActivated)
        const_cast<CModifierParams&>(params).vecKeywords.AddToTail(EUnitKeyword_Champion); // keyword 50 (protobuf EUnitKeyword)
    return 0.0f;
}
