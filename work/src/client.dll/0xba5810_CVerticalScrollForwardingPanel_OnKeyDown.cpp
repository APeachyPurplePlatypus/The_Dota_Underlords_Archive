// src: RTTI (.?AVCVerticalScrollForwardingPanel@panorama@@ in client.dll, slot 8 = 0xba5810, 430 B, 10 chunks);
//      str "HTML" (panel type symbol client.dll:0x104d0d8, registered at 0x070ea0).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_widgets_p21.h"

namespace panorama {

extern CPanoramaSymbol g_symPanelType_HTML; // src: client.dll:0x104d0d8, str "HTML"
static inline CPanoramaSymbol GetHTMLStaticPanelType() { return g_symPanelType_HTML; }

// Source ButtonCode_t values for vertical scroll forwarding.
enum EScrollForwardKey : int32_t {
    k_nKeySpace    = 0x41, // KEY_SPACE
    k_nKeyHome     = 0x4a, // KEY_HOME
    k_nKeyEnd      = 0x4b, // KEY_END
    k_nKeyPageUp   = 0x4c, // KEY_PAGEUP
    k_nKeyPageDown = 0x4d, // KEY_PAGEDOWN
    k_nKeyUp       = 0x58, // KEY_UP
    k_nKeyDown     = 0x5a, // KEY_DOWN
};

// client.dll:0xba5810 (430 B, 12 chunks)
bool CVerticalScrollForwardingPanel::OnKeyDown(const KeyData_t& code) {
    switch (code.m_nKeyCode) {
    case k_nKeySpace:
    case k_nKeyHome:
    case k_nKeyEnd:
    case k_nKeyPageUp:
    case k_nKeyPageDown:
    case k_nKeyUp:
    case k_nKeyDown:
        break;
    default:
        return CPanel2D::OnKeyDown(code);
    }

    CPanel2D* pTarget = GetScrollTarget();
    if (!pTarget)
        return CPanel2D::OnKeyDown(code);
    if (pTarget->GetPanelType() == GetHTMLStaticPanelType())
        return pTarget->OnKeyDown(code);

    if (code.m_nKeyCode == k_nKeyPageUp)
        return pTarget->EventPageUp();
    if (code.m_nKeyCode == k_nKeyPageDown || code.m_nKeyCode == k_nKeySpace)
        return pTarget->EventPageDown();
    if (code.m_nKeyCode == k_nKeyHome) {
        pTarget->m_pPanel->ScrollToTop();
        return true;
    }
    if (code.m_nKeyCode == k_nKeyEnd) {
        pTarget->m_pPanel->ScrollToBottom();
        return true;
    }
    if (code.m_nKeyCode == k_nKeyUp)
        return pTarget->EventScrollUp();
    if (code.m_nKeyCode == k_nKeyDown)
        return pTarget->EventScrollDown();
    return CPanel2D::OnKeyDown(code);
}

} // namespace panorama
