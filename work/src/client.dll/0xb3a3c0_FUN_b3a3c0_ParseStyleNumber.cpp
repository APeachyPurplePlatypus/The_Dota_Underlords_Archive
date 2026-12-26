// src: client.dll:0xb3a3c0 (216 B), panorama style number parser used by the "px" / "%" / "deg" parsers
//      (callers 0xb3a190, 0xb3a4a0, 0xb33a10 declare it as FUN_b3a3c0; inlined into 0xb39670 / 0xb39b00).
// Area recipe: panorama (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <stddef.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) double V_atof(const char* psz);                              // src: imp:tier0.dll!V_atof

namespace panorama {

// Accepts an optional leading '-', digits and at most one '.'.
static bool BIsStyleNumber(const char* pszNumber) {
    if (!*pszNumber) {
        return false;
    }
    const char* pch = pszNumber;
    if (*pch == '-') {
        ++pch;
    }
    bool bSeenDecimal = false;
    while (*pch) {
        if (*pch == '.') {
            if (bSeenDecimal) {
                return false;
            }
            bSeenDecimal = true;
            ++pch;
            continue;
        }
        if (*pch < '0' || *pch > '9') {
            return false;
        }
        ++pch;
    }
    return true;
}

// src: client.dll:0xb3a3c0; name unknown. Parses the first nNumLen characters of pszText as a number
// and reports pszText + nTotalLen (number plus unit suffix) as the end.
bool FUN_b3a3c0(float* pOut, const char* pszText, unsigned int nNumLen, unsigned int nTotalLen, const char** ppEnd) {
    if (nNumLen > 31) {
        return false;
    }
    char szNumber[32];
    _V_strncpy(szNumber, pszText, nNumLen + 1);
    if (!BIsStyleNumber(szNumber)) {
        return false;
    }
    *pOut = static_cast<float>(V_atof(szNumber));
    if (ppEnd) {
        *ppEnd = pszText + nTotalLen;
    }
    return true;
}

}
