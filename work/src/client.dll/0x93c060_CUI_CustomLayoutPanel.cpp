// src: RTTI (.?AVCUI_CustomLayoutPanel@@ in client.dll:0x93c060)
// Reconstructed CUI_CustomLayoutPanel::BSetProperty.

#include "../../include/source2/client_ui_custom_layout_panel.h"

bool CUI_CustomLayoutPanel::BSetProperty(const panorama::CPanoramaSymbol& symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symLayout("layout");

    if (symName.m_nId == s_symLayout.m_nId) {
        return m_LayoutLoader.LoadLayoutFile(pszValue, nullptr);
    }
    return panorama::CPanel2D::BSetProperty(panorama::CPanoramaSymbol(symName), pszValue);
}
