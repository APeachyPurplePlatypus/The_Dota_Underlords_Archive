// src: RTTI .?AVCPathCostRecorder@@ (vtable server.dll:0xfac668 slots 0 and 4). Names are guesses, see the header.
#include "source2/server_path_cost_recorder.h"

// server.dll:0xa2df30 (136 B)
bool CPathCostRecorder::IsAreaTraversable(CNavArea* pFromArea, CNavArea* pArea) {
    if (!m_pPathCost || !pArea) {
        return false;
    }
    bool bTraversable = m_pPathCost->IsAreaTraversable(pFromArea, pArea);
    if (!bTraversable) {
        PathCostRecord_t record;
        record.m_pArea = pArea;
        record.m_pFromArea = pFromArea;
        record.m_flCost = -1.0f;
        m_vecRejectedAreas.AddToTail(record);
    }
    return bTraversable;
}

// server.dll:0xa2dfc0 (169 B). Not matched yet: AddToTail is expanded here (shipped calls server.dll:0xa43bf0 in both slots).
void CPathCostRecorder::ComputeAreaCost(float* pCostOut, CNavArea* pArea, CNavArea* pFromArea, int nArg4, int nArg5, bool bArg6, void* pArg7) {
    if (m_pPathCost) {
        m_pPathCost->ComputeAreaCost(pCostOut, pArea, pFromArea, nArg4, nArg5, bArg6, pArg7);
    } else {
        *pCostOut = -1.0f;
    }
    PathCostRecord_t record;
    record.m_pArea = pArea;
    record.m_pFromArea = pFromArea;
    record.m_flCost = *pCostOut;
    m_vecAreaCosts.AddToTail(record);
}
