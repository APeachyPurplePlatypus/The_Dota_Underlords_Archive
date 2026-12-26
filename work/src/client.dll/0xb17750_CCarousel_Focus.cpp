// src: the event handlers are bound in the constructor client.dll:0xb144f0 (0xb17750 to "InputFocusLost"); class from RTTI (.?AVCCarousel@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
// These functions are apart from their callers (0xb16680_CCarousel_AutoScroll.cpp and others) as plain file layout.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xb17750
bool CCarousel::OnInputFocusLost() {
    if (!m_pPanel->BHasKeyFocus() && !m_pPanel->BHasDescendantKeyFocus() && m_bPositionDirty) {
        m_pPanel->InvalidatePosition();
        StopTrackingCursor();
        m_bPositionDirty = false;
    }
    return false;
}

// client.dll:0xb1bdc0
void CCarousel::SetFocusedChild(CPanel2D* pChild) {
    if (!pChild || pChild->GetParentClient() != this)
        return;

    if (!m_pPanel->BHasKeyFocus() && !m_pPanel->BHasDescendantKeyFocus()) {
        SavePositionsBeforeChange();
        m_pFocusedChild.m_Handle = UIEngine()->GetPanelHandle(pChild->UIPanel());
    } else {
        pChild->m_pPanel->UpdateFocusInContext();
    }
    SendFocusedChildChanged();
}

} // namespace panorama
