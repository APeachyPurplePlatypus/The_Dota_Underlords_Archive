// src: RTTI (.?AVCCarouselNavButton@panorama@@ in client.dll, 0xb796c0, 1000 B, 5 chunks);
//      called by 0xb795e0; registers/unregisters SetCarouselSelectedChild (0x104baf4),
//      CarouselChildrenChanged (0x104baf8); header source2/panorama/carousel_nav.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/carousel_nav.h"

namespace panorama {

extern CPanoramaSymbol g_symSetCarouselSelectedChild; // src: client.dll:0x104baf4
extern CPanoramaSymbol g_symCarouselChildrenChanged;  // src: client.dll:0x104baf8

// client.dll:0xb796c0 (1000 B, 5 chunks: 0xb796c0 + 0xb79741 + 0xb798e7 + 0xb79910 + 0xb79a9c)
void CCarouselNavButton::SetCarousel(CCarousel* pCarousel) {
    if (pCarousel == m_hCarousel.Get())
        return;

    if (m_hCarousel.Get()) {
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->UnregisterEventHandler(
                    g_symSetCarouselSelectedChild,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNavButton::OnCarouselFocusedChildChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->UnregisterEventHandler(
                    g_symCarouselChildrenChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNavButton::OnCarouselChildrenChanged));
            }
        }
    }

    m_hCarousel.SetClient(pCarousel);

    if (m_hCarousel.Get()) {
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->RegisterEventHandler(
                    g_symSetCarouselSelectedChild,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNavButton::OnCarouselFocusedChildChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->RegisterEventHandler(
                    g_symCarouselChildrenChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNavButton::OnCarouselChildrenChanged));
            }
        }
    }

    UpdateTarget();
}

} // namespace panorama
