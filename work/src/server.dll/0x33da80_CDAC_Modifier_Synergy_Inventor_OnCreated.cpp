// src: RTTI CDAC_Modifier_Synergy_Inventor, server.dll 0x33da80
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Synergy_Inventor : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamageHpPct;
    CUtlVector<float> m_vecMinDelay;
    CUtlVector<float> m_vecMaxDelay;
};

// src: guess - OnCreated (CDAC_Modifier slot 68), str "synergy_keyword" and per-level keys.
void CDAC_Modifier_Synergy_Inventor::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);

    LoadKV3IntVector(m_vecDamageHpPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x9b977a87, "damage_hp_pct"));
    LoadKV3FloatVector(m_vecMinDelay, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x5c92d2a0, "min_delay"));
    LoadKV3FloatVector(m_vecMaxDelay, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xb9b5c6d4, "max_delay"));
}
