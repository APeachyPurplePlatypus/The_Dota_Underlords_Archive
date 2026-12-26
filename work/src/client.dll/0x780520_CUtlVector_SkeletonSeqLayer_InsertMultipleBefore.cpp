// src: disasm; client.dll:0x780520 (CUtlVector<SkeletonSeqLayer_t>::InsertMultipleBefore(int, int, const SkeletonSeqLayer_t*)
//      called from CSkeletonBoneSetupHelperSequenceSetup at client.dll:0x764d81)

#include <stdint.h>
#include "source2/tier1/utlvector.h"

// src: guess - 16-byte skeleton bone setup sequence entry (default hSequence=-1, cycle=0, weight=0, flags=3)
struct SkeletonSeqLayer_t {
    int32_t m_hSequence; // +0x00
    float m_flCycle;     // +0x04
    float m_flWeight;    // +0x08
    int32_t m_nFlags;    // +0x0c

    SkeletonSeqLayer_t() : m_hSequence(-1), m_flCycle(0.0f), m_flWeight(0.0f), m_nFlags(3) {}
};
static_assert(sizeof(SkeletonSeqLayer_t) == 0x10, "SkeletonSeqLayer_t size");

template int CUtlVector<SkeletonSeqLayer_t>::InsertMultipleBefore(int, int, const SkeletonSeqLayer_t*);
