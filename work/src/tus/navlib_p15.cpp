// src: server.dll:0xba7b90 (CNavMeshAreaDestroy::DestroyArea, CNavMesh vtable slot 4 +0x20, 239 B, 5ch)
//      server.dll:0xbb0410 (CNavVolumeVector::Rebuild, CNavVolumeVector/CNavVolumeAll vtable slot 2 +0x10, 256 B, 5ch)
// Reconstructed Source 2 server navlib Phase 15 multi-chunk TU.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_p15.h"

// src: server.dll:0xba7b90 (239 B, 5ch)
void CNavMeshAreaDestroy::DestroyArea(CNavAreaDestroyOps* pArea) {
    if (!pArea) {
        return;
    }
    if (static_cast<uint8_t>(pArea->m_nAreaState84 >> 9) & 1) {
        return;
    }
    if (!g_bSuppressNavAreaUpdateBlocked) {
        pArea->UpdateBlocked();
    }
    CNavAreaMeshOps* pLocal = pArea;
    OnAreasUpdated(1, &pLocal);
    int nIdx = static_cast<int>(pArea->m_nBlockFlags);
    if (nIdx != -1) {
        FastRemoveAreaEntry(nIdx);
        if (nIdx < m_areas.Count()) {
            CNavAreaMeshOps* pMoved = static_cast<CNavAreaMeshOps*>(m_areas[nIdx]);
            int nOldIdx = static_cast<int>(pMoved->m_nBlockFlags);
            pMoved->SetMeshAndIndex(this, nIdx);
            if (m_pMeshListener) {
                static_cast<INavMeshAreaListener*>(m_pMeshListener)->OnAreaIndexMoved(nOldIdx, nIdx);
            }
        }
        pArea->SetMeshAndIndex(this, -1);
    }
    pArea->Destroy(1);
}

// src: server.dll:0xbb0410 (256 B, 5ch)
void CNavVolumeVector::Rebuild() {
    int nDelta = -m_FilteredAreas.m_Size;
    if (nDelta > 0) {
        if (m_FilteredAreas.m_Memory.NumAllocated() < 0) {
            m_FilteredAreas.m_Memory.Grow(-m_FilteredAreas.m_Memory.NumAllocated());
        }
        m_FilteredAreas.m_Size = 0;
        m_bHasBeenPreFiltered = false;
        return;
    }
    if (nDelta < 0) {
        m_FilteredAreas.m_Size = 0;
    }
    m_bHasBeenPreFiltered = false;
}
