// src: RTTI CDAC_Modifier_ChainmailBuffAura (base CDAC_Modifier; vtable slot 50 = GetAuraRadius);
//      str "support_aoe_radius", "support_aoe_armor" (OnCreated server.dll:0x2361f0)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_ChainmailBuffAura : public CDAC_Modifier {
public:
    int GetAuraRadius() override; // vtable slot 50 (+0x190)

    int32_t m_nSupportAoeArmor;  // +0x840 ("support_aoe_armor")
    int32_t m_nSupportAoeRadius; // +0x844 ("support_aoe_radius")
};
static_assert(offsetof(CDAC_Modifier_ChainmailBuffAura, m_nSupportAoeRadius) == 0x844, "m_nSupportAoeRadius");

// ---- server.dll:0x236150 (148 B) ----
// The aura is off while the parent's passives are disabled or the item has no support gem.
int CDAC_Modifier_ChainmailBuffAura::GetAuraRadius()
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) || !HasSupportGem())
        return -1;
    return m_nSupportAoeRadius;
}
