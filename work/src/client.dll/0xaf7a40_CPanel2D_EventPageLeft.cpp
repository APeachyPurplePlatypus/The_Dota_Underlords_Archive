// src: client.dll:0xaf7a40 (110 B) - panorama::CPanel2D::EventPageLeft ("PageLeft", "PagePanelLeft");
//      sibling of CPanel2D::EventPageDown (0xaf79d0) and CPanel2D::EventPageRight (0xaf7ab0).
// Area panorama: 14.29.30148 --profile valve /Ob3 /fp:fast.
#include "source2/panorama/panel2d.h"
#include "source2/panorama/scroll_bar.h"

namespace panorama {

// client.dll:0xaf7a40 (110 B)
bool EventPageLeft(CPanel2D* pPanel) {
    IUIScrollBar* pScrollBar = pPanel->UIPanel()->GetHorizontalScrollBar();
    if (!pScrollBar) {
        return false;
    }
    float flDelta = pScrollBar->GetWindowSize() * -1.0f;
    pScrollBar->SetScrollPosition(pScrollBar->GetScrollPos() + flDelta, false);
    return true;
}

} // namespace panorama
