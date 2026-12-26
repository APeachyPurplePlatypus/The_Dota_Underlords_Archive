// src: RTTI CDAC_Modifier_Synergy_Brutal, server.dll vtable 0xddb378
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Synergy_Brutal : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<float> m_vecDebuffDuration;
    CUtlVector<int32_t> m_vecDamageReduction;
    CUtlVector<int32_t> m_vecInitialDamage;
    bool m_bAttackInProgress;
};
static_assert(offsetof(CDAC_Modifier_Synergy_Brutal, m_bAttackInProgress) == 0x898, "attack state");

// src: guess - OnCreated (slot 68) loads per-level values and resets attack state.
void CDAC_Modifier_Synergy_Brutal::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3FloatVector(m_vecDebuffDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x81ca497fu, "debuff_duration"));
    LoadKV3IntVector(m_vecDamageReduction, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x105b6296u, "damage_reduction"));
    LoadKV3IntVector(m_vecInitialDamage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd28c0631u, "initial_damage"));
    m_bAttackInProgress = false;
}
