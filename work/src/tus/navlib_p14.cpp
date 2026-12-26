// src: server.dll:0xbab3e0 (CNavSpatialGridCells::ClearGrid, 229 B, 3ch, exact-refs)
//      server.dll:0xbaf5c0 (CNavAreaFilter::TestArea, 221 B, 3ch)
// Reconstructed Source 2 server navlib Phase 14 multi-chunk TU.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_p14.h"

// src: server.dll:0xbab3e0 (229 B, 3ch, exact-refs)
void CNavSpatialGridCells::ClearGrid() {
    for (int i = m_Size; --i >= 0;) {
        m_pElements[i].~CNavGridCell();
    }
    m_Size = 0;
}

// src: server.dll:0xbaf5c0 (221 B, 3ch)
bool CNavAreaFilter::TestArea(CNavAreaAttrEntry* pArea) {
    uint64_t nAttr = pArea->m_nAttributes;
    bool bAttrOk = (!m_nRequiredAttrs || (nAttr & m_nRequiredAttrs) != 0) && ((nAttr & m_nBlockedAttrs) == 0);
    bool bAllowed = bAttrOk && (!m_pCustom || m_pCustom->AllowArea(pArea));
    if (m_bDebugDraw) {
        NavDebugColor_t col = bAttrOk
            ? (bAllowed ? NavDebugColor_t(75, 250, 75, 255) : NavDebugColor_t(75, 75, 250, 255))
            : NavDebugColor_t(75, 230, 230, 255);
        if (g_pNavDebugDrawer) {
            g_pNavDebugDrawer->DrawArea(pArea, col, 10.0f, 1, &g_vecNavZeroOffset, -2.0f);
        }
    }
    return bAllowed;
}
