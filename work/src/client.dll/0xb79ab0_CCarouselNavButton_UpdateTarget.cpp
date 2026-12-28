// src: RTTI (.?AVCCarouselNavButton@panorama@@ in client.dll, 0xb79ab0, 713 B);
//      str "NavBackward" (0xcd3c20); called by 0xb791b0, 0xb795d0, 0xb796c0;
//      header source2/panorama/carousel_nav.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/carousel_nav.h"

namespace panorama {

// client.dll:0xb79ab0 (713 B)
void CCarouselNavButton::UpdateTarget() {
    int nCount = m_hCarousel.Get() ? m_hCarousel.Get()->m_pPanel->GetChildCount() : 0;
    int nFocused = -1;
    if (m_hCarousel.Get()) {
        CCarousel* pCarousel = m_hCarousel.Get();
        CPanel2D* pFocused = pCarousel->m_pFocusedChild.Get();
        nFocused = pFocused ? pCarousel->m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;
        if (nFocused < 0)
            nFocused = 0;
    }

    static CPanoramaSymbol s_symNavBackward("NavBackward");
    bool bForward = !m_pPanel->HasClass(s_symNavBackward);
    bool bEnabled;
    if (nCount > 0 && nFocused >= 0)
        bEnabled = bForward ? (nFocused != nCount - 1) : (nFocused != 0);
    else
        bEnabled = false;
    m_pPanel->SetEnabled(bEnabled);
}

} // namespace panorama
