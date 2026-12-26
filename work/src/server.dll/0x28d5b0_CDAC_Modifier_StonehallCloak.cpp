// src: RTTI CDAC_Modifier_StonehallCloak (base CDAC_Modifier; vtable server.dll:0xda21e0);
//      str "hp_per_kill", "defensive_hp_per_kill", "offensive_dmg_each_kill", "support_kill_threshold",
//      "support_bonus_armor" (OnCreated FUN_28db50, OnRefresh FUN_28dbf0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_StonehallCloak : public CDAC_Modifier {
public:
    int32_t m_nHpPerKill;             // +0x840 str "hp_per_kill"
    int32_t m_nDefensiveHpPerKill;    // +0x844 str "defensive_hp_per_kill"
    int32_t m_nOffensiveDmgEachKill;  // +0x848 str "offensive_dmg_each_kill"
    int32_t m_nSupportKillThreshold;  // +0x84c str "support_kill_threshold"
    int32_t m_nSupportBonusArmor;     // +0x850 str "support_bonus_armor"
    int32_t m_nKillCount;             // +0x854 guess: incremented by the OnDeath handler (FUN_28d6a0), multiplies the per-kill bonuses
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_StonehallCloak, m_nKillCount) == 0x854, "m_nKillCount");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_28dc90
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_StonehallCloak::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return m_nKillCount * m_nOffensiveDmgEachKill;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS (+0x2a0); registered by FUN_28dc90
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_StonehallCloak::GetModifierPhysicalArmorBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasSupportGem()
        || m_nSupportKillThreshold > GetModifierParent(this)->m_flTotalKills)
        return 0.0f;
    return m_nSupportBonusArmor;
}
