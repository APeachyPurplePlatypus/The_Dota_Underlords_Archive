// src: RTTI CNavVolumeVector (server.dll:0xbb0510, 678 B, 4 chunks; caller 0xbb03c9);
//      schema CNavVolumeVector (m_pAreas@0x78, m_bHasBeenPreFiltered@0x80, m_FilteredAreas@0x88);
//      navlib_volumes.h NavAreaFilter_t / CNavVolume; navlib_p15.h CNavVolumeVector.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "source2/navlib_p15.h"

// src: server.dll:0xbb0510 (678 B, 4 chunks)
// guess: name (populates m_FilteredAreas from m_pAreas and sets m_bHasBeenPreFiltered)
void CNavVolumeVector::PreFilter() {
    if (m_pAreas) {
        for (int i = 0; i < m_pAreas->Count(); ++i) {
            CNavArea* pArea = (*m_pAreas)[i];
            if (!pArea) {
                continue;
            }
            if (m_bHasFilter) {
                uint64_t nAttr = pArea->m_nAttributeFlags;
                bool bAttrOk = (!m_Filter.m_nIncludeMask || (nAttr & m_Filter.m_nIncludeMask) != 0) &&
                               ((nAttr & m_Filter.m_nExcludeMask) == 0);
                bool bAllowed = bAttrOk && (!m_Filter.m_fnPred.m_pImpl || m_Filter.m_fnPred.m_pImpl->DoCall(pArea));
                if (m_Filter.m_bDebugDraw) {
                    NavColor32_t col = bAttrOk
                        ? (bAllowed ? NavColor32_t{75, 250, 75, 255} : NavColor32_t{75, 75, 250, 255})
                        : NavColor32_t{75, 230, 230, 255};
                    if (g_pNavAreaDebugDraw) {
                        g_pNavAreaDebugDraw->DrawArea(pArea, col, 10.0f, 1, &g_vNavVec3Origin, -2.0f);
                    }
                }
                if (!bAllowed) {
                    continue;
                }
            }
            if (m_FilteredAreas.Count() < static_cast<int>(m_nSearchLimit)) {
                int nElem = m_FilteredAreas.m_Size;
                if (nElem == m_FilteredAreas.m_Memory.NumAllocated()) {
                    m_FilteredAreas.m_Memory.Grow(1);
                }
                ++m_FilteredAreas.m_Size;
                CopyConstruct(&m_FilteredAreas.m_Memory[nElem], pArea);
            }
        }
    }
    m_bHasBeenPreFiltered = true;
}
