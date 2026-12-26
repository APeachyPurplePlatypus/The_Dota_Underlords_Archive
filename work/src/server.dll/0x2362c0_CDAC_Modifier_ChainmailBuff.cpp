// src: RTTI CDAC_Modifier_ChainmailBuff (vtable server.dll:0xd4da80; OnCreated slot 68 = 0x236380)
// src: str "support_aoe_armor" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ChainmailBuff : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_2362b0
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nSupportAoeArmor; // +0x840 str "support_aoe_armor"
};
static_assert(offsetof(CDAC_Modifier_ChainmailBuff, m_nSupportAoeArmor) == 0x840, "+0x840");

// server.dll:0x2362c0 (184 B)
CModifierFunctionResult CDAC_Modifier_ChainmailBuff::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && HasSupportGem())
        return (float)m_nSupportAoeArmor;
    return 0.0f;
}
