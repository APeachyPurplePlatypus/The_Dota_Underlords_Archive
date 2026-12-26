// src: guess - appends active/dead unit speech criteria ("hasFriendly_%s" / "hasEnemy_%s",
//      "friendlyUnitsAlive" / "friendlyUnitsDead" / "enemyUnitsAlive" / "enemyUnitsDead")
//      to a CResponseCriteriaSet;
//      globals g_DACActiveNPCs (0x1274078), g_pDACGameRules (0x12b5fc0), g_pDACGameManager (0x1253d90);
//      callees 0x0c3650 (CUtlVector<CDAC_NPC*>::InsertMultipleBefore), 0x0a2a90 (CFmtStr::CFmtStr),
//      0xbd4600 (CResponseCriteriaSet::AppendCriteria string), 0xbd4660 (CResponseCriteriaSet::AppendCriteria int).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_unit_search.h"
#include "include/gm1_dac_unit_def.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/response_criteria_set.h"
#include "source2/tier1/fmtstr.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920 (CDAC_NPC* vector manipulator)
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_SpeechCriteriaBuilder {
public:
    void AppendUnitCriteria(CResponseCriteriaSet& criteria, int nTeam);
};

// server.dll:0x332c70 (606 B, 1 chunk)
// src: guess - appends per-unit alive flags and friendly/enemy alive/dead counts to criteria
void CDAC_SpeechCriteriaBuilder::AppendUnitCriteria(CResponseCriteriaSet& criteria, int nTeam)
{
    int nFriendlyUnitsAlive = 0;
    int nEnemyUnitsAlive = 0;
    int nFriendlyUnitsDead = 0;
    int nEnemyUnitsDead = 0;

    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            bool bFriendly = (pUnit->m_iTeamNum == nTeam);
            if (pUnit->IsAlive()) {
                const DACUnitDef* pUnitDef = GetUnitDef(pUnit);
                criteria.AppendCriteria(
                    CFmtStr(bFriendly ? "hasFriendly_%s" : "hasEnemy_%s", pUnitDef->m_strName.Get()),
                    "1");
                ++(bFriendly ? nFriendlyUnitsAlive : nEnemyUnitsAlive);
            } else {
                ++(bFriendly ? nFriendlyUnitsDead : nEnemyUnitsDead);
            }
        }
    }

    criteria.AppendCriteria("friendlyUnitsAlive", nFriendlyUnitsAlive);
    criteria.AppendCriteria("friendlyUnitsDead", nFriendlyUnitsDead);
    criteria.AppendCriteria("enemyUnitsAlive", nEnemyUnitsAlive);
    criteria.AppendCriteria("enemyUnitsDead", nEnemyUnitsDead);
}
