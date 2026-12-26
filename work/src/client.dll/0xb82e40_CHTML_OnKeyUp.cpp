// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68, slot 9); method and modifier names:
//      public panorama CPanel2D / Steamworks SDK ISteamHTMLSurface::KeyUp
// Reconstructed Source 2 panorama::CHTML method:
//   OnKeyUp (0xb82e40, 213 B).

#include "../../include/source2/client_panorama_html.h"

namespace panorama {

inline uint32_t HTMLKeyModifiers(uint32_t unModifiers) {
    uint32_t eModifiers = k_eHTMLKeyModifier_None;
    if (unModifiers & 0x03) {
        eModifiers |= k_eHTMLKeyModifier_CtrlDown;
    }
    if (unModifiers & 0x0c) {
        eModifiers |= k_eHTMLKeyModifier_AltDown;
    }
    if (unModifiers & 0x30) {
        eModifiers |= k_eHTMLKeyModifier_ShiftDown;
    }
    return eModifiers;
}

// client.dll:0xb82e40 (213 B)
bool CHTML::OnKeyUp(const KeyData_t& code) {
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        IHTMLInputEngine* pInput = g_pHTMLUIEngine->UIInputEngine();
        IHTMLSurface* pSurface = g_pHTMLUIEngine->GetHTMLSurface();
        pSurface->KeyUp(m_unBrowserHandle, pInput->GetNativeKeyCode(code.m_nKeyCode), HTMLKeyModifiers(code.m_unModifiers));
    }
    return true;
}

} // namespace panorama
