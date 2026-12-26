// src: imp:tier0.dll!V_stricmp_fast; disasm client.dll:0x3272f0 (180 B), server.dll twins.
// src: guess - CStringIntPairComparator::Compare (case-insensitive string then signed int three-way compare).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

struct StringIntPair_t {
    int32_t m_nKey;     // +0x00
    const char* m_psz;  // +0x08

    const char* Get() const { return m_psz ? m_psz : ""; }

    bool operator<(const StringIntPair_t& rhs) const {
        int cmp = V_stricmp_fast(Get(), rhs.Get());
        if (cmp < 0) {
            return true;
        }
        if (cmp > 0) {
            return false;
        }
        return m_nKey < rhs.m_nKey;
    }
};

class CStringIntPairComparator {
public:
    virtual int Compare(const StringIntPair_t& lhs, const StringIntPair_t& rhs); // src: guess - client.dll:0x3272f0
};

// client.dll:0x3272f0 (180 B)
int CStringIntPairComparator::Compare(const StringIntPair_t& lhs, const StringIntPair_t& rhs) {
    if (lhs < rhs) {
        return -1;
    }
    if (rhs < lhs) {
        return 1;
    }
    return 0;
}
