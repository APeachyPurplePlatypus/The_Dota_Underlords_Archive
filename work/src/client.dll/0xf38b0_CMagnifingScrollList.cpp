// src: RTTI (.?AVCMagnifingScrollList@panorama@@ in client.dll:0xf38b0, 0xf3b70)
// Reconstructed Source 2 panorama::CMagnifingScrollList methods (MeasureContent, ResetChildren).

#include "source2/client_magnifing_scroll_list.h"

namespace panorama {

// client.dll:0xf38b0 (282 B)
void CMagnifingScrollList::MeasureContent(float* pOutW, float* pOutH, float flAvailW, float flAvailH, bool bFinal) {
    m_pPanel->OnContentSizeTraverse(pOutW, pOutH, flAvailW, flAvailH, bFinal);
    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flAvailW, flAvailH, bFinal, &flLeft, &flTop, &flRight, &flBottom);
    *pOutW = flLeft + flRight;
    *pOutH = flTop + flBottom;
    if (m_nItemCount != 0) {
        PanelRect_t lastBounds = m_vecBounds[m_vecBounds.Count() - 1];
        *pOutW = lastBounds.m_flX + lastBounds.m_flWidth;
        *pOutH = lastBounds.m_flHeight + *pOutH;
    }
}

// client.dll:0xf3b70 (49 B)
void CMagnifingScrollList::ResetChildren() {
    ++m_nRequestID;
    m_VisibleRange.m_nFirst = 0;
    m_VisibleRange.m_nLast = 0;
    m_pPanel->RemoveAndDeleteChildren();
    SetRepaint(0);
}

// client.dll:0xf4940 (52 B)
bool CMagnifingScrollList::OnReload(const CPanelPtr<IUIPanel>& pPanel) {
    ++m_nRequestID;
    m_VisibleRange.m_nFirst = 0;
    m_VisibleRange.m_nLast = 0;
    m_pPanel->RemoveAndDeleteChildren();
    SetRepaint(0);
    return true;
}

} // namespace panorama
