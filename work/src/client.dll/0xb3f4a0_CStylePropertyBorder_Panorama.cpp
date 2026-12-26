// src: RTTI (.?AVCStylePropertyBorder@panorama@@, .?AVCStylePropertyBorderRadius@panorama@@ in client.dll)
//      str " / " @ 0xd3e10c, " " @ 0xd296f0
// Reconstructed Source 2 Panorama border & border-radius style property methods (4 functions / 6 RVAs in client.dll, +2,925 B):
//   CStylePropertyBorderRadius::GetValueAsString (0xb40d30, 594 B),
//   CStylePropertyBorderRadius::BParseProperty (0xb40690, 744 B),
//   CStylePropertyBorder::BParseSingleBorder (0xb4f260, 144 B),
//   CStylePropertyBorder::BParseProperty (0xb3f4a0, 1,443 B coalesced CHAININFO: 0xb3f4a0 + 0xb3f8f3 + 0xb3f965).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_border.h"

namespace panorama {

// client.dll:0xb40d30 (594 B)
void CStylePropertyBorderRadius::GetValueAsString(CStyleBufferString* pOut) {
    pOut->AppendLength(m_Corners[0].m_Horizontal);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[1].m_Horizontal);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[2].m_Horizontal);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[3].m_Horizontal);
    pOut->AppendString(" / ");
    pOut->AppendLength(m_Corners[0].m_Vertical);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[1].m_Vertical);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[2].m_Vertical);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Corners[3].m_Vertical);
}

