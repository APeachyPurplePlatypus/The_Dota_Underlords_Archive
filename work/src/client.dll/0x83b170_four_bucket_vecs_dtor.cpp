// src: guess - destructor of container owning 4 pointer vectors (0x28 elems), counts, flags, and item vector (0x30 elems)
// client.dll:0x83b170 (415 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct BucketEntry28 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    uint64_t m_nField10;
    uint64_t m_nField18;
    uint64_t m_nField20;
};
static_assert(sizeof(BucketEntry28) == 0x28, "BucketEntry28");

struct NamedVecItem30 {
    CUtlString m_Name;           // +0x00
    uint64_t m_nField08;         // +0x08
    CUtlVector<void*> m_Entries; // +0x10
    uint64_t m_nField28;         // +0x28
};
static_assert(sizeof(NamedVecItem30) == 0x30, "NamedVecItem30");
static_assert(offsetof(NamedVecItem30, m_Entries) == 0x10, "m_Entries");

struct FourBucketVecOwner {
    uint64_t m_nField00;               // +0x00
    uint64_t m_nField08;               // +0x08
    uint64_t m_nField10;               // +0x10
    CUtlVector<NamedVecItem30*> m_Items; // +0x18
    CUtlVector<BucketEntry28*> m_Buckets[4]; // +0x30
    int m_nCounts[4];                  // +0x90
    bool m_bFlags[4];                  // +0xa0

    void Clear();
};
static_assert(offsetof(FourBucketVecOwner, m_Items) == 0x18, "m_Items");
static_assert(offsetof(FourBucketVecOwner, m_Buckets) == 0x30, "m_Buckets");
static_assert(offsetof(FourBucketVecOwner, m_nCounts) == 0x90, "m_nCounts");
static_assert(offsetof(FourBucketVecOwner, m_bFlags) == 0xa0, "m_bFlags");

void FourBucketVecOwner::Clear() {
    for (intptr_t i = 0; i < 4; ++i) {
        m_Buckets[i].PurgeAndDeleteElements();
        m_nCounts[i] = 0;
        m_bFlags[i] = false;
    }
    m_Items.PurgeAndDeleteElements();
}
