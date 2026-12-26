// src: RTTI CDAC_Modifier_MoonShard (base CDAC_Modifier; vtable server.dll:0xd8df48);
//      str "attack_speed", "offensive_attack_speed", "defensive_evade_frequency", "support_attack_speed",
//      "support_attack_damage_reduction" (OnCreated FUN_27a520, OnRefresh FUN_27a5c0)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_MoonShard : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;                 // +0x840 str "attack_speed"
    int32_t m_nOffensiveAttackSpeed;        // +0x844 str "offensive_attack_speed"
    int32_t m_nDefensiveEvadeFrequency;     // +0x848 str "defensive_evade_frequency"
    int32_t m_nSupportAttackSpeed;          // +0x84c str "support_attack_speed"
    int32_t m_nSupportAttackDamageReduction; // +0x850 str "support_attack_damage_reduction"
    int32_t m_nEvadeCounter;                // +0x854 guess: reset to 0 when the guaranteed evade fires; compared with defensive_evade_frequency
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_MoonShard, m_nEvadeCounter) == 0x854, "m_nEvadeCounter");

// src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT (+0x260); registered by FUN_27aa50
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_MoonShard::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasDefensiveGem() || m_nEvadeCounter < m_nDefensiveEvadeFrequency)
        return 0.0f;
    m_nEvadeCounter = 0;
    return 100.0f;
}
