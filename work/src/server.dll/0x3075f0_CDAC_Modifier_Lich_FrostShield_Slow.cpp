// src: RTTI CDAC_Modifier_Lich_FrostShield_Slow (CDAC_Modifier vtable slot 67, +0x218); fields from OnCreated
//      (slot 68, server.dll:0x3074d0): str "tick_interval" +0x840 (also written to m_flThinkInterval),
//      "move_slow_pct" +0x844, "attack_slow" +0x848, "damage_per_second" +0x84c.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Modifier_Lich_FrostShield_Slow (server.dll:0x3075f0, 334 B) ----
class CDAC_Modifier_Lich_FrostShield_Slow : public CDAC_Modifier {
public:
    void FUN_3075f0(); // vtable slot 67 (+0x218), runs every m_flThinkInterval = tick_interval

    float m_flTickInterval;     // +0x840 ("tick_interval")
    int32_t m_nMoveSlowPct;     // +0x844 ("move_slow_pct")
    int32_t m_nAttackSlow;      // +0x848 ("attack_slow")
    int32_t m_nDamagePerSecond; // +0x84c ("damage_per_second")
};
static_assert(offsetof(CDAC_Modifier_Lich_FrostShield_Slow, m_nDamagePerSecond) == 0x84c, "m_nDamagePerSecond");

// Damage tick: the caster deals damage per second scaled to one tick to the parent unit.
void CDAC_Modifier_Lich_FrostShield_Slow::FUN_3075f0()
{
    FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbility(this), m_nDamagePerSecond * m_flTickInterval, 2, 0, 0);
}
