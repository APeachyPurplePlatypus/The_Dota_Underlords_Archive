// Area recipe: panorama (14.29.30037, --profile valve, no extra flags).
// src: client.dll:0xb3c190 (344 B), str "top" @ 0xe8c134, "center" @ 0xd198b0, "middle" @ 0xcc4188, "bottom" @ 0xe8c2a4,
//      "center_nopixelsnap" @ 0xcc4190; imp:tier0.dll!_V_strcspn, _V_strncpy, V_stricmp_fast
#include <stdint.h>
#include <stddef.h>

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

// src: client.dll:0xb39330 (208 B)
bool BParseStyleToken(char* pszOut, int nOutSize, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    int nLen = static_cast<int>(_V_strcspn(pszText, " ,)(;"));
    if (nOutSize < nLen + 1) {
        return false;
    }
    _V_strncpy(pszOut, pszText, nLen + 1);
    if (ppEnd) {
        *ppEnd = pszText + nLen;
    }
    return true;
}

}
