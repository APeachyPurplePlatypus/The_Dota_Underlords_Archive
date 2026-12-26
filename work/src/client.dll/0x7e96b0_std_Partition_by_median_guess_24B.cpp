// src: guess - MSVC <algorithm> std::_Partition_by_median_guess_unchecked (client.dll:0x7e96b0, 568 B)
//      with stateless lambda comparator on 24-byte element sorted by int32_t at +0x10;
//      callee client.dll:0x7e9bb0 (_Guess_median_unchecked) matched in batch7_client_stl_sort.cpp.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include <algorithm>
#include <stddef.h>
#include <stdint.h>
#include <utility>

// src: guess - 24-byte sort record keyed on signed int32_t at +0x10 (matches client.dll:0x7e96b0 / 0x7e9bb0)
struct SortEntry24Key10 {
    uint64_t m_ullData0; // +0x00
    uint64_t m_ullData1; // +0x08
    int32_t m_nKey;      // +0x10
    int32_t m_nTail;     // +0x14
};
static_assert(sizeof(SortEntry24Key10) == 0x18, "SortEntry24Key10 size");
static_assert(offsetof(SortEntry24Key10, m_nKey) == 0x10, "SortEntry24Key10::m_nKey offset");

static auto kSortEntry24Key10Less = [](const SortEntry24Key10& lhs, const SortEntry24Key10& rhs) {
    return lhs.m_nKey < rhs.m_nKey;
};

template std::pair<SortEntry24Key10*, SortEntry24Key10*>
std::_Partition_by_median_guess_unchecked<SortEntry24Key10*, decltype(kSortEntry24Key10Less)>(
    SortEntry24Key10*, SortEntry24Key10*, decltype(kSortEntry24Key10Less));
