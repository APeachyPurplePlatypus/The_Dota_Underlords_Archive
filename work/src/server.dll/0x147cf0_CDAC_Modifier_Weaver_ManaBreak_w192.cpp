// src: RTTI CDAC_Modifier_Weaver_ManaBreak (CDAC_Modifier vtable slot 69, +0x228); str "damage_per_burn", "mana_per_hit".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

class CDAC_Modifier_Weaver_ManaBreak : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    float m_flDamagePerBurn; // +0x840 ("damage_per_burn")
    int32_t m_nManaPerHit;   // +0x844 ("mana_per_hit")
};
static_assert(offsetof(CDAC_Modifier_Weaver_ManaBreak, m_nManaPerHit) == 0x844, "m_nManaPerHit");

void CDAC_Modifier_Weaver_ManaBreak::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_flDamagePerBurn = pKV->GetFloat("damage_per_burn", 0.0f);
    m_nManaPerHit = pKV->GetInt("mana_per_hit", 0);
}
