// src: RTTI CDAC_Modifier_Spiderling_Passive (CDAC_Modifier vtable slot 69, +0x228); str "miss_chance", "miss_chance_duration".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228); guess: name (Dota CDOTA_Buff OnCreated/OnRefresh order)

    int32_t m_nMissChance;        // +0x840 ("miss_chance")
    float m_flMissChanceDuration; // +0x844 ("miss_chance_duration")
};
static_assert(offsetof(CDAC_Modifier_Spiderling_Passive, m_flMissChanceDuration) == 0x844, "m_flMissChanceDuration");

void CDAC_Modifier_Spiderling_Passive::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nMissChance = pKV->GetInt("miss_chance", 0);
    m_flMissChanceDuration = pKV->GetFloat("miss_chance_duration", 0.0f);
}
