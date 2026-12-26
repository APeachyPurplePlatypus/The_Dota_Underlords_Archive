// src: RTTI CDAC_Modifier_Desolator_Debuff (vtable server.dll:0xd5da50; OnCreated slot 68 = 0x249ca0)
// src: str "target_armor" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Desolator_Debuff : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_25ba30
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nTargetArmor; // +0x840 str "target_armor"
};
static_assert(offsetof(CDAC_Modifier_Desolator_Debuff, m_nTargetArmor) == 0x840, "+0x840");

// server.dll:0x25ba40 (98 B)
CModifierFunctionResult CDAC_Modifier_Desolator_Debuff::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasSupportGem())
        return (float)-(GetStackCount() * m_nTargetArmor);
    return (float)-m_nTargetArmor;
}
