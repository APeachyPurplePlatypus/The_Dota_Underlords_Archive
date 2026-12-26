#pragma once
// src: RTTI .?AVCSharedObjectTypeCache@GCSDK@@ (vtable server.dll:0xc72218); constructor server.dll:0xb54340 (count, fixed storage of
//      one element, type id). Moved out of gcsdk_pbso_p18.h so that gc_client_typecache.h can derive from the same class.
//      Method names: public Source SDK 2013 gcsdk/sharedobjectcache.h.

#include <stddef.h>
#include <stdint.h>

#include "econ_item.h" // GCSDK::CSharedObject
#include "tier1/utlvector.h"

namespace GCSDK {

// sizeof 0x30
class CSharedObjectTypeCache {
public:
    explicit CSharedObjectTypeCache(int32_t nTypeID);             // server.dll:0xb54340
    virtual ~CSharedObjectTypeCache();                            // slot 0
    virtual bool AddObject(CSharedObject* pObject);               // slot 1: server.dll:0xb548b0
    virtual bool AddObjectClean(CSharedObject* pObject);          // slot 2: server.dll:0xb54950
    virtual CSharedObject* RemoveObject(const CSharedObject& obj); // slot 3: server.dll:0xb55170
    virtual void RemoveAllObjectsWithoutDeleting();               // slot 4: server.dll:0xb55080
    virtual void EnsureCapacity(int32_t num);                     // slot 5: client:0xa967d0, server:0xb54d30 (103 B)
    virtual void Dump() const;                                    // slot 6: client:0xa96710, server:0xb54c70 (185 B, 5ch)

    int32_t GetTypeID() const { return m_nTypeID; }
    uint32_t GetCount() const { return static_cast<uint32_t>(m_vecObjects.Count()); }
    CSharedObject* GetObject(uint32_t nIndex) const { return m_vecObjects.Element(static_cast<int>(nIndex)); }
    CSharedObject* FindSharedObject(const CSharedObject& soIndex); // server.dll:0xb54f70

    CUtlVectorFixedGrowable<CSharedObject*, 1> m_vecObjects; // +0x08..+0x28
    int32_t m_nTypeID;                                       // +0x28
};
static_assert(offsetof(CSharedObjectTypeCache, m_vecObjects) == 0x08, "CSharedObjectTypeCache::m_vecObjects offset");
static_assert(offsetof(CSharedObjectTypeCache, m_nTypeID) == 0x28, "CSharedObjectTypeCache::m_nTypeID offset");
static_assert(sizeof(CSharedObjectTypeCache) == 0x30, "CSharedObjectTypeCache size");

} // namespace GCSDK
