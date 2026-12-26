// Reconstructed Source 2 Translation Unit: panorama_styles_widgets_p22.cpp
// src: client.dll:0xb4c1c0, 0xb50d50, 0xb7b9b0.
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_styles_widgets_p22.h"

namespace panorama {

bool CStylePropertyTextAlignOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId != g_SymTextAlign.m_nId) {
        return false;
    }
    if (V_stristr_fast(pszValue, "left")) {
        m_eAlign = 0;
        return true;
    }
    if (V_stristr_fast(pszValue, "center")) {
        m_eAlign = 1;
        return true;
    }
    if (V_stristr_fast(pszValue, "right")) {
        m_eAlign = 2;
        return true;
    }
    if (V_stristr_fast(pszValue, "justify")) {
        m_eAlign = 3;
        return true;
    }
    return false;
}

CStyleProperty* CloneStylePropertyTextShadow(const CStylePropertyTextShadow* pSrc) {
    CStylePropertyTextShadow* p = new CStylePropertyTextShadow();
    return ::new (p) CStylePropertyTextShadow(*pSrc);
}

CHTMLBrowserInitParams::CHTMLBrowserInitParams(const CHTMLBrowserInitParams& rhs)
    : m_bPopup(rhs.m_bPopup)
    , m_sInitialURL(rhs.m_sInitialURL)
    , m_sUserAgent(rhs.m_sUserAgent)
    , m_bAllowJS(rhs.m_bAllowJS)
    , m_bTransparent(rhs.m_bTransparent)
    , m_sReferer(rhs.m_sReferer)
    , m_bIgnoreCertErrors(rhs.m_bIgnoreCertErrors) {}

} // namespace panorama
