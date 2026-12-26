// src: RTTI CDAC_Modifier_DoomBringer_Doom (CDAC_Modifier vtable slot 67, +0x218; slot 68 OnCreated server.dll:0x11b200
//      stores str "damage" at +0x840 and arms the think interval).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Modifier_DoomBringer_Doom (server.dll:0x11b300, 339 B) ----
class CDAC_Modifier_DoomBringer_Doom : public CDAC_Modifier {
public:
    void FUN_11b300(); // vtable slot 67 (+0x218), the hook OnCreated arms with m_flThinkInterval

    int32_t m_nDamage; // +0x840 ("damage")
};
static_assert(offsetof(CDAC_Modifier_DoomBringer_Doom, m_nDamage) == 0x840, "m_nDamage");

// Doom damage tick: the caster damages the parent unit.
void CDAC_Modifier_DoomBringer_Doom::FUN_11b300()
{
    float flDamage = (float)m_nDamage;
    FUN_2b65f0(GetModifierCaster(this), GetModifierParent(this), GetModifierAbility(this), flDamage, 4, 0, 0);
}
