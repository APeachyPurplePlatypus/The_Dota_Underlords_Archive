// src: RTTI CDAC_Modifier_Synergy_Primordial (vtable slot 68), server.dll:0x33c220 (267 B),
//      str "synergy_keyword", "amount", "rank", "unitID".
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Synergy_Primordial : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecAmount; // +0x850 str "amount"
    CUtlVector<int32_t> m_vecRank;   // +0x868 str "rank"
    CUtlVector<int32_t> m_vecUnitID; // +0x880 str "unitID"
};

// src: RTTI CDAC_Modifier_Synergy_Primordial slot 68, str "synergy_keyword", "amount", "rank", "unitID"
void CDAC_Modifier_Synergy_Primordial::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);

    LoadKV3IntVector(m_vecAmount, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xf36f6a58, "amount"));
    LoadKV3IntVector(m_vecRank, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x67ecc54c, "rank"));
    LoadKV3IntVector(m_vecUnitID, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xc3c1cc80, "unitID"));
}
