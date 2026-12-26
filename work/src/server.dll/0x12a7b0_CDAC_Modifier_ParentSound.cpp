// src: RTTI CDAC_Modifier_ShadowShaman_Voodoo (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "movespeed", "Hero_ShadowShaman.Hex.Target".
// Modifier hooks that read their KeyValues and play a sound on the parent unit through CDACGameRules (FUN_1b4380).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Modifier_ShadowShaman_Voodoo (server.dll:0x12a7b0, 166 B) ----
class CDAC_Modifier_ShadowShaman_Voodoo : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    int32_t m_nMoveSpeed; // +0x840 ("movespeed")
};
static_assert(offsetof(CDAC_Modifier_ShadowShaman_Voodoo, m_nMoveSpeed) == 0x840, "m_nMoveSpeed");

void CDAC_Modifier_ShadowShaman_Voodoo::OnCreated(KeyValues* pKV)
{
    m_nMoveSpeed = pKV->GetInt("movespeed", 0);
    DACGameRules()->FUN_1b4380(GetModifierParent(this), true, "Hero_ShadowShaman.Hex.Target", nullptr, false);
}
