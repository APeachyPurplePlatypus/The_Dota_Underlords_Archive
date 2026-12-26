// src: client.dll:0xb391d0 (344 B; function name inferred from the accepted keyword set), str "left" @ 0xe7f630, "center" @ 0xd198b0, "middle" @ 0xcc4188, "right" @ 0xd10610,
//      "center_nopixelsnap" @ 0xcc4190; imp:tier0.dll!_V_strcspn, _V_strncpy, V_stricmp_fast
#include <stdint.h>
#include <stddef.h>
// Area recipe: panorama. Same shape as BParseVerticalAlign (0xb3c190_BParseVerticalAlign.cpp), own keyword set; one parser per source file. The whitespace skip is inlined in the shipped code.

extern "C" __declspec(dllimport) size_t _V_strcspn(const char* pszString, const char* pszCharSet); // src: imp:tier0.dll!_V_strcspn
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);      // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);    // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

static bool IsStyleWhitespace(char c) {
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

static const char* SkipStyleWhitespaceInline(const char* psz) {
    while (IsStyleWhitespace(*psz)) {
        ++psz;
    }
    return psz;
}

// src: client.dll:0xb391d0
bool BParseHorizontalAlign(uint8_t* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    size_t nLen = _V_strcspn(pszText, " ,)(;");
    if (static_cast<int>(nLen) + 1 > 128) {
        return false;
    }
    char szToken[128];
    _V_strncpy(szToken, pszText, static_cast<int>(nLen) + 1);
    const char* pszEnd = pszText + static_cast<int>(nLen);
    if (V_stricmp_fast(szToken, "left") == 0) {
        *pOut = 1;
    } else if (V_stricmp_fast(szToken, "center") == 0 || V_stricmp_fast(szToken, "middle") == 0) {
        *pOut = 2;
    } else if (V_stricmp_fast(szToken, "right") == 0) {
        *pOut = 3;
    } else if (V_stricmp_fast(szToken, "center_nopixelsnap") == 0) {
        *pOut = 4;
    } else {
        return false;
    }
    if (ppEnd) {
        *ppEnd = pszEnd;
    }
    return true;
}

} // namespace panorama
