// src: RTTI .?AVCPathCostRecorder@@; disasm server.dll:0xa2dab0 (446 B, 4 chunks; sole caller server.dll:0xa30730 @ 0xa308a2).
// src: guess - method name StartRecording and fields +0x18..+0x4c inferred from initialization sequence.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_path_cost_recorder.h"

// disasm 0xa2dab0: implicit this (rcx) is unused; body initializes via global g_pPathCostRecorder (0x12bdf98)
void CPathCostRecorder::StartRecording(IPathCost* pPathCost, CBaseEntity* pEntity, CNavArea* pStartArea, const Vector& vecStart, CNavArea* pGoalArea, const Vector& vecGoal) {
    CPathCostRecorder* pRec = g_pPathCostRecorder;
    pRec->m_pPathCost = pPathCost;
    SetHandlePartsFromEntity(pRec->m_hEntity, pEntity);
    pRec->m_pStartArea = pStartArea;
    pRec->m_vecStart = vecStart;
    pRec->m_pGoalArea = pGoalArea;
    pRec->m_vecGoal = vecGoal;
    pRec->m_vecRejectedAreas.SetCountNonDestructively(0);
    pRec->m_vecAreaCosts.SetCountNonDestructively(0);
    pRec->m_vecDebugAreas.SetCountNonDestructively(0);
}
