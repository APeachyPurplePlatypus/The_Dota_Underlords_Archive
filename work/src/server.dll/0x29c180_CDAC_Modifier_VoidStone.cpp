// src: RTTI CDAC_Modifier_VoidStone (vtable server.dll:0xdb1880; OnCreated slot 68 = 0x29c040)
// src: str "mana_per_second", "offensive_bonus_damage_full_mana", "defensive_bonus_mres_full_mana" (OnCreated KeyValues keys)
// src: schema CDAC_NPC::m_flMana (+0x488), m_flMaxMana (+0x48c)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VoidStone : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS; registered at +0x2c8 by FUN_29c140
    CModifierFunctionResult GetModifierMagicalResistanceBonus(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE; registered at +0x1d8 by FUN_29c140
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);

    int32_t m_nManaPerSecond;                // +0x840 str "mana_per_second"
    int32_t m_nOffensiveBonusDamageFullMana; // +0x844 str "offensive_bonus_damage_full_mana"
    int32_t m_nDefensiveBonusMresFullMana;   // +0x848 str "defensive_bonus_mres_full_mana"
};
static_assert(offsetof(CDAC_Modifier_VoidStone, m_nDefensiveBonusMresFullMana) == 0x848, "+0x848");

// server.dll:0x29c180 (290 B): only at full mana
CModifierFunctionResult CDAC_Modifier_VoidStone::GetModifierMagicalResistanceBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pParent = GetModifierParent(this);
    if ((int)(pParent->m_flMana * 100.0f / pParent->m_flMaxMana) == 100 && HasDefensiveGem())
        return (float)m_nDefensiveBonusMresFullMana;
    return 0.0f;
}

// server.dll:0x29c3e0 (290 B): only at full mana
CModifierFunctionResult CDAC_Modifier_VoidStone::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pParent = GetModifierParent(this);
    if ((int)(pParent->m_flMana * 100.0f / pParent->m_flMaxMana) == 100 && HasOffensiveGem())
        return (float)m_nOffensiveBonusDamageFullMana;
    return 0.0f;
}
