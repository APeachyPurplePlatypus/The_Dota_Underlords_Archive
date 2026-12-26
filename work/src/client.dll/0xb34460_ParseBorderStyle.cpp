// src: client.dll:0xb34460 (240 B), panorama style keyword parser; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast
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

extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int count); // src: imp:tier0.dll!_V_strnicmp_fast

// src: client.dll:0xb34460 (240 B); guess: border-style keyword parser (none/solid), str "none" @ 0xd1bf00, "solid" @ 0xe80ebc
bool BParseBorderStyle(uint8_t* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    if (_V_strnicmp_fast(pszText, "none", 4) == 0) {
        *pOut = 0;
        if (ppEnd) {
            *ppEnd = pszText + 4;
        }
        return true;
    }
    if (_V_strnicmp_fast(pszText, "solid", 5) == 0) {
        *pOut = 1;
        if (ppEnd) {
            *ppEnd = pszText + 5;
        }
        return true;
    }
    return false;
}

}
