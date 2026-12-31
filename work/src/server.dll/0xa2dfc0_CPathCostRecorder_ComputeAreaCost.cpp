// src: RTTI .?AVCPathCostRecorder@@ (vtable server.dll:0xfac668 slot 4). Names are guesses, see the header.
#include "source2/server_path_cost_recorder.h"

// server.dll:0xa2dfc0 (169 B). The shipped AddToTail call targets the out-of-line shared instantiation
// server.dll:0xa43bf0 (CUtlVector<UtlTripleQwordElem, CUtlMemory<UtlTripleQwordElem, int>>::AddToTail,
// explicitly instantiated in work/src/server.dll/0x0a0910_CUtlVector_AddToTail.cpp), not the inlined body.
// PathCostRecord_t is layout-identical to UtlTripleQwordElem (24 B: two pointers + a float cost).
struct UtlTripleQwordElem {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    uint64_t m_nThird;
};
static_assert(sizeof(UtlTripleQwordElem) == 24, "UtlTripleQwordElem size");
static_assert(sizeof(PathCostRecord_t) == sizeof(UtlTripleQwordElem), "PathCostRecord_t layout");

extern template int CUtlVector<UtlTripleQwordElem>::AddToTail(const UtlTripleQwordElem&);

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
    CUtlVector<UtlTripleQwordElem>& vecCosts = reinterpret_cast<CUtlVector<UtlTripleQwordElem>&>(m_vecAreaCosts);
    vecCosts.AddToTail(*reinterpret_cast<UtlTripleQwordElem*>(&record));
}
