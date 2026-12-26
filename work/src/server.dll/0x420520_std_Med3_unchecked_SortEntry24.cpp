// src: STL std::_Med3_unchecked<SortEntry24*, SortEntry24Less>;
//      server.dll:0x420520 (401 B), twin client.dll:0x2f63c0 (401 B) = 802 B.
//      Called by server.dll:0x41f190 (_Partition_by_median_guess_unchecked) / 0x419ec0 (_Sort_unchecked);
//      24-byte element { int32_t +0x00, int32_t priority +0x04, float dist +0x08, Vector pos +0x0c }
//      with SDK Vector::operator= (SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib/vector.h"

// src: guess - 24-byte prioritized spatial sort record (matches _Pop_heap_hole_by_index at server.dll:0x420340)
struct SortEntry24 {
    int32_t m_nId;       // +0x00
    int32_t m_nPriority; // +0x04
    float m_flDist;      // +0x08
    Vector m_vPos;       // +0x0c
};
static_assert(offsetof(SortEntry24, m_nPriority) == 0x04, "m_nPriority");
static_assert(offsetof(SortEntry24, m_flDist) == 0x08, "m_flDist");
static_assert(offsetof(SortEntry24, m_vPos) == 0x0c, "m_vPos");
static_assert(sizeof(SortEntry24) == 0x18, "SortEntry24 size");

// src: guess - comparator ordering by (m_nPriority, m_flDist)
struct SortEntry24Less {
    bool operator()(const SortEntry24& a, const SortEntry24& b) const {
        if (a.m_nPriority != b.m_nPriority) {
            return a.m_nPriority < b.m_nPriority;
        }
        return a.m_flDist < b.m_flDist;
    }
};

template void std::_Med3_unchecked<SortEntry24*, SortEntry24Less>(
    SortEntry24*, SortEntry24*, SortEntry24*, SortEntry24Less);
