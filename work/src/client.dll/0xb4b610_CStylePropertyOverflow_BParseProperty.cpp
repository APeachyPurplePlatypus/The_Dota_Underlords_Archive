// src: RTTI (.?AVCStylePropertyOverflow@panorama@@, client.dll:0xb4b610, 414 B);
//      str "squish", "clip", "scroll", "noclip"; imp (tier0.dll!V_stricmp_fast);
//      uses shared source2/panorama_style_props_p19.h & source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
}

namespace panorama {

extern bool BReadStyleToken(char* pszOut, int nOutSize, const char* pszText, const char** ppEnd); // src: client.dll:0xb39330

static bool BParseOverflowMode(uint8_t* pOut, const char* pszText, const char*& pszEnd) {
    char szToken[128];
    if (!BReadStyleToken(szToken, sizeof(szToken), pszText, &pszEnd)) {
        return false;
    }
    if (!V_stricmp_fast(szToken, "squish")) {
        *pOut = 0;
        return true;
    }
    if (!V_stricmp_fast(szToken, "clip")) {
        *pOut = 1;
        return true;
    }
    if (!V_stricmp_fast(szToken, "scroll")) {
        *pOut = 2;
        return true;
    }
    if (!V_stricmp_fast(szToken, "noclip")) {
        *pOut = 3;
        return true;
    }
    return false;
}

class CStylePropertyOverflowOps : public CStylePropertyOverflow {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: guess - parses horizontal/vertical overflow modes (client.dll:0xb4b610, 414 B)
};

// client.dll:0xb4b610 (414 B)
bool CStylePropertyOverflowOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* pszCur = pszValue;
    if (!BParseOverflowMode(&m_eHorizontal, pszCur, pszCur)) {
        return false;
    }
    const char* pszNext = SkipStyleWhitespace(pszCur);
    if (*pszNext == '\0') {
        m_eVertical = m_eHorizontal;
        m_bScroll = true;
        return true;
    }
    pszCur = pszNext;
    if (!BParseOverflowMode(&m_eVertical, pszCur, pszCur)) {
        return false;
    }
    m_bScroll = true;
    return true;
}

} // namespace panorama
