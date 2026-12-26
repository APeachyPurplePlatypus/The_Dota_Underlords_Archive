// src: RTTI (.?AVCNavShortestPathCost@@, .?AVCNavArea@@ in server.dll).
// Reconstructed Source 2 server nav shortest-path height cost leaf (1 function, 37 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w30_nav_path_cost.h"

// server.dll:0x9de620 (37 B, exact-refs)
float CNavShortestPathCostOps::ComputeCost(void* pUnused, const CNavAreaCenterView* pArea, const CNavAreaCenterView* pFromArea) const {
    (void)pUnused;
    return pArea->GetCenter().z - pFromArea->GetCenter().z;
}
