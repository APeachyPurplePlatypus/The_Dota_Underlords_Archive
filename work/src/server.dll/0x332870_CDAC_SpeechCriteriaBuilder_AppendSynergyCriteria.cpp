// src: guess - appends active synergy speech criteria ("hasFriendlySynergy_%s" / "hasEnemySynergy_%s")
//      for a team's synergies to a CResponseCriteriaSet;
//      globals g_pDACGameManager (0x1253d90), g_DACActiveNPCs (0x1274078);
//      callees 0x0c3150 (CUtlVector<int32_t>::InsertMultipleBefore), 0x0c3650 (CUtlVector<CDAC_NPC*>::InsertMultipleBefore),
//      0x2be1a0 (CDAC_NPC::GetKeywords), 0x0a2a90 (CFmtStr::CFmtStr), 0xbd4660 (CResponseCriteriaSet::AppendCriteria).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_unit_search.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/response_criteria_set.h"
#include "source2/tier1/fmtstr.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920 (CDAC_NPC*) and int32_t vector manipulator
template class CSchemaUtlVectorManipulator<CUtlVector<int32_t>, int32_t>;
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_SpeechCriteriaBuilder {
public:
    void AppendSynergyCriteria(CResponseCriteriaSet& criteria, const CUtlVector<DACTeamKeywordState_t>& vecSynergies,
                               bool bFriendly, int nTeam);
};

// server.dll:0x332870 (1,022 B, 4 chunks)
// src: guess - appends "hasFriendlySynergy_<name>" / "hasEnemySynergy_<name>" criteria for active synergies
void CDAC_SpeechCriteriaBuilder::AppendSynergyCriteria(CResponseCriteriaSet& criteria,
                                                       const CUtlVector<DACTeamKeywordState_t>& vecSynergies,
                                                       bool bFriendly, int nTeam)
{
    const char* pszSide = bFriendly ? "Friendly" : "Enemy";
    for (DACTeamKeywordState_t synergy : vecSynergies) {
        const DAC_SynergyData_t* pSynergy = g_pDACGameManager->FindSynergyDefinition(synergy.m_eKeyword);
        if (!pSynergy)
            continue;

        if (synergy.m_nLevel <= 0)
            continue;

        bool bShouldAppend = (nTeam == -1);
        if (!bShouldAppend) {
            CUtlVector<CDAC_NPC*> vecUnits;
            vecUnits = g_DACActiveNPCs;
            for (CDAC_NPC* pUnit : vecUnits) {
                if (pUnit->IsAlive() && pUnit->m_iTeamNum == nTeam) {
                    if (pUnit->GetKeywords().HasElement(static_cast<EUnitKeyword>(pSynergy->m_nSynergyID))) {
                        bShouldAppend = true;
                        break;
                    }
                }
            }
        }

        if (bShouldAppend) {
            criteria.AppendCriteria(
                CFmtStr("has%sSynergy_%s", pszSide, pSynergy->m_strKeywordName.Get()),
                synergy.m_nLevel);
        }
    }
}
