#pragma once
// src: str "CGrid::GetVisibleChildCount" in client.dll (profiler scope expanded at each caller, e.g. 0xb9e9b0, 0xb99e60).
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/tier0/vprof.h"

namespace panorama {

inline int32_t CGrid::GetVisibleChildCount() {
    VPROF_BUDGET("CGrid::GetVisibleChildCount", "PanoramaUI");
    if (m_bVisibleChildrenDirty)
        RebuildVisibleChildren();
    return m_nVisibleChildCount;
}

inline CPanel2D* CGrid::GetVisibleChild(int32_t nIndex) {
    VPROF_BUDGET("CGrid::GetVisibleChild", "PanoramaUI");
    if (m_bVisibleChildrenDirty)
        RebuildVisibleChildren();
    if (nIndex < 0 || nIndex >= m_nVisibleChildCount)
        return nullptr;
    return m_pVisibleChildren[nIndex];
}

} // namespace panorama
