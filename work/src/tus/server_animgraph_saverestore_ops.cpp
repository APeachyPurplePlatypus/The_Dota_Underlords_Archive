// src: RTTI (.?AVCAnimGraphSaveRestoreOps@@ in server.dll:0x6eff40, 82 B, exact-refs).
// Reconstructed Source 2 Translation Unit: server CAnimGraphSaveRestoreOps::Save
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/server_animgraph_saverestore_ops.h"

namespace {

class CAnimGraphRefGuard {
public:
    CAnimGraphSaveableInstance* m_pObj;

    explicit CAnimGraphRefGuard(CAnimGraphSaveableInstance* p) : m_pObj(p) {
        if (m_pObj) {
            _InterlockedIncrement(&m_pObj->m_nRefCount);
        }
    }

    ~CAnimGraphRefGuard() {
        if (m_pObj) {
            IAnimGraphRefCounted* pRef = static_cast<IAnimGraphRefCounted*>(m_pObj);
            if (_InterlockedExchangeAdd(&pRef->m_nRefCount, -1) == 1) {
                delete pRef;
            }
        }
    }
};

} // namespace

void CAnimGraphSaveRestoreOpsServer::Save(const CAnimGraphFieldSlot* pSlot, void* pSave) { // src: server.dll:0x6eff40 (82 B)
    CAnimGraphSaveableInstance* pRaw = *pSlot->m_ppGraph;
    if (pRaw) {
        CAnimGraphRefGuard pGraph(pRaw);
        pGraph.m_pObj->RestoreGraph(pSave);
    }
}
