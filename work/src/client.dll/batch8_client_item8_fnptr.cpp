// src: STL std::sort instantiation in client.dll (with member std::swap ADL overload):
//      client.dll:0x1963b0 (511 B, 6ch _Guess_median_unchecked) + 0x1950a0 (490 B _Partition_by_median_guess_unchecked)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortItem8 {
    uint64_t m_ullValue;
};
static_assert(sizeof(SortItem8) == 0x08, "SortItem8 size");

inline void swap(SortItem8& lhs, SortItem8& rhs) {
    std::swap(lhs.m_ullValue, rhs.m_ullValue);
}

typedef bool (*SortItem8LessFn)(const SortItem8&, const SortItem8&);

void ForceSortItem8(SortItem8* pFirst, SortItem8* pLast, SortItem8LessFn pfnLess) {
    std::sort(pFirst, pLast, pfnLess);
}
