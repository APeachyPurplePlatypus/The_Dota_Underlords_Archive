// src: RTTI (.?AVCStylePropertyPadding@panorama@@, client.dll:0xb46ca0, 371 B, 4ch;
//            .?AVCStylePropertyMargin@panorama@@, client.dll:0xb47820, 371 B, 4ch);
//      uses shared source2/panorama_style_props_p19.h & source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

// Padding symbols: client.dll:0x11221ad, 0x11226d8, 0x1122330, 0x11228c2, 0x112245e
extern CStyleSymbol g_SymPaddingLeft;   // src: client.dll:0x11226d8
extern CStyleSymbol g_SymPaddingTop;    // src: client.dll:0x1122330
extern CStyleSymbol g_SymPaddingBottom; // src: client.dll:0x11228c2
extern CStyleSymbol g_SymPaddingRight;  // src: client.dll:0x112245e

// Margin symbols: client.dll:0x1123018
extern CStyleSymbol g_SymMarginLeft;
extern CStyleSymbol g_SymMarginTop;
extern CStyleSymbol g_SymMarginBottom;
extern CStyleSymbol g_SymMarginRight;

class CStylePropertyPaddingOps : public CStylePropertyPadding {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb46ca0 (371 B, 4ch)
};

class CStylePropertyMarginOps : public CStylePropertyMargin {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb47820 (371 B, 4ch)
};

// client.dll:0xb46ca0 (371 B, 4ch)
bool CStylePropertyPaddingOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymPadding.m_nId) {
        if (CStyleLength::BParseLength(&m_Top, pszValue, &pszValue, 1.0f)) {
            if (CStyleLength::BParseLength(&m_Right, pszValue, &pszValue, 1.0f)) {
                if (CStyleLength::BParseLength(&m_Bottom, pszValue, &pszValue, 1.0f)) {
                    if (!CStyleLength::BParseLength(&m_Left, pszValue, &pszValue, 1.0f)) {
                        m_Left = m_Right;
                    }
                } else {
                    m_Left = m_Right;
                    m_Bottom = m_Top;
                }
            } else {
                m_Right = m_Top;
                m_Left = m_Top;
                m_Bottom = m_Top;
            }
            return true;
        }
        return false;
    } else if (sym.m_nId == g_SymPaddingLeft.m_nId) {
        return CStyleLength::BParseLength(&m_Left, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymPaddingTop.m_nId) {
        return CStyleLength::BParseLength(&m_Top, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymPaddingBottom.m_nId) {
        return CStyleLength::BParseLength(&m_Bottom, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymPaddingRight.m_nId) {
        return CStyleLength::BParseLength(&m_Right, pszValue, nullptr, 1.0f);
    }
    return false;
}

// client.dll:0xb47820 (371 B, 4ch)
bool CStylePropertyMarginOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymMargin.m_nId) {
        if (CStyleLength::BParseLength(&m_Top, pszValue, &pszValue, 1.0f)) {
            if (CStyleLength::BParseLength(&m_Right, pszValue, &pszValue, 1.0f)) {
                if (CStyleLength::BParseLength(&m_Bottom, pszValue, &pszValue, 1.0f)) {
                    if (!CStyleLength::BParseLength(&m_Left, pszValue, &pszValue, 1.0f)) {
                        m_Left = m_Right;
                    }
                } else {
                    m_Left = m_Right;
                    m_Bottom = m_Top;
                }
            } else {
                m_Right = m_Top;
                m_Left = m_Top;
                m_Bottom = m_Top;
            }
            return true;
        }
        return false;
    } else if (sym.m_nId == g_SymMarginLeft.m_nId) {
        return CStyleLength::BParseLength(&m_Left, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymMarginTop.m_nId) {
        return CStyleLength::BParseLength(&m_Top, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymMarginBottom.m_nId) {
        return CStyleLength::BParseLength(&m_Bottom, pszValue, nullptr, 1.0f);
    } else if (sym.m_nId == g_SymMarginRight.m_nId) {
        return CStyleLength::BParseLength(&m_Right, pszValue, nullptr, 1.0f);
    }
    return false;
}

} // namespace panorama
