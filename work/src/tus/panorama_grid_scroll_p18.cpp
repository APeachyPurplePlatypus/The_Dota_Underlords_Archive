// Reconstructed Source 2 Translation Unit: panorama/grid_panel_scroll_ops.cpp (Phase 18 Milestone 3)
// src: RTTI (.?AVCGrid@panorama@@, .?AVCPanel2D@panorama@@ in client.dll);
//      str `"CGrid::GetVisibleChildCount"`, `"PanoramaUI"` in client.dll;
//      verified against client.dll:0xb99e60 (5ch, 177 B), 0xb99f40 (5ch, 177 B).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`, 0 `/Ob3`).

#include "source2/panorama_grid_scroll_p18.h"

namespace panorama {

bool CGridScrollOps::BCanScrollDown() {
    if (m_nScrollAxis == 1) {
        int32_t nVisible = GetVisibleChildCount();
        return (m_nItemCount - m_nVisibleMargin + m_nMaxVisibleRows) < (nVisible / m_nMaxVisibleRows);
    }
    return false;
}

bool CGridScrollOps::BCanScrollRight() {
    if (m_nScrollAxis == 0) {
        int32_t nVisible = GetVisibleChildCount();
        return (m_nItemCount - m_nVisibleMargin + m_nMaxVisibleCols) < (nVisible / m_nMaxVisibleCols);
    }
    return false;
}

} // namespace panorama
