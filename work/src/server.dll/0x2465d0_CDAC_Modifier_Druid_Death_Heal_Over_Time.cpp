// src: RTTI CDAC_Modifier_Druid_Death_Heal_Over_Time (server.dll:0x2465d0, 338 B); field from its OnCreated
//      (server.dll:0x2463c0): str "heal_tick" -> +0x840 (GetInt).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/dac_modifier_heal.h"
#include "include/w189_dac_modifier_calls.h"

class CDAC_Modifier_Druid_Death_Heal_Over_Time : public CDAC_Modifier {
public:
    void FUN_2465d0(); // interval think hook

    int32_t m_nHealTick; // +0x840 ("heal_tick")
};
static_assert(offsetof(CDAC_Modifier_Druid_Death_Heal_Over_Time, m_nHealTick) == 0x840, "m_nHealTick");

// Heal tick: the caster heals the parent unit by heal_tick.
void CDAC_Modifier_Druid_Death_Heal_Over_Time::FUN_2465d0()
{
    int nHeal = m_nHealTick;
    DAC_HealUnit(GetModifierParent(this), (float)nHeal, GetModifierAbility(this), false, true, GetModifierCaster(this));
}
