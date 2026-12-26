// src: client.dll:0xb3a4a0 (192 B), panorama style keyword parser; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast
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

bool FUN_b3a3c0(float* pOut, const char* pszText, unsigned int nNumLen, unsigned int nTotalLen, const char** ppEnd); // src: client.dll:0xb3a3c0

// src: client.dll:0xb3a4a0 (192 B); guess: percent length parser ("<n>%"), str " ,);" @ 0xcc3eb4
bool BParsePercent(float* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespaceInline(pszText);
    int nLen = static_cast<int>(_V_strcspn(pszText, " ,);"));
    if (nLen != 0 && pszText[nLen - 1] == '%') {
        return FUN_b3a3c0(pOut, pszText, nLen - 1, nLen, ppEnd);
    }
    return false;
}

}
