// src: str "CUtlLeanVectorImpl<class CUtlLeanVectorFixedGrowableBase<unsigned int,3,short>,unsigned int,short>";
//      disasm server.dll:0x0b3e70 (252 B); guess: CChangeAccessorData::CChangeAccessorData
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/networkvar.h"
#include "source2/tier1/utlleanvector.h"
#include "source2/tier1/utlvector.h"

struct DirtyFieldCache_t {
    int16_t m_aFieldOffsets[16];
    ChangeAccessorFieldPathIndex_t m_aPathIndices[16];
    uint32_t m_nDirtyCount;
    uint32_t m_nDirtyFlags;
    void* m_pOverflowList;

    DirtyFieldCache_t() {
        m_nDirtyCount = 0;
        m_nDirtyFlags = 0;
        memset(m_aFieldOffsets, 0xFF, sizeof(m_aFieldOffsets));
        memset(m_aPathIndices, 0xFF, sizeof(m_aPathIndices));
    }
};
static_assert(sizeof(DirtyFieldCache_t) == 0x50, "DirtyFieldCache_t size");

// Note: shared header CUtlLeanVectorFixedGrowableBase() is empty; Source 2 initializes m_nCount = 0, m_nAllocated = N.
struct CFieldPathLeanVector : public CUtlLeanVectorFixedGrowable<uint32_t, 3, short> {
    CFieldPathLeanVector() {
        m_nCount = 0;
        m_nAllocated = 3;
    }
};

struct CChangeAccessorData {
    CChangeAccessorData();

    CFieldPathLeanVector m_vecFieldPaths;              // +0x00
    void* m_pOwnerContext;                             // +0x10
    CUtlVectorFixedGrowable<void*, 4> m_vecFieldInfos; // +0x18..+0x4f
    DirtyFieldCache_t m_PrimaryDirtyCache;             // +0x50..+0x9f
    DirtyFieldCache_t m_SecondaryDirtyCache;           // +0xa0..+0xef
};
static_assert(offsetof(CChangeAccessorData, m_vecFieldInfos) == 0x18, "m_vecFieldInfos offset");
static_assert(offsetof(CChangeAccessorData, m_PrimaryDirtyCache) == 0x50, "m_PrimaryDirtyCache offset");
static_assert(sizeof(CChangeAccessorData) == 0xf0, "CChangeAccessorData size");

CChangeAccessorData::CChangeAccessorData()
    : m_pOwnerContext(nullptr) {}
