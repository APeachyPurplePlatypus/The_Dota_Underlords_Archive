// src: RTTI (.?AVCStylePropertyImageShadow@panorama@@, client.dll:0xb49b20, 329 B);
//      str "none" @ 0xd1bf00; imp (tier0.dll!_V_strnicmp_fast);
//      uses shared source2/panorama_style_border.h & source2/panorama_style_opacitymask.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_opacitymask.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: tier0.dll!_V_strnicmp_fast
}

namespace panorama {

class CStylePropertyImageShadow : public CStyleProperty {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: guess - parses image-shadow color/lengths/strength (client.dll:0xb49b20, 329 B)

    bool m_bSet;                // +0x10
    CStyleLength m_HorizOffset; // +0x14
    CStyleLength m_VertOffset;  // +0x1c
    CStyleLength m_BlurRadius;  // +0x24
    float m_flStrength;         // +0x2c
    CStyleColor m_Color;        // +0x30
};
static_assert(offsetof(CStylePropertyImageShadow, m_HorizOffset) == 0x14, "CStylePropertyImageShadow::m_HorizOffset");
static_assert(offsetof(CStylePropertyImageShadow, m_VertOffset) == 0x1c, "CStylePropertyImageShadow::m_VertOffset");
static_assert(offsetof(CStylePropertyImageShadow, m_BlurRadius) == 0x24, "CStylePropertyImageShadow::m_BlurRadius");
static_assert(offsetof(CStylePropertyImageShadow, m_flStrength) == 0x2c, "CStylePropertyImageShadow::m_flStrength");
static_assert(offsetof(CStylePropertyImageShadow, m_Color) == 0x30, "CStylePropertyImageShadow::m_Color");
static_assert(sizeof(CStylePropertyImageShadow) == 0x38, "CStylePropertyImageShadow size");

// client.dll:0xb49b20 (329 B)
bool CStylePropertyImageShadow::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (!_V_strnicmp_fast(pszValue, "none", 4)) {
        m_BlurRadius.m_flValue = 0.0f;
        m_BlurRadius.m_eUnits = 1;
        m_HorizOffset.m_flValue = 0.0f;
        m_HorizOffset.m_eUnits = 1;
        m_VertOffset.m_flValue = 0.0f;
        m_VertOffset.m_eUnits = 1;
        m_bSet = true;
        m_flStrength = 1.0f;
        m_Color.r = 0;
        m_Color.g = 0;
        m_Color.b = 0;
        m_Color.a = 0;
        return true;
    }

    bool bHasColor = false;
    bool bHasLengths = false;
    while (true) {
        pszValue = SkipStyleWhitespace(pszValue);
        if (!bHasColor && BParseBorderColor(&m_Color, pszValue, &pszValue)) {
            bHasColor = true;
            pszValue = SkipStyleWhitespace(pszValue);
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
        BParseStyleFloat(&m_flStrength, pszValue, &pszValue);
    }
    m_bSet = true;
    return true;
}

} // namespace panorama
