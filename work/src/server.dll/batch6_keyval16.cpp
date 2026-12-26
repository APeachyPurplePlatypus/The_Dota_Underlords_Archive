// src: STL std::sort / std::_Guess_median_unchecked for KeyVal16 with self-swap guard:
//      server.dll:0xa53650 (762 B, 5 chunks, exact-refs 0/0; caller 0xa504d0)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortKeyVal16Guarded {
    uint32_t m_nId;    // +0x00
    uint64_t m_ullKey; // +0x08
};
static_assert(offsetof(SortKeyVal16Guarded, m_ullKey) == 0x08, "m_ullKey");
static_assert(sizeof(SortKeyVal16Guarded) == 0x10, "SortKeyVal16Guarded size");

inline void swap(SortKeyVal16Guarded& lhs, SortKeyVal16Guarded& rhs) {
    if (&lhs != &rhs) {
        std::swap(lhs.m_nId, rhs.m_nId);
        std::swap(lhs.m_ullKey, rhs.m_ullKey);
    }
}

struct SortKeyVal16GuardedLess {
    bool operator()(const SortKeyVal16Guarded& lhs, const SortKeyVal16Guarded& rhs) const {
        return lhs.m_ullKey < rhs.m_ullKey;
    }
};

void ForceSortKeyVal16Guarded(SortKeyVal16Guarded* pFirst, SortKeyVal16Guarded* pLast) {
    std::sort(pFirst, pLast, SortKeyVal16GuardedLess{});
}
