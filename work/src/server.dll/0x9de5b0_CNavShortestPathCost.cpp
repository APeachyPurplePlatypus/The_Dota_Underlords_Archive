// src: RTTI (.?AVCNavShortestPathCost@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9de5b0, 0x9de7a0 via work/include/source2/server_nav_shortest_path.h);
//      reads navlib_volumes.h read-only.
// Reconstructed Source 2 server CNavShortestPathCost engine methods (2 RVAs / 142 B):
//   IsTraversable (0x9de5b0, 86 B), ComputeLadderCost (0x9de7a0, 56 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_shortest_path.h"

// server.dll:0x9de5b0 (86 B)
bool CNavShortestPathCost::IsTraversable(CNavArea* pFromArea, CNavArea* pArea) {
    float flDeltaZ = Server_NavAreaComputeDeltaZ(pArea, pFromArea);
    return ComputeAreaCostImpl(pFromArea, pArea, 1.0f, flDeltaZ) >= 0.0f;
}

// server.dll:0x9de7a0 (56 B)
void CNavShortestPathCost::ComputeLadderCost(NavCostResult* pOut, CNavArea* pArea, CNavLadder* pLadder, const Vector* pPos) {
    pOut->m_vecPoint.x = pPos->x;
    pOut->m_vecPoint.y = pPos->y;
    pOut->m_vecPoint.z = pPos->z;
    pOut->m_flCost = ComputeLadderCostImpl(pPos, pLadder, pArea);
}