// client.dll:0xb40690 (744 B)
bool CStylePropertyBorderRadius::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    CStyleLength v0;
    if (sym.m_nId == g_SymBorderRadius.m_nId) {
        v0.m_flValue = 1.17549435e-38f;
        v0.m_eUnits = 0u;
        CStyleLength v1(1.17549435e-38f, 0u);
        CStyleLength v2(1.17549435e-38f, 0u);
        CStyleLength v3(1.17549435e-38f, 0u);
        if (!CStyleLength::BParseLength(&v0, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        m_Corners[0].m_Horizontal = v0;
        if (!CStyleLength::BParseLength(&v1, pszValue, &pszValue, 1.0f)) {
            m_Corners[1].m_Horizontal = v0;
            m_Corners[2].m_Horizontal = v0;
            m_Corners[3].m_Horizontal = v0;
        } else {
            m_Corners[1].m_Horizontal = v1;
            if (!CStyleLength::BParseLength(&v2, pszValue, &pszValue, 1.0f)) {
                m_Corners[2].m_Horizontal = v0;
                m_Corners[3].m_Horizontal = v1;
            } else {
                m_Corners[2].m_Horizontal = v2;
                if (!CStyleLength::BParseLength(&v3, pszValue, &pszValue, 1.0f)) {
                    m_Corners[3].m_Horizontal = v1;
                } else {
                    m_Corners[3].m_Horizontal = v3;
                }
            }
        }
        pszValue = SkipStyleWhitespace(pszValue);
        if (*pszValue != '/') {
            m_Corners[0].m_Vertical = m_Corners[0].m_Horizontal;
            m_Corners[1].m_Vertical = m_Corners[1].m_Horizontal;
            m_Corners[2].m_Vertical = m_Corners[2].m_Horizontal;
            m_Corners[3].m_Vertical = m_Corners[3].m_Horizontal;
            return true;
        }
        ++pszValue;
        SkipStyleWhitespace(pszValue);
        if (!CStyleLength::BParseLength(&v0, pszValue, &pszValue, 1.0f)) {
            m_Corners[0].m_Vertical = m_Corners[0].m_Horizontal;
            m_Corners[1].m_Vertical = m_Corners[1].m_Horizontal;
            m_Corners[2].m_Vertical = m_Corners[2].m_Horizontal;
            m_Corners[3].m_Vertical = m_Corners[3].m_Horizontal;
            return false;
        }
        m_Corners[0].m_Vertical = v0;
        if (!CStyleLength::BParseLength(&v1, pszValue, &pszValue, 1.0f)) {
            m_Corners[1].m_Vertical = v0;
            m_Corners[2].m_Vertical = v0;
            m_Corners[3].m_Vertical = v0;
            return true;
        }
        m_Corners[1].m_Vertical = v1;
        if (!CStyleLength::BParseLength(&v2, pszValue, &pszValue, 1.0f)) {
            m_Corners[2].m_Vertical = v0;
            m_Corners[3].m_Vertical = v1;
            return true;
        }
        m_Corners[2].m_Vertical = v2;
        if (!CStyleLength::BParseLength(&v3, pszValue, &pszValue, 1.0f)) {
            m_Corners[3].m_Vertical = v1;
        } else {
            m_Corners[3].m_Vertical = v3;
        }
        return true;
    }

    size_t nHorizOff = 0;
    size_t nVertOff = 0;
    if (sym.m_nId == g_SymBorderTopLeftRadius.m_nId) {
        nHorizOff = 0;
        nVertOff = 0;
    } else if (sym.m_nId == g_SymBorderTopRightRadius.m_nId) {
        nHorizOff = 1;
        nVertOff = 1;
    } else if (sym.m_nId == g_SymBorderBottomRightRadius.m_nId) {
        nHorizOff = 2;
        nVertOff = 2;
    } else if (sym.m_nId == g_SymBorderBottomLeftRadius.m_nId) {
        nHorizOff = 3;
        nVertOff = 3;
    } else {
        return false;
    }

    v0.m_flValue = 1.17549435e-38f;
    v0.m_eUnits = 0u;
    if (!CStyleLength::BParseLength(&v0, pszValue, &pszValue, 1.0f)) {
        return false;
    }
    m_Corners[nHorizOff].m_Horizontal = v0;
    if (!CStyleLength::BParseLength(&v0, pszValue, &pszValue, 1.0f)) {
        m_Corners[nVertOff].m_Vertical = m_Corners[nHorizOff].m_Horizontal;
        return true;
    }
    m_Corners[nVertOff].m_Vertical = v0;
    return true;
}

// client.dll:0xb4f260 (144 B)
bool CStylePropertyBorder::BParseSingleBorder(int32_t nSide, const char* pszValue) {
    if (CStyleLength::BParseLength(&m_Width[nSide], pszValue, &pszValue, 1.0f)) {
        if (BParseBorderStyle(&m_eBorderStyle[nSide], pszValue, &pszValue)) {
            if (BParseBorderColor(&m_Color[nSide], pszValue, &pszValue)) {
                m_bHasColor[nSide] = true;
            }
        }
        return true;
    }
    return false;
}

// client.dll:0xb3f4a0 (1,443 B coalesced CHAININFO: 0xb3f4a0 + 0xb3f8f3 + 0xb3f965)
bool CStylePropertyBorder::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymBorder.m_nId) {
        if (!CStyleLength::BParseLength(&m_Width[0], pszValue, &pszValue, 1.0f)) {
            return false;
        }
        m_Width[3] = m_Width[0];
        m_Width[2] = m_Width[0];
        m_Width[1] = m_Width[0];
        if (!BParseBorderStyle(&m_eBorderStyle[0], pszValue, &pszValue)) {
            return true;
        }
        m_eBorderStyle[3] = m_eBorderStyle[0];
        m_eBorderStyle[2] = m_eBorderStyle[0];
        m_eBorderStyle[1] = m_eBorderStyle[0];
        if (!BParseBorderColor(&m_Color[0], pszValue, &pszValue)) {
            return true;
        }
        CStyleColor col = m_Color[0];
        for (int i = 0; i < 4; ++i) {
            m_bHasColor[i] = true;
        }
        m_Color[3] = col;
        m_Color[2] = col;
        m_Color[1] = col;
        return true;
    } else if (sym.m_nId == g_SymBorderTop.m_nId) {
        return BParseSingleBorderInline(0, pszValue);
    } else if (sym.m_nId == g_SymBorderRight.m_nId) {
        return BParseSingleBorder(1, pszValue);
    } else if (sym.m_nId == g_SymBorderBottom.m_nId) {
        return BParseSingleBorder(2, pszValue);
    } else if (sym.m_nId == g_SymBorderLeft.m_nId) {
        return BParseSingleBorder(3, pszValue);
    } else if (sym.m_nId == g_SymBorderWidth.m_nId) {
        if (!CStyleLength::BParseLength(&m_Width[0], pszValue, &pszValue, 1.0f)) {
            return false;
        }
        if (CStyleLength::BParseLength(&m_Width[1], pszValue, &pszValue, 1.0f)) {
            if (CStyleLength::BParseLength(&m_Width[2], pszValue, &pszValue, 1.0f)) {
                if (CStyleLength::BParseLength(&m_Width[3], pszValue, &pszValue, 1.0f)) {
                    return true;
                }
                m_Width[3] = m_Width[1];
                return true;
            }
            m_Width[2] = m_Width[0];
            m_Width[3] = m_Width[1];
            return true;
        }
        m_Width[3] = m_Width[0];
        m_Width[2] = m_Width[0];
        m_Width[1] = m_Width[0];
        return true;
    } else if (sym.m_nId == g_SymBorderTopWidth.m_nId) {
        if (CStyleLength::BParseLength(&m_Width[0], pszValue, &pszValue, 1.0f)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderRightWidth.m_nId) {
        if (CStyleLength::BParseLength(&m_Width[1], pszValue, &pszValue, 1.0f)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderBottomWidth.m_nId) {
        if (CStyleLength::BParseLength(&m_Width[2], pszValue, &pszValue, 1.0f)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderLeftWidth.m_nId) {
        if (CStyleLength::BParseLength(&m_Width[3], pszValue, &pszValue, 1.0f)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderStyle.m_nId) {
        if (BParseBorderStyle(&m_eBorderStyle[0], pszValue, &pszValue)) {
            if (BParseBorderStyle(&m_eBorderStyle[1], pszValue, &pszValue)) {
                if (BParseBorderStyle(&m_eBorderStyle[2], pszValue, &pszValue)) {
                    if (BParseBorderStyle(&m_eBorderStyle[3], pszValue, &pszValue)) {
                        return true;
                    }
                    m_eBorderStyle[3] = m_eBorderStyle[1];
                    return true;
                }
                m_eBorderStyle[2] = m_eBorderStyle[0];
                m_eBorderStyle[3] = m_eBorderStyle[1];
                return true;
            }
            m_eBorderStyle[3] = m_eBorderStyle[0];
            m_eBorderStyle[2] = m_eBorderStyle[0];
            m_eBorderStyle[1] = m_eBorderStyle[0];
            return true;
        }
    } else if (sym.m_nId == g_SymBorderTopStyle.m_nId) {
        if (BParseBorderStyle(&m_eBorderStyle[0], pszValue, &pszValue)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderRightStyle.m_nId) {
        if (BParseBorderStyle(&m_eBorderStyle[1], pszValue, &pszValue)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderBottomStyle.m_nId) {
        if (BParseBorderStyle(&m_eBorderStyle[2], pszValue, &pszValue)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderLeftStyle.m_nId) {
        if (BParseBorderStyle(&m_eBorderStyle[3], pszValue, &pszValue)) {
            return true;
        }
    } else if (sym.m_nId == g_SymBorderColor.m_nId) {
        if (BParseBorderColor(&m_Color[0], pszValue, &pszValue)) {
            if (BParseBorderColor(&m_Color[1], pszValue, &pszValue)) {
                if (BParseBorderColor(&m_Color[2], pszValue, &pszValue)) {
                    if (!BParseBorderColor(&m_Color[3], pszValue, &pszValue)) {
                        m_Color[3] = m_Color[1];
                    }
                } else {
                    m_Color[2] = m_Color[0];
                    m_Color[3] = m_Color[1];
                }
            } else {
                m_Color[2] = m_Color[0];
                m_Color[1] = m_Color[0];
                m_Color[3] = m_Color[0];
            }
            m_bHasColor[0] = true;
            m_bHasColor[1] = true;
            m_bHasColor[2] = true;
            m_bHasColor[3] = true;
            return true;
        }
    } else if (sym.m_nId == g_SymBorderTopColor.m_nId) {
        if (BParseBorderColor(&m_Color[0], pszValue, &pszValue)) {
            m_bHasColor[0] = true;
            return true;
        }
    } else if (sym.m_nId == g_SymBorderRightColor.m_nId) {
        if (BParseBorderColor(&m_Color[1], pszValue, &pszValue)) {
            m_bHasColor[1] = true;
            return true;
        }
    } else if (sym.m_nId == g_SymBorderBottomColor.m_nId) {
        if (BParseBorderColor(&m_Color[2], pszValue, &pszValue)) {
            m_bHasColor[2] = true;
            return true;
        }
    } else if (sym.m_nId == g_SymBorderLeftColor.m_nId) {
        if (BParseBorderColor(&m_Color[3], pszValue, &pszValue)) {
            m_bHasColor[3] = true;
            return true;
        }
    }
    return false;
}

} // namespace panorama
