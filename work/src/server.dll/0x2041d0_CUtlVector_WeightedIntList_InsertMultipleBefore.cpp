// src: disasm (server.dll:0x2041d0..0x20432f, 351 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<WeightedIntList_t>::InsertMultipleBefore(int, int).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x28-byte entry with three 32-bit header fields and a CUtlVector<int32_t> at +0x10
struct WeightedIntList_t {
    int32_t m_nKeyA;
    int32_t m_nKeyB = 0;
    int32_t m_nKeyC = 0;
    CUtlVector<int32_t> m_vecValues;
};
static_assert(sizeof(WeightedIntList_t) == 0x28, "WeightedIntList_t size");

template int CUtlVector<WeightedIntList_t>::InsertMultipleBefore(int, int);
