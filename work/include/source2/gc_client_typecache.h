#pragma once
// src: RTTI (.?AVCGCClientSharedObjectTypeCache@GCSDK@@, .?AVCSharedObject@GCSDK@@);
//      server.dll:0xb55170 / client.dll:0xa96c10 (RemoveObject, 181 B, engine >= 0xb0fe80, zero /d2).
// Reads frozen econ_item.h (GCSDK::CSharedObject) and tier1/utlvector.h (CUtlVector) read-only.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "econ_item.h"
#include "gcsdk_shared_object_cache.h"
#include "gcsdk_shared_object_type_cache.h"
#include "tier1/utlvector.h"

namespace GCSDK {

extern bool SharedObjIsKeyLessOrEqual(CSharedObject* pA, const CSharedObject& b);

// src: RTTI .?AVCGCClientSharedObjectTypeCache@GCSDK@@ : CSharedObjectTypeCache (vtable server.dll:0xc72320), sizeof 0x38
//      (allocated by server.dll:0xb55370, which zeroes +0x30).
class CGCClientSharedObjectTypeCache : public CSharedObjectTypeCache {
public:
    explicit CGCClientSharedObjectTypeCache(int32_t nTypeID) : CSharedObjectTypeCache(nTypeID), m_unServiceID(0) {}
    virtual ~CGCClientSharedObjectTypeCache();
    virtual CSharedObject* RemoveObject(const CSharedObject& obj);

    // public Source SDK 2013 gcsdk/gcclient_sharedobjectcache.cpp; inlined in server.dll:0xb553d0
    CSharedObject* BCreateFromMsg(CSOID owner, const void* pvData, uint32_t unSize, bool* bUpdatedExisting);
    bool BDestroyFromMsg(CSOID owner, CGCClient& client, const void* pvData, uint32_t unSize); // inlined in server.dll:0xb555e0
    bool BUpdateFromMsg(CSOID owner, CGCClient& client, const void* pvData, uint32_t unSize);  // inlined in server.dll:0xb56540

    uint32_t m_unServiceID; // +0x30 set from the service id of the message (server.dll:0xb553d0), guess: name
};
static_assert(offsetof(CGCClientSharedObjectTypeCache, m_unServiceID) == 0x30, "CGCClientSharedObjectTypeCache::m_unServiceID offset");
static_assert(sizeof(CGCClientSharedObjectTypeCache) == 0x38, "CGCClientSharedObjectTypeCache size");

inline int CSharedObjectCache::FirstTypeCacheIndex() const {
    return m_vecTypeCaches.Count() > 0 ? 0 : m_vecTypeCaches.InvalidIndex();
}
inline int CSharedObjectCache::NextTypeCacheIndex(int nIndex) const {
    return nIndex + 1 < m_vecTypeCaches.Count() ? nIndex + 1 : m_vecTypeCaches.InvalidIndex();
}
inline CSharedObjectTypeCache* CSharedObjectCache::GetTypeCacheByIndex(int nIndex) const {
    return m_vecTypeCaches.IsValidIndex(nIndex) ? static_cast<CSharedObjectTypeCache*>(m_vecTypeCaches.Element(nIndex)) : nullptr;
}

inline CGCClientSharedObjectTypeCache* CGCClientSharedObjectCache::FindTypeCache(int32_t nTypeID) const {
    return static_cast<CGCClientSharedObjectTypeCache*>(FindBaseTypeCache(nTypeID));
}
inline CGCClientSharedObjectTypeCache* CGCClientSharedObjectCache::CreateTypeCache(int32_t nTypeID) {
    return static_cast<CGCClientSharedObjectTypeCache*>(CreateBaseTypeCache(nTypeID));
}

} // namespace GCSDK
