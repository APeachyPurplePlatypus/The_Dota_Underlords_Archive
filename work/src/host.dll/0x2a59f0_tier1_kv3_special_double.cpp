// src: Source 2 tier1/keyvalues3_text.cpp special double parsers ("nan", "inf", "+inf", "-inf") (verified via host.dll:0x2a59f0 & 0x2a6b50, server.dll:0xbfb010 & 0xbfc220, client.dll:0xc1ef80 & 0xc20200 3-DLL mirrors)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits>

static inline int AsciiToLower(char c) {
    return (c >= 'A' && c <= 'Z') ? (c + 32) : c;
}

static inline bool RangeEqualsIgnoreCase(const char* pStart, const char* pEnd, const char* pStr) {
    if (!pStart || !pEnd) {
        return false;
    }
    const char* p = pStart;
    while (p != pEnd) {
        char c2 = *pStr;
        if (!c2) {
            return false;
        }
        if (AsciiToLower(*p) != AsciiToLower(c2)) {
            return false;
        }
        pStr++;
        p++;
    }
    return *pStr == '\0';
}

static inline bool ParseSpecialDoubleRange(const char* pStart, const char* pEnd, double* pOut) {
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

struct CStringRange {
    void* m_pReserved0;
    void* m_pReserved1;
    const char* m_pStart;
    const char* m_pEnd;

    bool ParseSpecialDouble(double* pOut) const;
};

static_assert(offsetof(CStringRange, m_pStart) == 0x10, "CStringRange::m_pStart offset");
static_assert(offsetof(CStringRange, m_pEnd) == 0x18, "CStringRange::m_pEnd offset");

// host.dll:0x2a59f0 (534 B), server.dll:0xbfb010 (534 B), client.dll:0xc1ef80 (534 B)
bool CStringRange::ParseSpecialDouble(double* pOut) const {
    return ParseSpecialDoubleRange(m_pStart, m_pEnd, pOut);
}

// host.dll:0x2a6b50 (534 B), server.dll:0xbfc220 (534 B), client.dll:0xc20200 (534 B)
bool ParseSpecialDoubleString(const char* pStr, double* pOut) {
    return ParseSpecialDoubleRange(pStr, pStr + static_cast<int>(strlen(pStr)), pOut);
}
