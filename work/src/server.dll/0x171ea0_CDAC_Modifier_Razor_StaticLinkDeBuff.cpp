// src: RTTI CDAC_Modifier_Razor_StaticLinkDeBuff (base CDAC_Modifier; vtable server.dll:0xcbc1a8);
//      str "stolen_dmg", "max_stacks" (OnCreated FUN_171f00, OnRefresh FUN_171f60)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Razor_StaticLinkDeBuff : public CDAC_Modifier {
public:
    int32_t m_nStolenDmg;   // +0x840 str "stolen_dmg"
    int32_t m_nMaxStacks;   // +0x844 str "max_stacks"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Razor_StaticLinkDeBuff, m_nMaxStacks) == 0x844, "m_nMaxStacks");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_171fc0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Razor_StaticLinkDeBuff::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    int32_t nStacks = GetStackCount();
    if (m_nMaxStacks < nStacks)
        nStacks = m_nMaxStacks;
    return -(nStacks * m_nStolenDmg);
}
