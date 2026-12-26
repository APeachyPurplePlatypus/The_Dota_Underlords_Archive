// src: RTTI CDAC_Modifier_Synergy_Goblin, server.dll vtable 0xdca768 slot 68.
#include "include/dac_unit_search.h"
#include "include/i2_dac_modifier_synergy.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/keyvalues.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;
    void UpdateParticle(); // src: guess - 0x3352b0 replaces the particle based on m_bDisadvantage

    CUtlVector<int32_t> m_vecArmorBonus;
    CUtlVector<int32_t> m_vecArmorBonusDisadvantage;
    CUtlVector<int32_t> m_vecHpRegen;
    CUtlVector<int32_t> m_vecHpRegenDisadvantage;
    bool m_bDisadvantage;
};
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_bDisadvantage) == 0x8b0, "disadvantage");

// src: guess - check whether the parent is outnumbered and load per-level bonuses.
void CDAC_Modifier_Synergy_Goblin::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);

    const int team = GetModifierParent(this)->m_iTeamNum;
    int advantage = 0;
    {
        CUtlVector<CDAC_NPC*> units;
        units = g_DACActiveNPCs;
        for (CDAC_NPC* unit : units) {
            if (unit->IsAlive()) {
                if (unit->m_iTeamNum == team)
                    ++advantage;
                else
                    --advantage;
            }
        }
    }
    m_bDisadvantage = advantage < 0;
    UpdateParticle();

    LoadKV3IntVector(m_vecArmorBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8c9361eau, "armor_bonus"));
    LoadKV3IntVector(m_vecArmorBonusDisadvantage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xcf529cefu, "armor_bonus_disadvantage"));
    LoadKV3IntVector(m_vecHpRegen, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x6aacc5f4u, "hp_regen"));
    LoadKV3IntVector(m_vecHpRegenDisadvantage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x1c58c7ffu, "hp_regen_disadvantage"));
}
