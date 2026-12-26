// src: RTTI (.?AVCStylePropertyBoxShadow@panorama@@, client.dll:0xb49210, 469 B);
//      str "none", "inset", "fill"; imp (tier0.dll!_V_strnicmp_fast);
//      uses shared source2/panorama_style_props2_p20.h & source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_props2_p20.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: tier0.dll!_V_strnicmp_fast
}

namespace panorama {

class CStylePropertyBoxShadowParse : public CStylePropertyBoxShadow {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: guess - parses box-shadow inset/fill/color/lengths (client.dll:0xb49210, 469 B)
};

// client.dll:0xb49210 (469 B)
bool CStylePropertyBoxShadowParse::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (!_V_strnicmp_fast(pszValue, "none", 4)) {
        m_bSet = false;
        m_HorizOffset.m_flValue = 0.0f;
        m_VertOffset.m_eUnits = 1;
        m_BlurRadius.m_flValue = 0.0f;
        m_BlurRadius.m_eUnits = 1;
        m_SpreadDistance.m_flValue = 0.0f;
        m_HorizOffset.m_eUnits = 1;
        m_VertOffset.m_flValue = 0.0f;
        m_SpreadDistance.m_eUnits = 1;
        m_Color.r = 0;
        m_Color.g = 0;
        m_Color.b = 0;
        m_Color.a = 0;
        m_bInset = true;
        return true;
    }

    bool bHasInset = false;
    bool bHasColor = false;
    bool bHasLengths = false;
    bool bHasFill = false;
    while (true) {
        pszValue = SkipStyleWhitespace(pszValue);
        if (!bHasInset && !_V_strnicmp_fast(pszValue, "inset", 5)) {
            bHasInset = true;
            m_bSet = true;
            pszValue += 5;
            pszValue = SkipStyleWhitespace(pszValue);
        }
        if (!bHasFill && !_V_strnicmp_fast(pszValue, "fill", 4)) {
            bHasFill = true;
            m_bFill = true;
            pszValue += 4;
            continue;
        }
        if (!bHasColor && BParseBorderColor(&m_Color, pszValue, &pszValue)) {
            bHasColor = true;
            continue;
        }
        if (bHasLengths) {
            break;
        }
        bHasLengths = true;
        if (!CStyleLength::BParseLength(&m_HorizOffset, pszValue, &pszValue, 1.0f) ||
            !CStyleLength::BParseLength(&m_VertOffset, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        CStyleLength::BParseLength(&m_BlurRadius, pszValue, &pszValue, 1.0f);
        CStyleLength::BParseLength(&m_SpreadDistance, pszValue, &pszValue, 1.0f);
    }
    m_bInset = true;
    return true;
}

} // namespace panorama
