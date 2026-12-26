// src: RTTI CDAC_Modifier_StonehallPike (vtable server.dll:0xd9fb98; OnCreated slot 68 = 0x28e950)
// src: str "damage_per_kill", "attack_damage", "max_damage", "offensive_damage_per_kill", "defensive_heal_each_kill", "support_kill_threshold", "support_bonus_aspd" (OnCreated KeyValues keys)
// src: schema CDAC_NPC::m_flTotalKills (+0x854)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_StonehallPike : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_28eae0
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nDamagePerKill;          // +0x840 str "damage_per_kill"
    int32_t m_nAttackDamage;           // +0x844 str "attack_damage"
    int32_t m_nMaxDamage;              // +0x848 str "max_damage"
    int32_t m_nOffensiveDamagePerKill; // +0x84c str "offensive_damage_per_kill"
    int32_t m_nDefensiveHealEachKill;  // +0x850 str "defensive_heal_each_kill"
    int32_t m_nSupportKillThreshold;   // +0x854 str "support_kill_threshold"
    int32_t m_nSupportBonusAspd;       // +0x858 str "support_bonus_aspd"
};
static_assert(offsetof(CDAC_Modifier_StonehallPike, m_nSupportBonusAspd) == 0x858, "+0x858");

// server.dll:0x28e820 (298 B)
CModifierFunctionResult CDAC_Modifier_StonehallPike::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && HasSupportGem() && GetModifierParent(this)->m_flTotalKills >= m_nSupportKillThreshold)
        return (float)m_nSupportBonusAspd;
    return 0.0f;
}
