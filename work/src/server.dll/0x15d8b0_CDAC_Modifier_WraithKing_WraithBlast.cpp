// src: RTTI CDAC_Modifier_WraithKing_WraithBlast (CDAC_Modifier vtable slot 67, +0x218; the same body is slot 67 of
//      CDAC_Modifier_CrystalMaiden_Frostbite); fields from OnCreated (slot 68, server.dll:0x302c70):
//      str "damage" +0x840, "tick_interval" +0x844 (also written to m_flThinkInterval).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Modifier_WraithKing_WraithBlast (server.dll:0x15d8b0, 334 B) ----
class CDAC_Modifier_WraithKing_WraithBlast : public CDAC_Modifier {
public:
    void FUN_15d8b0(); // vtable slot 67 (+0x218), runs every m_flThinkInterval = tick_interval

    int32_t m_nDamage;       // +0x840 ("damage")
    float m_flTickInterval;  // +0x844 ("tick_interval")
};
static_assert(offsetof(CDAC_Modifier_WraithKing_WraithBlast, m_flTickInterval) == 0x844, "m_flTickInterval");

// Damage tick: the caster deals damage per second scaled to one tick to the parent unit.
void CDAC_Modifier_WraithKing_WraithBlast::FUN_15d8b0()
{
    FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbility(this), m_nDamage * m_flTickInterval, 2, 0, 0);
}
