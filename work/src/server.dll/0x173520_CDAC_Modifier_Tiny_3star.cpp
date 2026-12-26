// src: RTTI CDAC_Modifier_Tiny_3star (vtable server.dll:0xcbcd68; OnCreated slot 68 = 0x1731a0)
// src: str "bonus_damage", "bonus_armor", "aspd_loss", "max_stacks" (OnCreated KeyValues keys)
// NOTE: sibling handler 0x173450 (PREATTACK_BONUS_DAMAGE) is drafted by w215 in its own TU
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Tiny_3star : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_173220
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_173220
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nBonusDamage; // +0x840 str "bonus_damage"
    int32_t m_nBonusArmor;  // +0x844 str "bonus_armor"
    int32_t m_nAspdLoss;    // +0x848 str "aspd_loss"
    int32_t m_nMaxStacks;   // +0x84c str "max_stacks"
};
static_assert(offsetof(CDAC_Modifier_Tiny_3star, m_nMaxStacks) == 0x84c, "+0x84c");

// server.dll:0x173520 (198 B)
CModifierFunctionResult CDAC_Modifier_Tiny_3star::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int32_t nStacks = GetStackCount();
    if (m_nMaxStacks < nStacks)
        nStacks = m_nMaxStacks;
    return nStacks * m_nBonusArmor;
}

// server.dll:0x1735f0 (200 B)
CModifierFunctionResult CDAC_Modifier_Tiny_3star::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int32_t nStacks = GetStackCount();
    if (m_nMaxStacks < nStacks)
        nStacks = m_nMaxStacks;
    return -(nStacks * m_nAspdLoss);
}
