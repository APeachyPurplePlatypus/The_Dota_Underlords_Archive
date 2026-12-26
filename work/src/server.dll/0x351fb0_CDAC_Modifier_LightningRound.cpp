// src: RTTI CDAC_Modifier_LightningRound (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xdd4f80; OnCreated slot 68 = 0x351ca0)
// src: str "bonus_magic_resist", "bonus_armor", "bonus_aspd", "bonus_mana", "lost_health_pct" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Talent (intermediate base; the derived members start at +0x840)
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_LightningRound : public CDAC_Modifier_Talent {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_351df0
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nBonusMagicResist; // +0x840 str "bonus_magic_resist"
    int32_t m_nBonusArmor;       // +0x844 str "bonus_armor"
    int32_t m_nBonusAspd;        // +0x848 str "bonus_aspd"
};
static_assert(offsetof(CDAC_Modifier_LightningRound, m_nBonusAspd) == 0x848, "+0x848");

// server.dll:0x351fb0 (185 B)
CModifierFunctionResult CDAC_Modifier_LightningRound::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && GetSynergyLevel() == 3)
        return (float)m_nBonusAspd;
    return 0.0f;
}
