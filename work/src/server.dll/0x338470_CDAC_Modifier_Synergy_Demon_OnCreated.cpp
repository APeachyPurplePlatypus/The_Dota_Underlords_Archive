// src: RTTI CDAC_Modifier_Synergy_Demon (vtable server.dll:0xddbc48 slot 68), server.dll:0x338470 (267 B),
//      str "synergy_keyword", "silence_duration", "bonus_pct_per_demon", "unit_id_to_prevent_silence".
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Synergy_Demon : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    int32_t m_nActiveDemonCount;                // +0x850 guess: name; updated in FUN_338ed0 (server.dll:0x338ef6)
    CUtlVector<int32_t> m_vecSilenceDuration;   // +0x858 str "silence_duration"
    CUtlVector<int32_t> m_vecBonusPctPerDemon;  // +0x870 str "bonus_pct_per_demon"
    CUtlVector<int32_t> m_vecPreventSilenceID;  // +0x888 str "unit_id_to_prevent_silence"
};

static_assert(offsetof(CDAC_Modifier_Synergy_Demon, m_vecSilenceDuration) == 0x858, "m_vecSilenceDuration");
static_assert(offsetof(CDAC_Modifier_Synergy_Demon, m_vecBonusPctPerDemon) == 0x870, "m_vecBonusPctPerDemon");
static_assert(offsetof(CDAC_Modifier_Synergy_Demon, m_vecPreventSilenceID) == 0x888, "m_vecPreventSilenceID");

// src: RTTI CDAC_Modifier_Synergy_Demon slot 68
void CDAC_Modifier_Synergy_Demon::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);

    LoadKV3IntVector(m_vecSilenceDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x1d2b105f, "silence_duration"));
    LoadKV3IntVector(m_vecBonusPctPerDemon, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x20cb5696, "bonus_pct_per_demon"));
    LoadKV3IntVector(m_vecPreventSilenceID, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd8d97895, "unit_id_to_prevent_silence"));
}
