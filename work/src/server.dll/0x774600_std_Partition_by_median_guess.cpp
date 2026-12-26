// src: STL std::_Partition_by_median_guess_unchecked<int*, SortByFloatKey>;
//      server.dll:0x774600 (928 B, 264 insns), twin client.dll:0x72cba0 (928 B) = 1,856 B.
//      (Stride 0x48, float sort key at +0x2c, records pointer at pred+0x08 from disasm 0x77464e..0x774689.)
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortEntry48 {
    uint64_t m_ullField00; // +0x00
    uint64_t m_ullField08; // +0x08
    uint64_t m_ullField10; // +0x10
    uint64_t m_ullField18; // +0x18
    uint64_t m_ullField20; // +0x20
    uint32_t m_nField28;   // +0x28
    float m_flSortKey;     // +0x2c
    uint64_t m_ullField30; // +0x30
    uint64_t m_ullField38; // +0x38
    uint64_t m_ullField40; // +0x40
};
static_assert(offsetof(SortEntry48, m_flSortKey) == 0x2c, "m_flSortKey");
static_assert(sizeof(SortEntry48) == 0x48, "SortEntry48 size");

struct SortByFloatKey {
    void* m_pContext;                // +0x00
    const SortEntry48* m_pEntries;   // +0x08

    bool operator()(int nLeft, int nRight) const {
        return m_pEntries[nLeft].m_flSortKey < m_pEntries[nRight].m_flSortKey;
    }
};

void ForceSortPartitionInstantiation(int* pFirst, int* pLast, SortByFloatKey pred) {
    std::sort(pFirst, pLast, pred);
}
