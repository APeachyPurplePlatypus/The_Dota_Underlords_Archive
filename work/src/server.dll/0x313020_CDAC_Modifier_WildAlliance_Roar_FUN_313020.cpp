// src: RTTI CDAC_Modifier_WildAlliance_Roar (callers: OnCreated server.dll:0x312f20 and Refresh 0x312f80 tail-jump
//      here, the handler 0x313250 calls it); str "modifier_wild_alliance_roar_buff", "attack_speed", "duration"
// FUN_313020: gives the parent the roar buff built from the values the modifier stores. The name is the one the
// recorded caller work/src/server.dll/0x311b60_CDAC_Modifier_WildAlliance_Refresh.cpp declares.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_WildAlliance_Roar : public CDAC_Modifier {
public:
    void FUN_313020();

    int32_t m_nAttackSpeed;  // +0x840 str "attack_speed"
    float m_flBuffDuration;  // +0x844 str "buff_duration"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Roar, m_flBuffDuration) == 0x844, "m_flBuffDuration");

// server.dll:0x313020 (548 B)
void CDAC_Modifier_WildAlliance_Roar::FUN_313020()
{
    KeyValues kv("modifier_wild_alliance_roar_buff");
    kv.SetInt("attack_speed", m_nAttackSpeed);
    kv.SetFloat("duration", m_flBuffDuration);
    LookupModifierParent(this)->AddNewModifier(LookupModifierCaster(this), LookupModifierAbility(this), "modifier_wild_alliance_roar_buff", &kv, false);
}
