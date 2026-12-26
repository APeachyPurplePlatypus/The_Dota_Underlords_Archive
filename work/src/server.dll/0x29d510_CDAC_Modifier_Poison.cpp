// src: RTTI CDAC_Modifier_Poison (vtable server.dll:0xdb3eb0; OnCreated slot 68 = 0x29d4b0)
// NOTE: the class is also declared in the frozen work/include/source2/server_modifier_poison.h (stand-in layout); this draft
// NOTE: declares it on its own (no members needed).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Poison : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE; registered at +0x208 by FUN_29d4f0
    CModifierFunctionResult GetModifierHPRegenAmplify_Percentage(const CModifierParams& params);

};

// server.dll:0x29d510 (56 B)
CModifierFunctionResult CDAC_Modifier_Poison::GetModifierHPRegenAmplify_Percentage(const CModifierParams& params)
{
    return GetStackCount() * -15;
}
