// src: STL std::sort instantiation in server.dll tier1 domain:
//      server.dll:0xba5770 (_Guess_median_unchecked) + 0xba5a20 (1,019 B _Sort_unchecked)
// Canonical tier1 recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortFloatKey32 {
    float m_flKey;       // +0x00
    uint32_t m_nTag;     // +0x04
    uint64_t m_ullData0; // +0x08
    uint64_t m_ullData1; // +0x10
    uint64_t m_ullData2; // +0x18

    bool operator<(const SortFloatKey32& other) const {
        return m_flKey < other.m_flKey;
    }
};
static_assert(sizeof(SortFloatKey32) == 0x20, "SortFloatKey32 size");

void ForceSortFloatKey32(SortFloatKey32* pFirst, SortFloatKey32* pLast) {
    std::sort(pFirst, pLast);
}
