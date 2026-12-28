// src: RTTI (.?AVCScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@, .?AVCHorizontalScrollBar@panorama@@,
//      .?AVCVerticalScrollBar@panorama@@, .?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@ in client.dll;
//      str "HorizontalScrollBar" @ 0xcbe550, str "HorizontalScrollThumb" @ 0xcbe250,
//      str "VerticalScrollBar" @ 0xcbe538, str "VerticalScrollThumb" @ 0xcbdee0,
//      str "MouseDown" @ 0xcbdb78)
// Reconstructed Source 2 panorama scrollbar TU methods (2 RVAs in client.dll):
//   CPanel2D::CreateNewHorizontalScrollBar (0xaf6600, 206 B; IUIPanelClient slot 44),
//   CPanel2D::CreateNewVerticalScrollBar (0xaf66d0, 206 B; slot 43) (formerly recorded as free functions taking IUIPanel*).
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

} // namespace panorama
