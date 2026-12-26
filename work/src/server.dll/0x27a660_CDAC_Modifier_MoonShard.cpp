// src: RTTI CDAC_Modifier_MoonShard (vtable server.dll:0xd8df48; OnCreated slot 68 = 0x27a520)
// src: str "attack_speed", "offensive_attack_speed", "defensive_evade_frequency", "support_attack_speed", "support_attack_damage_reduction" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_MoonShard : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT; registered at +0x1b8 by FUN_27aa50
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED; registered at +0x568 by FUN_27aa50
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);

    int32_t m_nAttackSpeed;                  // +0x840 str "attack_speed"
    int32_t m_nOffensiveAttackSpeed;         // +0x844 str "offensive_attack_speed"
    int32_t m_nDefensiveEvadeFrequency;      // +0x848 str "defensive_evade_frequency"
    int32_t m_nSupportAttackSpeed;           // +0x84c str "support_attack_speed"
    int32_t m_nSupportAttackDamageReduction; // +0x850 str "support_attack_damage_reduction"
    int32_t m_nAttacksLanded;                // +0x854 guess: counted by OnAttackLanded in defensive mode; the EVASION handler 0x27a740 compares it with m_nDefensiveEvadeFrequency and resets it
};
static_assert(offsetof(CDAC_Modifier_MoonShard, m_nAttacksLanded) == 0x854, "+0x854");

// server.dll:0x27a660 (224 B, 3 chunks)
CModifierFunctionResult CDAC_Modifier_MoonShard::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int32_t nAttackSpeed = m_nAttackSpeed;
    if (HasOffensiveGem())
        nAttackSpeed += m_nOffensiveAttackSpeed;
    if (HasSupportGem())
        nAttackSpeed += m_nSupportAttackSpeed;
    return nAttackSpeed;
}

// server.dll:0x27a900 (329 B)
CModifierFunctionResult CDAC_Modifier_MoonShard::OnAttackLanded(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && GetModifierParent(this) == ToDACNPC(EntityFromHandle(params.hattacker)) && HasDefensiveGem())
        ++m_nAttacksLanded;
    return 0.0f;
}
