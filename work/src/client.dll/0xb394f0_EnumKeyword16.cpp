// src: client.dll:0xb394f0 (236 B), panorama style keyword parser; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast
#include <stdint.h>
#include <stddef.h>
// Area recipe: panorama (14.29.30037, --profile valve, /fp:fast). The whitespace skip is inlined in the shipped code.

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

struct StyleEnumValue16 {
    uint16_t value;
    StyleEnumValue16() : value(0xffff) {}
    StyleEnumValue16(const StyleEnumValue16& o) : value(o.value) {}
};
StyleEnumValue16 FUN_aff4f0(const char* pszName); // src: client.dll:0xaff4f0

// src: client.dll:0xb394f0 (236 B); guess: 16-bit value keyword parser
bool BParseEnumKeyword16(uint16_t* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    int nLen = static_cast<int>(_V_strcspn(pszText, " ,)(;"));
    if (nLen + 1 > 128) {
        return false;
    }
    char szToken[128];
    _V_strncpy(szToken, pszText, nLen + 1);
    if (ppEnd) {
        *ppEnd = pszText + nLen;
    }
    *pOut = FUN_aff4f0(szToken).value;
    return true;
}

}
