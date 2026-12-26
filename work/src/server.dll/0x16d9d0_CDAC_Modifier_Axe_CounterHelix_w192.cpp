// src: RTTI CDAC_Modifier_Axe_CounterHelix (CDAC_Modifier vtable slots 68 OnCreated(KeyValues*), 69 +0x228);
//      str "spin_chance", "spin_damage".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

class CDAC_Modifier_Axe_CounterHelix : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nSpinChance; // +0x840 ("spin_chance")
    int32_t m_nSpinDamage; // +0x844 ("spin_damage")
};
static_assert(offsetof(CDAC_Modifier_Axe_CounterHelix, m_nSpinDamage) == 0x844, "m_nSpinDamage");

// ---- server.dll:0x16d9d0 (75 B) ----
void CDAC_Modifier_Axe_CounterHelix::OnCreated(KeyValues* pKV)
{
    m_nSpinChance = pKV->GetInt("spin_chance", 0);
    m_nSpinDamage = pKV->GetInt("spin_damage", 0);
}

// ---- server.dll:0x16da20 (80 B) ----
void CDAC_Modifier_Axe_CounterHelix::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nSpinChance = pKV->GetInt("spin_chance", 0);
    m_nSpinDamage = pKV->GetInt("spin_damage", 0);
}
