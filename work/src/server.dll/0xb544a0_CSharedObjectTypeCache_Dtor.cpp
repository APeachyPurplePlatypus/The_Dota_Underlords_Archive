// src: RTTI (.?AVCSharedObjectTypeCache@GCSDK@@ in server.dll & client.dll);
//      server.dll:0xb544a0 (5-chunk coalesced 298 B: 0xb544a0 + 0xb544ac + 0xb544c5 + 0xb544fb + 0xb5459f),
//      client.dll:0xa95f40 (5-chunk coalesced 298 B: 0xa95f40 + 0xa95f4c + 0xa95f65 + 0xa95f9b + 0xa9603f);
//      uses shared source2/tier1/utlvector.h (CUtlVectorFixedGrowable<CSharedObject*, 1>) & source2/econ_item.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Iwork/include (canonical gcsdk recipe).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/econ_item.h"

namespace GCSDK {

class CSharedObjectTypeCache {
public:
    virtual ~CSharedObjectTypeCache();

    CUtlVectorFixedGrowable<CSharedObject*, 1> m_vecObjects; // +0x08..+0x28
    int32_t m_nTypeID;                                       // +0x28
};
static_assert(offsetof(CSharedObjectTypeCache, m_vecObjects) == 0x08, "CSharedObjectTypeCache::m_vecObjects");
static_assert(offsetof(CSharedObjectTypeCache, m_nTypeID) == 0x28, "CSharedObjectTypeCache::m_nTypeID");
static_assert(sizeof(CSharedObjectTypeCache) == 0x30, "CSharedObjectTypeCache size");

// server.dll:0xb544a0 (298 B, 5 chunks) / client.dll:0xa95f40 (298 B, 5 chunks)
CSharedObjectTypeCache::~CSharedObjectTypeCache() {
    for (int i = 0; i < m_vecObjects.Count(); ++i) {
        CSharedObject** pp = m_vecObjects.Base();
        CSharedObject* pObj = pp[i];
        pp[i] = nullptr;
        delete pObj;
    }
    m_vecObjects.Purge();
}

} // namespace GCSDK
