// src: RTTI CDAC_Modifier_VoidStone (base CDAC_Modifier; vtable server.dll:0xdb1880);
//      str "mana_per_second", "offensive_bonus_damage_full_mana", "defensive_bonus_mres_full_mana",
//      "support_hp_regen_full_mana" (OnCreated FUN_29c040, OnRefresh FUN_29c0c0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_VoidStone : public CDAC_Modifier {
public:
    int32_t m_nManaPerSecond;                 // +0x840 str "mana_per_second"
    int32_t m_nOffensiveBonusDamageFullMana;  // +0x844 str "offensive_bonus_damage_full_mana"
    int32_t m_nDefensiveBonusMresFullMana;    // +0x848 str "defensive_bonus_mres_full_mana"
    int32_t m_nSupportHpRegenFullMana;        // +0x84c str "support_hp_regen_full_mana"
    CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_VoidStone, m_nSupportHpRegenFullMana) == 0x84c, "m_nSupportHpRegenFullMana");

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT (+0x358); registered by FUN_29c140
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_VoidStone::GetModifierConstantHealthRegen(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        CDAC_NPC* pParent = GetModifierParent(this);
        if ((int)(pParent->m_flMana * 100.0f / pParent->m_flMaxMana) == 100 && HasSupportGem())
            return m_nSupportHpRegenFullMana;
        return 0.0f;
    }
    return 0.0f;
}
