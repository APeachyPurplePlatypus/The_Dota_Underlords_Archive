// src: RTTI CDAC_Modifier_LightningRound (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xdd4f80);
//      str "bonus_magic_resist", "bonus_armor", "bonus_aspd", "bonus_mana", "lost_health_pct" (OnCreated FUN_351ca0)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Talent (no member of it is used here)
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_LightningRound : public CDAC_Modifier_Talent {
public:
    int32_t m_nBonusMagicResist;   // +0x840 str "bonus_magic_resist"
    int32_t m_nBonusArmor;         // +0x844 str "bonus_armor"
    int32_t m_nBonusAspd;          // +0x848 str "bonus_aspd"
    int32_t m_nBonusMana;          // +0x84c str "bonus_mana"
    int32_t m_nLostHealthPct;      // +0x850 str "lost_health_pct"
    CModifierFunctionResult GetModifierMagicalResistanceBonus(const CModifierParams& params);
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);
    CModifierFunctionResult GetModifierExtraHealthPercentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_LightningRound, m_nBonusMagicResist) == 0x840, "m_nBonusMagicResist");
static_assert(offsetof(CDAC_Modifier_LightningRound, m_nBonusArmor) == 0x844, "m_nBonusArmor");
static_assert(offsetof(CDAC_Modifier_LightningRound, m_nLostHealthPct) == 0x850, "m_nLostHealthPct");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS (+0x2c8); registered by FUN_351df0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_LightningRound::GetModifierMagicalResistanceBonus(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (!HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED) && GetSynergyLevel() == 1)
        return (float)m_nBonusMagicResist;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS (+0x280); registered by FUN_351df0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_LightningRound::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (!HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED) && GetSynergyLevel() == 2)
        return (float)m_nBonusArmor;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE (+0x338); registered by FUN_351df0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_LightningRound::GetModifierExtraHealthPercentage(const CModifierParams& params)
{
    if (GetSynergyLevel() != 5)
        return 0.0f;
    return -m_nLostHealthPct * 0.01f;
}
