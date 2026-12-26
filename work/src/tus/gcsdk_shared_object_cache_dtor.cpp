// src: RTTI (.?AVCGCClientSharedObjectCache@GCSDK@@ in client.dll:0xcb6e90 & server.dll:0xc72360);
//      disasm client.dll:0xaa2820 (ctor, 58 B), client.dll:0xaa2860 (dtor, 62 B), server.dll:0xb552f0 (dtor, 62 B).
// Canonical recipe: area=gcsdk (14.29.30037, --profile valve, /Iwork/include; keeps tier1_containers.h read-only).

#define SOURCE2_NO_GLOBAL_NEW
#include <algorithm>
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_type_cache.h"

namespace GCSDK {

CGCClientSharedObjectCache::CGCClientSharedObjectCache(CSOID owner)
    : CSharedObjectCache()
    , m_OwnerID(owner)
    , m_bSubscribed(false)
    , m_bInitialized(false)
{}

// guess: names; both orderings of the type caches (the sort predicate is server.dll:0xb552a0).
// Not in an anonymous namespace: its name in the object depends on the folder of the source.
struct TypeCacheLessThanID {
    bool operator()(const void* pTypeCache, int32_t nTypeID) const {
        return static_cast<const CSharedObjectTypeCache*>(pTypeCache)->GetTypeID() < nTypeID;
    }
};

// server.dll:0xb552a0 (10 B)
static bool TypeCacheLess(const void* pLeft, const void* pRight) {
    return static_cast<const CSharedObjectTypeCache*>(pLeft)->GetTypeID() < static_cast<const CSharedObjectTypeCache*>(pRight)->GetTypeID();
}

// expanded in CreateBaseTypeCache; the shipped copy server.dll:0xb54da0 / client.dll:0xa96840 is recorded from
// crossdll_twins_batch15_gcsdk.cpp
inline CSharedObjectTypeCache* CSharedObjectCache::FindBaseTypeCache(int32_t nTypeID) const {
    void* const* ppTypeCache = std::lower_bound(m_vecTypeCaches.begin(), m_vecTypeCaches.end(), nTypeID, TypeCacheLessThanID());
    return (ppTypeCache != m_vecTypeCaches.end() && static_cast<CSharedObjectTypeCache*>(*ppTypeCache)->GetTypeID() == nTypeID)
               ? static_cast<CSharedObjectTypeCache*>(*ppTypeCache)
               : nullptr;
}

// server.dll:0xb54a40 / client.dll:0xa964e0 (394 B)
CSharedObjectTypeCache* CSharedObjectCache::CreateBaseTypeCache(int32_t nTypeID) {
    CSharedObjectTypeCache* pTypeCache = FindBaseTypeCache(nTypeID);
    if (pTypeCache) {
        return pTypeCache;
    }

    pTypeCache = AllocateTypeCache(nTypeID);
    m_vecTypeCaches.AddToTail(pTypeCache);
    std::sort(m_vecTypeCaches.begin(), m_vecTypeCaches.end(), TypeCacheLess);
    return pTypeCache;
}

} // namespace GCSDK
