// Reconstructed Source 2 Translation Unit: server navlib batch area removal (Phase 16 Track B).
// src: server.dll:0xbaba90 (CNavMesh::OnAreasRemoved, 288 B, 3ch).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_p16.h"

namespace {

inline uint32_t HashNavAreaID(uint32_t a) {
    a = (a + 0x7ed55d16u) + (a << 12);
    a = (a ^ 0xc761c23cu) ^ (a >> 19);
    a = (a + 0x165667b1u) + (a << 5);
    a = (a + 0xd3a2646cu) ^ (a << 9);
    a = (a + 0xfd7046c5u) + (a << 3);
    a = (a ^ 0xb55a4f09u) ^ (a >> 16);
    return a;
}

} // namespace

void CNavMeshBatchRemove::OnAreasRemoved(int nCount, CNavArea** ppAreas) {
    SortNavAreaPtrs(ppAreas, ppAreas + nCount, nCount, 0);
    if (m_pPlaceProvider) {
        static_cast<INavPlaceProviderBatch*>(static_cast<void*>(m_pPlaceProvider))->OnAreasRemoved(nCount, ppAreas);
    }
    if (m_pMeshListener) {
        static_cast<INavMeshListenerBatch*>(m_pMeshListener)->OnAreasRemoved(nCount, ppAreas);
    }
    if (m_pNavEditor) {
        m_pNavEditor->ClearEditState();
    }
    if (!g_bSuppressNavAreaUpdateBlocked) {
        for (int i = 0; i < nCount; ++i) {
            CNavArea* pArea = ppAreas[i];
            if (pArea && pArea->m_nBlockFlags != 0xffffffffu) {
                NavSpatialGridRemoveArea(&m_SpatialGrid, pArea);
                NavAreaHashRemove(&m_AreaHashTable, pArea->m_nID, HashNavAreaID(pArea->m_nID));
            }
        }
    }
}
