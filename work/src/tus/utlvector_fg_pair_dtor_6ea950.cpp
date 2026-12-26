// src: guess - destructor for a struct with two CUtlVectorFixedGrowable<T, 8> members
//      (server.dll:0x6ea950 / client.dll:0x5dde10, 310 B x2 = 620 B; caller stride 0x560).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

struct alignas(16) CUtlVectorPairElemA {
    double m_aValues[12];
};
static_assert(sizeof(CUtlVectorPairElemA) == 0x60, "CUtlVectorPairElemA size");
static_assert(alignof(CUtlVectorPairElemA) == 0x10, "CUtlVectorPairElemA align");

struct CUtlVectorPairElemB {
    double m_aValues[8];
};
static_assert(sizeof(CUtlVectorPairElemB) == 0x40, "CUtlVectorPairElemB size");

typedef CUtlVectorKV3<CUtlVectorPairElemA, CUtlMemoryFixedGrowableKV3<CUtlVectorPairElemA, 8>> FixedVecA8;
typedef CUtlVectorKV3<CUtlVectorPairElemB, CUtlMemoryFixedGrowableKV3<CUtlVectorPairElemB, 8>> FixedVecB8;

struct CUtlVectorFixedGrowablePair8 {
    FixedVecA8 m_VecA; // +0x000..+0x320
    FixedVecB8 m_VecB; // +0x320..+0x538
};
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecA.m_Memory.m_pMemory) == 0x010, "m_VecA.m_pMemory");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecA.m_Memory.m_nAllocationCount) == 0x018, "m_VecA.m_nAllocationCount");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecA.m_Memory.m_nGrowSize) == 0x01c, "m_VecA.m_nGrowSize");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecA.m_Memory.m_pFixedMemory) == 0x020, "m_VecA.m_pFixedMemory");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecB) == 0x320, "m_VecB");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecB.m_Memory.m_pMemory) == 0x328, "m_VecB.m_pMemory");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecB.m_Memory.m_nAllocationCount) == 0x330, "m_VecB.m_nAllocationCount");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecB.m_Memory.m_nGrowSize) == 0x334, "m_VecB.m_nGrowSize");
static_assert(offsetof(CUtlVectorFixedGrowablePair8, m_VecB.m_Memory.m_pFixedMemory) == 0x338, "m_VecB.m_pFixedMemory");

void DestroyUtlVectorFixedGrowablePair8(CUtlVectorFixedGrowablePair8* pObj) {
    pObj->~CUtlVectorFixedGrowablePair8();
}
