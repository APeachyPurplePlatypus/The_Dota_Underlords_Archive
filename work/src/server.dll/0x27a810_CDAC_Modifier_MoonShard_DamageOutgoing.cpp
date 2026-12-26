// src: RTTI CDAC_Modifier_MoonShard (base CDAC_Modifier; vtable server.dll:0xd8df48);
//      str "attack_speed", "offensive_attack_speed", "defensive_evade_frequency", "support_attack_speed",
//      "support_attack_damage_reduction" (OnCreated FUN_27a520, OnRefresh FUN_27a5c0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x27aa50); class members as in
// work/src/server.dll/0x27a740_CDAC_Modifier_MoonShard.cpp.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_MoonShard : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed;                 // +0x840 str "attack_speed"
    int32_t m_nOffensiveAttackSpeed;        // +0x844 str "offensive_attack_speed"
    int32_t m_nDefensiveEvadeFrequency;     // +0x848 str "defensive_evade_frequency"
    int32_t m_nSupportAttackSpeed;          // +0x84c str "support_attack_speed"
    int32_t m_nSupportAttackDamageReduction; // +0x850 str "support_attack_damage_reduction"
    int32_t m_nEvadeCounter;                // +0x854 guess: reset to 0 when the guaranteed evade fires; compared with defensive_evade_frequency
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_MoonShard, m_nEvadeCounter) == 0x854, "m_nEvadeCounter");

// src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE (+0x1d8); registered by FUN_27aa50
// server.dll:0x27a810 (231 B)
CModifierFunctionResult CDAC_Modifier_MoonShard::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasSupportGem())
        return (float)-m_nSupportAttackDamageReduction;
    return 0.0f;
}
