// src: str "Unable to create object of type %d\n"; RTTI .?AVCGCClientSharedObjectCache@GCSDK@@ (vtable server.dll:0xc72360),
//      .?AVCGCClientSharedObjectTypeCache@GCSDK@@ (vtable server.dll:0xc72320), .?AVISharedObjectListener@GCSDK@@. The callers
//      server.dll:0xb4b200, 0xb4b393, 0xb4b4f3 and 0xb4b667 pass type id, object data and size of "Added", "Modified" and "Removed"
//      objects. Structure and names: public Source SDK 2013 gcsdk/gcclient_sharedobjectcache.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_job.h"
#include "source2/gc_client_typecache.h"
#include "source2/gcsdk_shared_object_listener.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/tier1/utlbuffer.h"

namespace GCSDK {

extern CGCSpewGroup g_SharedObjectSpewGroup; // server.dll:0x1118df8, guess: name

enum { eSOCacheEvent_Incremental = 4 }; // public SDK ESOCacheEvent name; value as passed

inline CSharedObject* CGCClientSharedObjectTypeCache::BCreateFromMsg(CSOID owner, const void* pvData, uint32_t unSize,
                                                                     bool* bUpdatedExisting) {
    CUtlBuffer bufUpdate(pvData, unSize, CUtlBuffer::READ_ONLY);
    CSharedObject* pNewObj = CSharedObject::Create(GetTypeID());
    if (!pNewObj) {
        g_SharedObjectSpewGroup.EmitError("Unable to create object of type %d\n", GetTypeID());
        return nullptr;
    }
    if (!pNewObj->BParseFromMessage(owner, bufUpdate)) {
        delete pNewObj;
        return nullptr;
    }
    CSharedObject* pObj = FindSharedObject(*pNewObj);
    if (pObj) {
        pObj->Copy(*pNewObj);
        delete pNewObj;
        *bUpdatedExisting = true;
        return pObj;
    }
    AddObject(pNewObj);
    *bUpdatedExisting = false;
    return pNewObj;
}

inline bool CGCClientSharedObjectTypeCache::BDestroyFromMsg(CSOID owner, CGCClient& client, const void* pvData, uint32_t unSize) {
    CUtlBuffer bufDestroy(pvData, unSize, CUtlBuffer::READ_ONLY);
    CSharedObject* pIndex = CSharedObject::Create(GetTypeID());
    if (!pIndex) {
        return false;
    }
    if (!pIndex->BParseFromMessage(owner, bufDestroy)) {
        delete pIndex;
        return false;
    }
    CSharedObject* pObj = RemoveObject(*pIndex);
    if (pObj) {
        client.DispatchSODestroyed(owner, pObj, eSOCacheEvent_Incremental);
        delete pObj;
    }
    delete pIndex;
    return true;
}

inline bool CGCClientSharedObjectTypeCache::BUpdateFromMsg(CSOID owner, CGCClient& client, const void* pvData, uint32_t unSize) {
    CUtlBuffer bufUpdate(pvData, unSize, CUtlBuffer::READ_ONLY);
    CSharedObject* pUpdateObj = CSharedObject::Create(GetTypeID());
    if (!pUpdateObj) {
        return false;
    }
    if (!pUpdateObj->BParseFromMessage(owner, bufUpdate)) {
        delete pUpdateObj;
        return false;
    }
    CSharedObject* pObj = FindSharedObject(*pUpdateObj);
    bool bRet = false;
    if (pObj) {
        bufUpdate.SeekGet(CUtlBuffer::SEEK_HEAD, 0);
        bRet = pObj->BUpdateFromNetwork(*pUpdateObj);
        client.DispatchSOUpdated(owner, pObj, eSOCacheEvent_Incremental);
    }
    delete pUpdateObj;
    return bRet;
}

// server.dll:0xb553d0 (515 B, 3 chunks), client.dll:0xaa2940
bool CGCClientSharedObjectCache::BCreateFromMsg(CGCClient& client, uint32_t unServiceID, int32_t nTypeID, const void* pvData,
                                                uint32_t unSize) {
    CGCClientSharedObjectTypeCache* pTypeCache = CreateTypeCache(nTypeID);
    pTypeCache->m_unServiceID = unServiceID;
    bool bUpdatedExisting;
    CSharedObject* pObj = pTypeCache->BCreateFromMsg(GetOwner(), pvData, unSize, &bUpdatedExisting);
    if (!pObj) {
        return false;
    }
    if (bUpdatedExisting) {
        client.DispatchSOUpdated(GetOwner(), pObj, eSOCacheEvent_Incremental);
    } else {
        client.DispatchSOCreated(GetOwner(), pObj, eSOCacheEvent_Incremental);
    }
    return true;
}

// server.dll:0xb555e0 (357 B, 4 chunks)
bool CGCClientSharedObjectCache::BDestroyFromMsg(CGCClient& client, int32_t nTypeID, const void* pvData, uint32_t unSize) {
    CGCClientSharedObjectTypeCache* pTypeCache = FindTypeCache(nTypeID);
    if (pTypeCache) {
        return pTypeCache->BDestroyFromMsg(GetOwner(), client, pvData, unSize);
    }
    return false;
}

// server.dll:0xb56540 (387 B, 4 chunks)
bool CGCClientSharedObjectCache::BUpdateFromMsg(CGCClient& client, int32_t nTypeID, const void* pvData, uint32_t unSize) {
    CGCClientSharedObjectTypeCache* pTypeCache = FindTypeCache(nTypeID);
    if (pTypeCache) {
        return pTypeCache->BUpdateFromMsg(GetOwner(), client, pvData, unSize);
    }
    return false;
}

// server.dll:0xb566e0 (207 B, 3 chunks)
void CGCClientSharedObjectCache::NotifyAllCreated(ISharedObjectListener* pListener, int32_t eEvent) {
    for (int i = FirstTypeCacheIndex(); i != m_vecTypeCaches.InvalidIndex(); i = NextTypeCacheIndex(i)) {
        CSharedObjectTypeCache* pTypeCache = GetTypeCacheByIndex(i);
        for (uint32_t j = 0; j < pTypeCache->GetCount(); j++) {
            CSharedObject* pObject = pTypeCache->GetObject(j);
            pListener->SOCreated(GetOwner(), pObject, eEvent);
        }
    }
}

// server.dll:0xb567b0 (208 B, 3 chunks)
void CGCClientSharedObjectCache::NotifyAllDestroyed(ISharedObjectListener* pListener, int32_t eEvent) {
    for (int i = FirstTypeCacheIndex(); i != m_vecTypeCaches.InvalidIndex(); i = NextTypeCacheIndex(i)) {
        CSharedObjectTypeCache* pTypeCache = GetTypeCacheByIndex(i);
        for (uint32_t j = 0; j < pTypeCache->GetCount(); j++) {
            CSharedObject* pObject = pTypeCache->GetObject(j);
            pListener->SODestroyed(GetOwner(), pObject, eEvent);
        }
    }
}

// server.dll:0xb55370 (82 B), client.dll:0xaa28e0
CSharedObjectTypeCache* CGCClientSharedObjectCache::AllocateTypeCache(int32_t nTypeID) const {
    return new CGCClientSharedObjectTypeCache(nTypeID);
}

} // namespace GCSDK
