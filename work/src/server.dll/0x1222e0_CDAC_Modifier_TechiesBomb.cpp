// src: RTTI CDAC_Modifier_TechiesBomb (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "damage", "range", "Hero_Techies.RemoteMine.Plant".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Modifier_TechiesBomb (server.dll:0x1222e0, 199 B) ----
class CDAC_Modifier_TechiesBomb : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    int32_t m_nDamage; // +0x840 ("damage")
    int32_t m_nRange;  // +0x844 ("range")
};
static_assert(offsetof(CDAC_Modifier_TechiesBomb, m_nRange) == 0x844, "m_nRange");

void CDAC_Modifier_TechiesBomb::OnCreated(KeyValues* pKV)
{
    m_nDamage = pKV->GetInt("damage", 0);
    m_nRange = pKV->GetInt("range", 0);
    DACGameRules()->FUN_1b4380(GetModifierParent(this), true, "Hero_Techies.RemoteMine.Plant", nullptr, false);
}
