// src: client.dll:0xb39b00 (1668 B), str "fill-parent-flow" @ 0xcc3ec8, "fit-children" @ 0xcc3ee0,
//      "height-percentage" @ 0xcc3ef0, "width-percentage" @ 0xcc3f08, " ,);" @ 0xcc3eb4,
//      imp:tier0.dll!_V_strnicmp_fast, _V_strcspn, _V_strncpy, V_atof.
//      Calls FUN_b39670 (client.dll:0xb39670). Uses exact IsStyleWhitespace/BIsStyleNumber helpers
//      verified in sibling 0xb3a190_ParsePixelLength.cpp and 0xb3a3c0_FUN_b3a3c0_ParseStyleNumber.cpp.
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)

#include <float.h>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int nCount); // src: imp:tier0.dll!_V_strnicmp_fast
extern "C" __declspec(dllimport) size_t _V_strcspn(const char* pszString, const char* pszCharSet); // src: imp:tier0.dll!_V_strcspn
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);      // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) double V_atof(const char* psz);                                   // src: imp:tier0.dll!V_atof

namespace panorama {

// guess: CUILength layout (float value + enum unit type)
struct CUILength {
    float m_flValue;
    int32_t m_eType;
};

static inline bool IsStyleWhitespace(char c) {
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

// forceinline: shipped client.dll:0xb39b00 inlines all 8 whitespace skip jump-table loops (0xb3a044..0xb3a184)
static __forceinline const char* SkipStyleWhitespace(const char* psz) {
    while (IsStyleWhitespace(*psz)) {
        ++psz;
    }
    return psz;
}

static inline bool BIsStyleNumber(const char* pszNumber) {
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

// client.dll:0xb39670
bool FUN_b39670(CUILength* pOut, const char* pszText, const char** ppEnd);

// client.dll:0xb39b00 (1668 B)
// src: guess - BParseUILength (parses px/%/auto/fill-parent-flow/fit-children/height-percentage/width-percentage)
bool BParseUILength(CUILength* pOut, const char* pszText, const char** ppEnd) {
    pszText = SkipStyleWhitespace(pszText);
    if (FUN_b39670(pOut, pszText, ppEnd)) {
        return true;
    }

    if (_V_strnicmp_fast(pszText, "fill-parent-flow", 16) == 0) {
        pszText = SkipStyleWhitespace(pszText + 16);
        if (*pszText != '(') {
            return false;
        }
        pszText = SkipStyleWhitespace(pszText + 1);
        int nLen = static_cast<int>(_V_strcspn(pszText, " ,);"));
        unsigned int unLen = static_cast<unsigned int>(nLen);
        if (unLen > 31) {
            return false;
        }
        char szNumber[32];
        _V_strncpy(szNumber, pszText, unLen + 1);
        if (!BIsStyleNumber(szNumber)) {
            return false;
        }
        float flVal = static_cast<float>(V_atof(szNumber));
        const char* pAfter = SkipStyleWhitespace(pszText + unLen);
        if (*pAfter != ')') {
            return false;
        }
        const char* const& pEnd = (++pAfter);
                    if (ppEnd) { *ppEnd = pEnd; }
        pOut->m_flValue = flVal;
        pOut->m_eType = 4;
        return true;
    }

    if (_V_strnicmp_fast(pszText, "fit-children", 12) == 0) {
        const char* const& pEnd = (pszText += 12);
        if (ppEnd) { *ppEnd = pEnd; }
        pOut->m_flValue = FLT_MAX;
        pOut->m_eType = 3;
        return true;
    }

    if (_V_strnicmp_fast(pszText, "height-percentage", 17) == 0) {
        pszText = SkipStyleWhitespace(pszText + 17);
        if (*pszText != '(') {
            return false;
        }
        pszText = SkipStyleWhitespace(pszText + 1);
        int nLen = static_cast<int>(_V_strcspn(pszText, " ,);"));
        if (nLen != 0 && pszText[nLen - 1] == '%' && static_cast<unsigned int>(nLen - 1) <= 31) {
            char szNumber[32];
            _V_strncpy(szNumber, pszText, nLen);
            if (BIsStyleNumber(szNumber)) {
                float flVal = static_cast<float>(V_atof(szNumber));
                const char* pAfter = SkipStyleWhitespace(pszText + static_cast<unsigned int>(nLen));
                if (*pAfter == ')') {
                    const char* const& pEnd = (++pAfter);
                    if (ppEnd) { *ppEnd = pEnd; }
                    pOut->m_flValue = flVal;
                    pOut->m_eType = 5;
                }
            }
        }
        return true;
    }

    if (_V_strnicmp_fast(pszText, "width-percentage", 16) == 0) {
        pszText = SkipStyleWhitespace(pszText + 16);
        if (*pszText != '(') {
            return false;
        }
        pszText = SkipStyleWhitespace(pszText + 1);
        int nLen = static_cast<int>(_V_strcspn(pszText, " ,);"));
        if (nLen != 0 && pszText[nLen - 1] == '%' && static_cast<unsigned int>(nLen - 1) <= 31) {
            char szNumber[32];
            _V_strncpy(szNumber, pszText, nLen);
            if (BIsStyleNumber(szNumber)) {
                float flVal = static_cast<float>(V_atof(szNumber));
                const char* pAfter = SkipStyleWhitespace(pszText + static_cast<unsigned int>(nLen));
                if (*pAfter == ')') {
                    const char* const& pEnd = (++pAfter);
                    if (ppEnd) { *ppEnd = pEnd; }
                    pOut->m_flValue = flVal;
                    pOut->m_eType = 6;
                }
            }
        }
        return true;
    }

    return false;
}

} // namespace panorama
