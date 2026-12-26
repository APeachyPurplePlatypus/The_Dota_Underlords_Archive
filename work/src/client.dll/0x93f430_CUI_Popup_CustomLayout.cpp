// src: RTTI (.?AVCUI_Popup_CustomLayout@@ in client.dll:0x93f430)
// Reconstructed CUI_Popup_CustomLayout::BSetProperty.

#include "../../include/source2/client_ui_popup_custom_layout.h"

bool CUI_Popup_CustomLayout::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symPopupBackground("popupbackground");

    if (symName.m_nId == s_symPopupBackground.m_nId) {
        if (V_stricmp_fast(pszValue, "none") == 0) {
            m_nBackgroundMode = 0;
            return true;
        }
        if (V_stricmp_fast(pszValue, "dim") == 0) {
            m_nBackgroundMode = 1;
            return true;
        }
        if (V_stricmp_fast(pszValue, "blur") == 0) {
            m_nBackgroundMode = 2;
            return true;
        }
        return false;
    }
    return BSetPropertyBase(symName, pszValue);
}
