// src: RTTI CDAC_Modifier_HoodOfDefianceDebuffAura (base CDAC_Modifier; vtable slot 50 = GetAuraRadius);
//      str "offensive_aura_aoe", "offensive_magicres_debuff" (OnCreated server.dll:0x26fbd0)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_HoodOfDefianceDebuffAura : public CDAC_Modifier {
public:
    int GetAuraRadius() override; // vtable slot 50 (+0x190)

    int32_t m_nOffensiveMagicresDebuff; // +0x840 ("offensive_magicres_debuff")
    int32_t m_nOffensiveAuraAoe;        // +0x844 ("offensive_aura_aoe")
};
static_assert(offsetof(CDAC_Modifier_HoodOfDefianceDebuffAura, m_nOffensiveAuraAoe) == 0x844, "m_nOffensiveAuraAoe");

// ---- server.dll:0x26fb30 (148 B) ----
// The aura is off while the parent's passives are disabled or the item has no offensive gem.
int CDAC_Modifier_HoodOfDefianceDebuffAura::GetAuraRadius()
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasOffensiveGem())
        return -1;
    return m_nOffensiveAuraAoe;
}
