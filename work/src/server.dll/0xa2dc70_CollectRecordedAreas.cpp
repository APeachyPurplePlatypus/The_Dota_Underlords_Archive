// src: disasm server.dll:0xa2dc70 (692 B; sole caller server.dll:0xa30730 @ 0xa308fa).
// src: guess - function name CollectRecordedAreas and member m_vecDebugAreas (+0x80) inferred from CPathCostRecorder usage.
#include "source2/server_path_cost_recorder.h"

void CollectRecordedAreas() {
    CPathCostRecorder* pRecorder = g_pPathCostRecorder;
    for (const PathCostRecord_t& rec : pRecorder->m_vecRejectedAreas) {
        if (rec.m_pArea && pRecorder->m_vecDebugAreas.Find(rec.m_pArea) == -1) {
            int nIdx = pRecorder->m_vecDebugAreas.AddToTail();
            pRecorder->m_vecDebugAreas[nIdx] = rec.m_pArea;
        }
    }
    for (const PathCostRecord_t& rec : pRecorder->m_vecAreaCosts) {
        if (pRecorder->m_vecDebugAreas.Count() < 1000 && rec.m_pArea && pRecorder->m_vecDebugAreas.Find(rec.m_pArea) == -1) {
            pRecorder->m_vecDebugAreas.AddToTail(rec.m_pArea);
        }
    }
}
