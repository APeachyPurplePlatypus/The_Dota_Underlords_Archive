// src: RTTI CDAC_Modifier_PhantomAssassin_CoupdeGrace (CDAC_Modifier vtable slot 69, +0x228); str "crit_bonus", "crit_chance".
// Slot 69 re-reads the modifier's KeyValues (slot 68 OnCreated reads the same keys).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

class CDAC_Modifier_PhantomAssassin_CoupdeGrace : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nCritBonus;  // +0x840 ("crit_bonus")
    int32_t m_nCritChance; // +0x844 ("crit_chance")
};
static_assert(offsetof(CDAC_Modifier_PhantomAssassin_CoupdeGrace, m_nCritChance) == 0x844, "m_nCritChance");

void CDAC_Modifier_PhantomAssassin_CoupdeGrace::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nCritBonus = pKV->GetInt("crit_bonus", 0);
    m_nCritChance = pKV->GetInt("crit_chance", 0);
}
