// src: RTTI (.?AVCMagnifingScrollList@panorama@@ in client.dll:0xf38b0, 0xf3b70)
// Reconstructed Source 2 panorama::CMagnifingScrollList methods (MeasureContent, ResetChildren).

#include "../../include/source2/client_magnifing_scroll_list.h"

namespace panorama {

// client.dll:0xf38b0 (282 B)
void CMagnifingScrollList::MeasureContent(float* pOutW, float* pOutH, float flAvailW, float flAvailH, bool bFinal) {
    m_pPanel->MeasureChildren(pOutW, pOutH, flAvailW, flAvailH, bFinal);
    float flLeft, flTop, flRight, flBottom;
    m_pPanel->GetStyle()->GetPadding(flAvailW, flAvailH, bFinal, &flLeft, &flTop, &flRight, &flBottom);
    *pOutW = flLeft + flRight;
    *pOutH = flTop + flBottom;
    if (m_nChildCount != 0) {
        MagnifingItemBounds_t lastBounds = m_pBounds[m_nBoundsCount - 1];
        *pOutW = lastBounds.x + lastBounds.w;
        *pOutH = lastBounds.h + *pOutH;
    }
}

// client.dll:0xf3b70 (49 B)
void CMagnifingScrollList::ResetChildren() {
    ++m_nLayoutGeneration;
    m_nActiveIndexA = 0;
    m_nActiveIndexB = 0;
    m_pPanel->InvalidateLayout();
    MagnifingScrollList_ClearChildrenBase(this, false);
}

// client.dll:0xf4940 (52 B)
bool CMagnifingScrollList::OnReload(const CPanelPtr<IUIPanel>& pPanel) {
    ++m_nLayoutGeneration;
    m_nActiveIndexA = 0;
    m_nActiveIndexB = 0;
    m_pPanel->InvalidateLayout();
    MagnifingScrollList_ClearChildrenBase(this, false);
    return true;
}

} // namespace panorama
