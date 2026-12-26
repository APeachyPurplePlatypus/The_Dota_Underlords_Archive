// src: RTTI CDAC_Modifier_StonehallPike (base CDAC_Modifier; vtable server.dll:0xd9fb98);
//      str "damage_per_kill", "attack_damage", "max_damage", "offensive_damage_per_kill", "defensive_heal_each_kill",
//      "support_kill_threshold", "support_bonus_aspd" (OnCreated server.dll:0x28e950, OnRefresh server.dll:0x28ea20);
//      schema CDAC_NPC::m_flTotalKills (+0x854)
// Same class as work/src/server.dll/0x28e820_CDAC_Modifier_StonehallPike.cpp (its attack-speed handler).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_StonehallPike : public CDAC_Modifier {
public:
    int32_t m_nDamagePerKill;          // +0x840 str "damage_per_kill"
    int32_t m_nAttackDamage;           // +0x844 str "attack_damage"
    int32_t m_nMaxDamage;              // +0x848 str "max_damage"
    int32_t m_nOffensiveDamagePerKill; // +0x84c str "offensive_damage_per_kill"
    int32_t m_nDefensiveHealEachKill;  // +0x850 str "defensive_heal_each_kill"
    int32_t m_nSupportKillThreshold;   // +0x854 str "support_kill_threshold"
    int32_t m_nSupportBonusAspd;       // +0x858 str "support_bonus_aspd"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_StonehallPike, m_nSupportBonusAspd) == 0x858, "m_nSupportBonusAspd");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_28eae0
CModifierFunctionResult CDAC_Modifier_StonehallPike::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return (float)(m_nOffensiveDamagePerKill + m_nDamagePerKill) * GetModifierParent(this)->m_flTotalKills;
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    CDAC_NPC* pParent = GetModifierParent(this);
    return fpmin((float)m_nMaxDamage,
                 (float)m_nAttackDamage + pGameMode->GetKillMultiplier() * ((float)m_nDamagePerKill * pParent->m_flTotalKills));
}
