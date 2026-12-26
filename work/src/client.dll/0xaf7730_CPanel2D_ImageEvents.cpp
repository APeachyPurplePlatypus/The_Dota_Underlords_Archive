// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
// src: event names "ImageLoaded" (client.dll:0x104c3a8) from the registrations in
//      CPanel2D::InitPanel; style names "background-image" (0x1122b0a), "opacity-mask" (0x1122ba3). guess: the method name.
#include "source2/panorama_panel2d.h"
#include "include/panorama_style_text_layout.h"

namespace panorama {

extern CStyleSymbol g_symBackgroundImage; // src: client.dll:0x1122b0a
extern CStyleSymbol g_symOpacityMask;     // src: client.dll:0x1122ba3

// client.dll:0xaf7730
bool CPanel2D::EventImageLoaded(const CPanelPtr<IUIPanel>& pPanel, IImageSourceRef* pImage) {
    if (m_pPanel->AccessIUIStyle()->HasProperty(g_symBackgroundImage)) {
        CUtlVector<CBackgroundImageLayer*>* pvecLayers = m_pPanel->AccessIUIStyle()->GetBackgroundImageLayers();
        if (pvecLayers) {
            for (int i = 0; i < pvecLayers->Count(); ++i) {
                if (pvecLayers->Element(i)->m_pImage == pImage) {
                    m_pPanel->ShouldDrawChildren(nullptr);
                    return true;
                }
            }
        }
        return true;
    }

    if (m_pPanel->AccessIUIStyle()->HasProperty(g_symOpacityMask)) {
        IImageSourceRef* pMask = nullptr;
        float flOpacity = 0.0f;
        m_pPanel->AccessIUIStyle()->GetOpacityMaskImage(&pMask, &flOpacity);
        if (pMask == pImage) {
            m_pPanel->ShouldDrawChildren(nullptr);
            return true;
        }
    }
    return false;
}

} // namespace panorama
