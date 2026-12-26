// src: RTTI CDAC_Modifier_TrollWarlord_Fervor (base CDAC_Modifier; vtable server.dll:0xca3a08);
//      str "attack_speed", "max_stacks" (OnCreated server.dll:0xe54a0, OnRefresh server.dll:0xe5500)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0xe5550). The same code serves
// CDAC_Modifier_Razor_StaticLinkBuff MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (folded; registered by FUN_171e90,
// its +0x840 is str "stolen_dmg").
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_TrollWarlord_Fervor : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;   // +0x840 str "attack_speed"
    int32_t m_nMaxStacks;     // +0x844 str "max_stacks"
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_TrollWarlord_Fervor, m_nAttackSpeed) == 0x840, "m_nAttackSpeed");

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_e5550
// server.dll:0xe5570 (187 B)
CModifierFunctionResult CDAC_Modifier_TrollWarlord_Fervor::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(LookupModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    return (float)(GetStackCount() * m_nAttackSpeed);
}
