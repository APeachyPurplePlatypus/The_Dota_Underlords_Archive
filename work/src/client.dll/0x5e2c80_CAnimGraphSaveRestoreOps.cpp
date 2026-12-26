// src: RTTI (.?AVCAnimGraphSaveRestoreOps@@ in client.dll:0x5e2c80)
// Reconstructed CAnimGraphSaveRestoreOps::Restore.

#include "../../include/source2/client_anim_graph_save_restore_ops.h"

void CAnimGraphSaveRestoreOps::Restore(const CAnimGraphFieldSlot* pSlot, void* pRestore) {
    CAnimGraphSaveableInstance* pGraph = *pSlot->m_ppGraph;
    if (pGraph) {
        _InterlockedIncrement(&pGraph->m_nRefCount);
        pGraph->RestoreGraph(pRestore);
        IAnimGraphRefCounted* pRef = pGraph;
        if (_InterlockedExchangeAdd(&pRef->m_nRefCount, -1) == 1) {
            delete pRef;
        }
    }
}
