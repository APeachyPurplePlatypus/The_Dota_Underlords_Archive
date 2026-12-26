// src: RTTI .?AVCDAC_Modifier_Synergy_Goblin@@ (server.dll vtable 0xdca768, called by OnDeath/OnUnitSummoned 0x335670);
//      globals g_DACActiveNPCs (0x1274078), g_pEntityList (0x1298900), g_pDACGameRules (0x12b5fc0), g_pDACGameManager (0x1253d90);
//      callees 0x0c3650 (CUtlVector<CDAC_NPC*>::InsertMultipleBefore), 0x3352b0 (UpdateParticle).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_unit_search.h"
#include "include/i2_dac_modifier_synergy.h"
#include "include/gm1_dac_unit_def.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    void UpdateParticle();      // src: guess - server.dll:0x3352b0 replaces particle based on m_bDisadvantage
    void UpdateDisadvantage();  // src: guess - server.dll:0x3356e0 (486 B) recalculates outnumbered disadvantage

    CUtlVector<int32_t> m_vecArmorBonus;
    CUtlVector<int32_t> m_vecArmorBonusDisadvantage;
    CUtlVector<int32_t> m_vecHpRegen;
    CUtlVector<int32_t> m_vecHpRegenDisadvantage;
    bool m_bDisadvantage;
};
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_bDisadvantage) == 0x8b0, "m_bDisadvantage offset");

// server.dll:0x3356e0 (486 B)
// src: guess - count alive kill-count units per side and toggle m_bDisadvantage if outnumbered
void CDAC_Modifier_Synergy_Goblin::UpdateDisadvantage()
{
    const uint8_t nTeam = GetModifierParent(this)->m_iTeamNum;
    int nAdvantage = 0;
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (pUnit->IsAlive()) {
                const DACUnitDef* pUnitDef = GetUnitDef(pUnit);
                if (pUnitDef && pUnitDef->m_bIncreasesKillCounts && !pUnit->m_bIsPlaceableItem) {
                    if (pUnit->m_iTeamNum == nTeam)
                        ++nAdvantage;
                    else
                        --nAdvantage;
                }
            }
        }
    }

    if (nAdvantage < 0) {
        if (!m_bDisadvantage) {
            m_bDisadvantage = true;
            UpdateParticle();
        }
    } else if (m_bDisadvantage) {
        m_bDisadvantage = false;
        UpdateParticle();
    }
}
