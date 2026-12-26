// src: STL std::_Sort_unchecked<SortEntry32*, bool(*)(const SortEntry32&, const SortEntry32&)>;
//      server.dll:0x771070 (1,118 B, x2 = 2,236 B), callee 0x773ff0 (_Partition_by_median_guess_unchecked).
//      (Stride 0x20 trivially copyable struct, plain function-pointer comparator from caller 0x746b9d.)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortEntry32 {
    uint64_t m_ullField00;
    uint64_t m_ullField08;
    uint64_t m_ullField10;
    uint64_t m_ullField18;
};
static_assert(sizeof(SortEntry32) == 0x20, "SortEntry32 size");

using SortEntry32LessFn = bool (*)(const SortEntry32&, const SortEntry32&);

void ForceSortEntry32(SortEntry32* pFirst, SortEntry32* pLast, SortEntry32LessFn pfnLess) {
    std::sort(pFirst, pLast, pfnLess);
}
