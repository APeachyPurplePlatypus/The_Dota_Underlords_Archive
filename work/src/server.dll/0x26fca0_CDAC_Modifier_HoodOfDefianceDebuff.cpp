// src: RTTI CDAC_Modifier_HoodOfDefianceDebuff (base CDAC_Modifier; vtable server.dll:0xd898a8);
//      str "offensive_magicres_debuff" (OnCreated server.dll:0x26fd00)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26fc90, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_HoodOfDefianceDebuff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveMagicResDebuff;   // +0x840 str "offensive_magicres_debuff"
    CModifierFunctionResult GetModifierMagicalResistanceBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_HoodOfDefianceDebuff, m_nOffensiveMagicResDebuff) == 0x840, "m_nOffensiveMagicResDebuff");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS (+0x2c8); registered by FUN_26fc90
CModifierFunctionResult CDAC_Modifier_HoodOfDefianceDebuff::GetModifierMagicalResistanceBonus(const CModifierParams& params)
{
    if (!HasOffensiveGem())
        return 0.0f;
    return (float)-m_nOffensiveMagicResDebuff;
}
