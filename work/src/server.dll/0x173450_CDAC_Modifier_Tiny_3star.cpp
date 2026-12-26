// src: RTTI CDAC_Modifier_Tiny_3star (base CDAC_Modifier; vtable server.dll:0xcbcd68);
//      str "bonus_damage", "bonus_armor", "aspd_loss", "max_stacks" (OnCreated FUN_1731a0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Tiny_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage;  // +0x840 str "bonus_damage"
    int32_t m_nBonusArmor;   // +0x844 str "bonus_armor"
    int32_t m_nAspdLoss;     // +0x848 str "aspd_loss"
    int32_t m_nMaxStacks;    // +0x84c str "max_stacks"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Tiny_3star, m_nMaxStacks) == 0x84c, "m_nMaxStacks");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_173220
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Tiny_3star::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int nStacks = GetStackCount();
    if (m_nMaxStacks < nStacks)
        nStacks = m_nMaxStacks;
    return nStacks * m_nBonusDamage;
}
