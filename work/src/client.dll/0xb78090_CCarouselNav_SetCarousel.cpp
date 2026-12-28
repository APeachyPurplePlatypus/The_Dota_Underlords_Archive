// src: RTTI (.?AVCCarouselNav@panorama@@ in client.dll, 0xb78090, 1286 B, 3 chunks);
//      called by 0xb778e0; registers/unregisters SetCarouselSelectedChild (0x104baf4),
//      CarouselChildrenChanged (0x104baf8), PanelStyleChanged (0x104c148); header source2/panorama/carousel_nav.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/carousel_nav.h"

namespace panorama {

extern CPanoramaSymbol g_symSetCarouselSelectedChild; // src: client.dll:0x104baf4
extern CPanoramaSymbol g_symCarouselChildrenChanged;  // src: client.dll:0x104baf8
extern CPanoramaSymbol g_symPanelStyleChanged;        // src: client.dll:0x104c148

// client.dll:0xb78090 (1286 B, 3 chunks: 0xb78090 + 0xb7811a + 0xb78584)
void CCarouselNav::SetCarousel(CCarousel* pCarousel) {
    if (pCarousel == m_hCarousel.Get())
        return;

    if (m_hCarousel.Get()) {
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->UnregisterEventHandler(
                    g_symSetCarouselSelectedChild,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselFocusedChildChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->UnregisterEventHandler(
                    g_symCarouselChildrenChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselChildrenChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->UnregisterEventHandler(
                    g_symPanelStyleChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselStyleChanged));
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
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselFocusedChildChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->RegisterEventHandler(
                    g_symCarouselChildrenChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselChildrenChanged));
            }
        }
        {
            IUIPanelClient* pTarget = m_hCarousel.Get();
            if (UIEngine()) {
                UIEngine()->RegisterEventHandler(
                    g_symPanelStyleChanged,
                    pTarget,
                    UtlMakeDelegate(this, &CCarouselNav::OnCarouselStyleChanged));
            }
        }
    }

    UpdatePips();
}

} // namespace panorama
