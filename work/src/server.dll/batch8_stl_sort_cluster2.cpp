// src: STL std::sort instantiation in server.dll:
//      server.dll:0xa54370 (869 B _Partition_by_median_guess_unchecked) + 0xa51910 (787 B _Sort_unchecked)
//      8-byte {float m_flKey; float m_flValue;} sorted ascending by m_flKey.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

struct SortFloatPair8 {
    float m_flKey;   // +0x00
    float m_flValue; // +0x04

    bool operator<(const SortFloatPair8& other) const {
        return m_flKey < other.m_flKey;
    }
};
static_assert(sizeof(SortFloatPair8) == 0x08, "SortFloatPair8 size");

void ForceSortFloatPair8(SortFloatPair8* pFirst, SortFloatPair8* pLast) {
    std::sort(pFirst, pLast);
}
