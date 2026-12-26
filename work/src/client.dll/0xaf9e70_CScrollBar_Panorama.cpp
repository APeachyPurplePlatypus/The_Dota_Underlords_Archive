// src: RTTI (.?AVCScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@, .?AVCHorizontalScrollBar@panorama@@,
//      .?AVCVerticalScrollBar@panorama@@, .?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@ in client.dll;
//      str "HorizontalScrollBar" @ 0xcbe550, str "HorizontalScrollThumb" @ 0xcbe250,
//      str "VerticalScrollBar" @ 0xcbe538, str "VerticalScrollThumb" @ 0xcbdee0,
//      str "MouseDown" @ 0xcbdb78)
// Reconstructed Source 2 panorama scrollbar TU methods (4 RVAs in client.dll):
//   CPanel2D::CreateNewHorizontalScrollBar (0xaf6600, 206 B; IUIPanelClient slot 44),
//   CPanel2D::CreateNewVerticalScrollBar (0xaf66d0, 206 B; slot 43) (formerly recorded as free functions taking IUIPanel*),
//   CScrollBar::BIsInitialized (0xaf9eb0, 36 B), CScrollBar::OnMouseUp (0xafbd30, 63 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xaf6600 (206 B) IUIPanelClient slot 44; IUIPanel slot 321 SetInScrollbarConstruction
IUIScrollBar* CPanel2D::CreateNewHorizontalScrollBar(float flInitialPos) {
    UIPanel()->SetInScrollbarConstruction(true);
    CHorizontalScrollBar* pBar = new CHorizontalScrollBar(this, "HorizontalScrollBar");
    UIPanel()->SetInScrollbarConstruction(false);
    pBar->SetScrollPosition(flInitialPos, false);
    pBar->m_pPanel->SetVisible(true);
    return pBar;
}

// client.dll:0xaf66d0 (206 B) IUIPanelClient slot 43
IUIScrollBar* CPanel2D::CreateNewVerticalScrollBar(float flInitialPos) {
    UIPanel()->SetInScrollbarConstruction(true);
    CVerticalScrollBar* pBar = new CVerticalScrollBar(this, "VerticalScrollBar");
    UIPanel()->SetInScrollbarConstruction(false);
    pBar->SetScrollPosition(flInitialPos, false);
    pBar->m_pPanel->SetVisible(true);
    return pBar;
}

// client.dll:0xaf9eb0 (36 B)
bool CScrollBar::BIsInitialized() {
    if (!m_bInitialized) {
        UpdateScrollBar();
    }
    return m_bInitialized;
}

// client.dll:0xafbd30 (63 B)
bool CScrollBar::OnMouseUp(const MouseData_t& code) {
    if (code.m_nButton != 0) {
        return false;
    }
    m_bDragging = false;
    UpdateDrag();
    m_pPanel->RemoveClass("MouseDown");
    return true;
}

} // namespace panorama
