// src: RTTI CDAC_Modifier_ChainMail (vtable server.dll:0xd4d4a0; OnCreated slot 68 = 0x235a10)
// src: str "bonus_armor", "defensive_bonus_armor", "offensive_damage_return", "support_aoe_armor", "support_aoe_radius" (OnCreated KeyValues keys)
// src: schema enums DAMAGE_TYPES, DACDamageFlag_t
// NOTE: identical code folding: the same body is the HEALTH_REGEN_CONSTANT handler of CDAC_Modifier_HeaddressBuff and the
// NOTE: HEALTH_BONUS handler of CDAC_Modifier_VitalityBooster
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ChainMail : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_BEFORE_TAKING_DAMAGE; registered at +0x7a8 by FUN_235d50
    // (body server.dll:0x235d70 is held: it matches only on the older compiler, see work/notes/recipe-adoption-2026-11-28.md)
    CModifierFunctionResult FUN_235d70(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS; registered at +0x2a0 by FUN_235d50
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);

    int32_t m_nBonusArmor;            // +0x840 str "bonus_armor"
    int32_t m_nDefensiveBonusArmor;   // +0x844 str "defensive_bonus_armor"
    int32_t m_nOffensiveDamageReturn; // +0x848 str "offensive_damage_return"
};
static_assert(offsetof(CDAC_Modifier_ChainMail, m_nOffensiveDamageReturn) == 0x848, "+0x848");

// server.dll:0x236060 (222 B)
CModifierFunctionResult CDAC_Modifier_ChainMail::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return (float)(m_nBonusArmor + m_nDefensiveBonusArmor);
    return (float)m_nBonusArmor;
}
