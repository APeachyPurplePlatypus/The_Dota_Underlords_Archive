// src: disasm (server.dll:0x1f3ae0..0x1f3c87, 423 B, 3 CHAININFO chunks);
//      explicit instantiation of CUtlVector<WeightedIntList_t>::operator=().

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x28-byte entry with three 32-bit header fields and a CUtlVector<int32_t> at +0x10
struct WeightedIntList_t {
    int32_t m_nKeyA;
    int32_t m_nKeyB;
    int32_t m_nKeyC;
    CUtlVector<int32_t> m_vecValues;
};
static_assert(sizeof(WeightedIntList_t) == 0x28, "WeightedIntList_t size");

extern template int CUtlVector<int32_t>::InsertMultipleBefore(int, int);
extern template int CUtlVector<WeightedIntList_t>::InsertMultipleBefore(int, int);

template CUtlVector<WeightedIntList_t>& CUtlVector<WeightedIntList_t>::operator=(const CUtlVector<WeightedIntList_t>&);
