// src: STL std::sort instantiation in client.dll:
//      client.dll:0x7e7680 (1,183 B _Sort_unchecked) + 0x7e9ee0 (leaf _Guess_median_unchecked)
//      16-byte {uint64_t m_ullData0; int32_t m_nKey; int32_t m_nTail;} sorted ascending by m_nKey.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortEntry16Key08 {
    uint64_t m_ullData0; // +0x00
    int32_t m_nKey;      // +0x08
    int32_t m_nTail;     // +0x0c

    bool operator<(const SortEntry16Key08& other) const {
        return m_nKey < other.m_nKey;
    }
};
static_assert(sizeof(SortEntry16Key08) == 0x10, "SortEntry16Key08 size");

void ForceSortEntry16Key08(SortEntry16Key08* pFirst, SortEntry16Key08* pLast) {
    std::sort(pFirst, pLast);
}
