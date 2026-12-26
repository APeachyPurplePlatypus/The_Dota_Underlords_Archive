// src: str "nan" / "inf" / "+inf" / "-inf" (server.dll:0xbfb010 + 0xbfc220, host.dll:0x2a59f0 + 0x2a6b50,
//      client.dll:0xc1ef80 + 0xc20200)
// tier1 utltextparser: CParserToken::TryParseSpecialDouble (declared in the shared kv3_textparser.h) and its
// C-string counterpart used by KeyValues3::SetDoubleFromString / SetFloatArrayFromString (named TryParseDouble
// as the recorded callers declare it in work/src/host.dll/kv3_core_common.h). Each function carries its own
// copy of the four case-insensitive compares; the two local helpers are inlined (their names are descriptive,
// not grounded). Recipe: tier1 area, 14.29.30037 valve /fp:fast.
#include <stddef.h>
#include <stdint.h>
#include <limits>
#include <string.h>
#include "../../include/source2/tier1/kv3_textparser.h" // CParserToken

static inline int AsciiToLower(char c) {
    return (c >= 'A' && c <= 'Z') ? (c + 32) : c;
}

static bool RangeEqualsIgnoreCase(const char* pStart, const char* pEnd, const char* psz) {
    if (!pStart || !pEnd) {
        return false;
    }
    const char* p = pStart;
    while (p != pEnd) {
        char c = *psz;
        if (!c) {
            return false;
        }
        if (AsciiToLower(*p) != AsciiToLower(c)) {
            return false;
        }
        ++psz;
        ++p;
    }
    return *psz == '\0';
}

// server.dll:0xbfb010 (534 B)
bool CParserToken::TryParseSpecialDouble(double* pOut) {
    const char* pStart = m_pStart;
    const char* pEnd = m_pEnd;
    if (pEnd - pStart < 3) {
        return false;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "nan")) {
        *pOut = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "inf") || RangeEqualsIgnoreCase(pStart, pEnd, "+inf")) {
        *pOut = std::numeric_limits<double>::infinity();
        return true;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "-inf")) {
        *pOut = -std::numeric_limits<double>::infinity();
        return true;
    }
    return false;
}

// server.dll:0xbfc220 (534 B)
bool TryParseDouble(const char* psz, double* pOut) {
    const char* pStart = psz;
    const char* pEnd = psz + static_cast<int>(strlen(psz));
    if (pEnd - pStart < 3) {
        return false;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "nan")) {
        *pOut = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "inf") || RangeEqualsIgnoreCase(pStart, pEnd, "+inf")) {
        *pOut = std::numeric_limits<double>::infinity();
        return true;
    }
    if (RangeEqualsIgnoreCase(pStart, pEnd, "-inf")) {
        *pOut = -std::numeric_limits<double>::infinity();
        return true;
    }
    return false;
}
