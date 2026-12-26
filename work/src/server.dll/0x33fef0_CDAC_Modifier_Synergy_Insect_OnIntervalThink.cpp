// src: RTTI CDAC_Modifier_Synergy_Insect (server.dll vtable 0xdcfa20, slot 67)
#include "include/dac_unit_search.h"
#include "include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920, as in dac_unit_search.cpp
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_Synergy_Insect : public CDAC_Modifier_Synergy {
public:
    void OnIntervalThink() override;
    CDAC_NPC* GetParent() const; // src: guess - 0x2a4660 resolves m_hParent to a DAC unit
    void SpawnInsects(int count); // src: guess - 0x3405c0

    // src: str - level keys in OnCreated (0x33fd00)
    CUtlVector<int32_t> m_vecInsectUnitId;
    CUtlVector<int32_t> m_vecAlternateInsectUnitId;
    CUtlVector<int32_t> m_vecNumInsects;
    CUtlVector<float> m_vecMissChance;
    CUtlVector<float> m_vecMissChanceDuration;
    CUtlVector<float> m_vecTickRate;
};

// src: guess - replenish up to a quarter of the insect allotment each tick.
void CDAC_Modifier_Synergy_Insect::OnIntervalThink()
{
    if (g_pDACGameRules->m_bSuppressZombieCleanup || g_pDACGameRules->m_bSuppressAttacks)
        return;

    int alive = 0;
    {
        CUtlVector<CDAC_NPC*> units;
        units = g_DACActiveNPCs;
        for (CDAC_NPC* unit : units) {
            if (unit->InSameTeam(GetParent()) &&
                unit->m_nUnitID == GetSynergyLevelValue(m_vecInsectUnitId, GetSynergyLevel()) &&
                unit->IsAlive())
                ++alive;
        }
    }

    int total = GetSynergyLevelValue(m_vecNumInsects, GetSynergyLevel());
    SpawnInsects(total / 4 < total - alive ? total / 4 : total - alive);
}

CDAC_NPC* CDAC_Modifier_Synergy_Insect::GetParent() const
{
    return GetModifierParent(this);
}
