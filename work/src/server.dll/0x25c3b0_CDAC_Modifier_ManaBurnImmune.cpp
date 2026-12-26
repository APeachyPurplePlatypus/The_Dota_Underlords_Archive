// src: RTTI CDAC_Modifier_ManaBurnImmune (vtable server.dll:0xd5e030; OnCreated slot 68 = 0x95180 (base, no keys))
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ManaBurnImmune : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_MANA_REDUCTION_AMPLIFY_PERCENTAGE; registered at +0x530 by FUN_25c3a0
    CModifierFunctionResult FUN_25c3b0(const CModifierParams& params);

};

// server.dll:0x25c3b0 (199 B)
CModifierFunctionResult CDAC_Modifier_ManaBurnImmune::FUN_25c3b0(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return -100.0f;
    return 0.0f;
}
