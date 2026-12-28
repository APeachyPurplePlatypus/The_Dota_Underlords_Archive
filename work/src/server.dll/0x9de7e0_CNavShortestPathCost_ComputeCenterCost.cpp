#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
// src: RTTI (.?AVCNavShortestPathCost@@ in server.dll:0x9de7e0, 81 B, vtable slot 6);
//      reads work/include/source2/server_nav_shortest_path.h and navlib_volumes.h read-only.
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_nav_shortest_path.h"

// server.dll:0x9de7e0 (81 B, slot 6)
void CNavShortestPathCost::ComputeCenterCost(NavCostResult* pOut, CNavArea* pFromArea, CNavArea* pArea, const Vector* pPos) {
    pOut->m_vecPoint = pArea->GetCenter();
    pOut->m_flCost = ComputeCenterCostImpl(pPos, pArea, pFromArea);
}
