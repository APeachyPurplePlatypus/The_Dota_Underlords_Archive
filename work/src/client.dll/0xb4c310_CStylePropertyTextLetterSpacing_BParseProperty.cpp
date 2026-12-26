// src: RTTI (.?AVCStylePropertyTextLetterSpacing@panorama@@, client.dll:0xb4c310, 131 B);
//      str "normal" @ 0xd72298; imp:tier0.dll!_V_strnicmp_fast; CRT roundf @ 0xc4e140.
// Uses shared source2/panorama_style_border.h (SkipStyleWhitespace @ 0xb3ddd0).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_border.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
}

namespace panorama {

extern bool FUN_b3a190(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a190

class CStylePropertyTextLetterSpacingParse : public CStyleProperty {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb4c310 (131 B)

    int32_t m_nSpacing; // +0x10 (cvttss2si of roundf; panorama_style_props_p19.h had float)
    bool m_bSet;        // +0x14
};
static_assert(offsetof(CStylePropertyTextLetterSpacingParse, m_bSet) == 0x14, "m_bSet");
static_assert(sizeof(CStylePropertyTextLetterSpacingParse) == 0x18, "size");

// client.dll:0xb4c310 (131 B)
bool CStylePropertyTextLetterSpacingParse::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* psz = SkipStyleWhitespace(pszValue);
    bool bParsed;
    if (_V_strnicmp_fast(psz, "normal", 7) == 0) {
        m_nSpacing = 0;
        bParsed = true;
    } else {
        float flVal;
        bParsed = FUN_b3a190(&flVal, psz, nullptr);
        m_nSpacing = static_cast<int32_t>(roundf(flVal));
    }
    if (bParsed) {
        m_bSet = true;
    }
    return bParsed;
}

} // namespace panorama
