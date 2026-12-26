// src: server.dll:0xba7d90 (CNavMeshAreaBatch::UpdateBlockedAreas, 114 B, 3ch)
//      server.dll:0xbab2d0 (CNavSpatialGridBuilder::Rebuild, 152 B, 3ch)
//      server.dll:0xbab9e0 (CNavMeshAreaBatch::RemoveNavArea, 161 B, 3ch)
//      server.dll:0xbac150 (CNavMeshAreaBatch::ShiftAllAreas, 134 B, 3ch)
//      server.dll:0xbb5560 (CNavPolyCornerAdjust::AdjustCornerHeight, 129 B, 3ch, exact-refs)
// Reconstructed Source 2 server navlib Phase 13 multi-chunk TU.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_p13.h"

// src: server.dll:0xba7d90 (114 B, 3ch)
void CNavMeshAreaBatch::UpdateBlockedAreas(int nCount, CNavAreaMeshOps** ppAreas) {
    for (int i = 0; i < nCount; ++i) {
        CNavAreaMeshOps* pArea = ppAreas[i];
        if (pArea) {
            pArea->UpdateBlocked();
        }
    }
    OnAreasUpdated(nCount, ppAreas);
}

// src: server.dll:0xbab2d0 (152 B, 3ch)
void CNavSpatialGridBuilder::Rebuild(NavAreaGridList_t* pAreas) {
    ClearGrid();
    m_nGridSizeX = 0;
    m_nGridSizeY = 0;
    if (pAreas->m_Size <= 0) {
        return;
    }
    NavBoundsBox_t bounds;
    bounds.m_vMinBounds.x = 3.402823466e+38f;
    bounds.m_vMinBounds.y = 3.402823466e+38f;
    bounds.m_vMinBounds.z = 3.402823466e+38f;
    bounds.m_vMaxBounds.x = -3.402823466e+38f;
    bounds.m_vMaxBounds.y = -3.402823466e+38f;
    bounds.m_vMaxBounds.z = -3.402823466e+38f;
    ComputeNavAreasBounds(pAreas, &bounds);
    AllocateGrid(&bounds.m_vMinBounds, &bounds.m_vMaxBounds);
    NavAreaGridEntry_t** pEnd = pAreas->m_ppAreas + pAreas->m_Size;
    for (NavAreaGridEntry_t** pp = pAreas->m_ppAreas; pp != pEnd; ++pp) {
        NavAreaGridEntry_t* pArea = *pp;
        pArea->m_bInGrid = false;
        AddAreaToGrid(pArea);
    }
}

// src: server.dll:0xbab9e0 (161 B, 3ch)
void CNavMeshAreaBatch::RemoveNavArea(CNavAreaMeshOps* pArea) {
    int nIdx = static_cast<int>(pArea->m_nBlockFlags);
    if (nIdx == -1) {
        return;
    }
    FastRemoveAreaSlot(nIdx);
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

// src: server.dll:0xbac150 (134 B, 3ch)
void CNavMeshAreaBatch::ShiftAllAreas(const Vector& vDelta) {
    int nCount = m_areas.Count();
    for (int i = 0; i < nCount; ++i) {
        static_cast<CNavAreaLadderShift*>(m_areas[i])->ShiftWithLadders(vDelta);
    }
    NavSpatialGridView_t* pGrid = reinterpret_cast<NavSpatialGridView_t*>(&m_SpatialGrid);
    pGrid->m_flMinX += vDelta.x;
    pGrid->m_flMinY += vDelta.y;
}

// src: server.dll:0xbb5560 (129 B, 3ch, exact-refs)
void CNavPolyCornerAdjust::AdjustCornerHeight(int nCorner, float flDelta) {
    if (nCorner < 0) {
        for (int i = 0; i < m_nVertCount; ++i) {
            AdjustCornerHeight(i, flDelta);
        }
        return;
    }
    if (nCorner >= m_nVertCount) {
        return;
    }
    m_aVerts[nCorner].z += flDelta;
    OnGeometryChanged();
}
