// src: STL std::sort instantiation in client.dll using tier0 V_stricmp_fast:
//      client.dll:0x1967b0 (757 B, 6ch _Guess_median_unchecked) + 0x195f50 (599 B _Partition_by_median_guess_unchecked)
//      + caller 0x194740 (_Sort_unchecked).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszFirst, const char* pszSecond);

struct SortNamedId16 {
    uint32_t m_nId;       // +0x00
    uint32_t m_nFlags;    // +0x04
    const char* m_pszKey; // +0x08
};
static_assert(sizeof(SortNamedId16) == 0x10, "SortNamedId16 size");

struct SortNamedId16Less {
    bool operator()(const SortNamedId16& a, const SortNamedId16& b) const {
        int nCmp = V_stricmp_fast(a.m_pszKey, b.m_pszKey);
        if (nCmp < 0) {
            return true;
        }
        if (nCmp > 0) {
            return false;
        }
        return a.m_nId < b.m_nId;
    }
};

void ForceSortNamedId16(SortNamedId16* pFirst, SortNamedId16* pLast) {
    std::sort(pFirst, pLast, SortNamedId16Less{});
}
