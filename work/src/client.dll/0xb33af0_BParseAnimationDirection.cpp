// Area recipe: panorama (14.29.30037, --profile valve, no extra flags).
// src: client.dll:0xb3c190 (344 B), str "top" @ 0xe8c134, "center" @ 0xd198b0, "middle" @ 0xcc4188, "bottom" @ 0xe8c2a4,
//      "center_nopixelsnap" @ 0xcc4190; imp:tier0.dll!_V_strcspn, _V_strncpy, V_stricmp_fast
#include <stdint.h>
#include <stddef.h>
#include <string.h>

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

// src: client.dll:0xb33af0 (animation-direction keywords; name inferred from the accepted keyword set)
bool BParseAnimationDirection(uint8_t* pOut, const char* pszText, const char** ppEnd) {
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
    if (strcmp(szToken, "normal") == 0) {
        *pOut = 1;
        return true;
    }
    if (strcmp(szToken, "alternate") == 0) {
        *pOut = 2;
        return true;
    }
    if (strcmp(szToken, "reverse") == 0) {
        *pOut = 3;
        return true;
    }
    if (strcmp(szToken, "alternate-reverse") == 0) {
        *pOut = 4;
        return true;
    }
    return false;
}

}
