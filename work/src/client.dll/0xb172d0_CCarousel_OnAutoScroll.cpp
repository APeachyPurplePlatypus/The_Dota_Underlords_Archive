// src: bound to the event "CarouselAutoScroll" in the constructor client.dll:0xb144f0; class from RTTI (.?AVCCarousel@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
// Apart from its callee in 0xb16680_CCarousel_AutoScroll.cpp as plain file layout.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xb172d0
bool CCarousel::OnAutoScroll(uint8_t unSerial) {
    if (m_unAutoScrollSerial != unSerial)
        return true;
    m_bAutoScrollQueued = false;
    if (!BAutoScrolls() || GetChildCount() <= 1)
        return true;

    if (!m_pPanel->BHasHoverStyle()) {
        int nFocused = GetFocusedChildIndex();
        if (nFocused < 0)
            nFocused = 0;
        int nChildren = GetChildCount();
        for (int i = 1; i < nChildren; ++i) {
            CPanel2D* pChild = GetChild((i + nFocused) % nChildren);
            if (pChild && pChild->m_pPanel->IsEnabled()) {
                SetFocusedChild(pChild);
                break;
            }
        }
    }
    QueueAutoScroll();
    return true;
}

} // namespace panorama
