#pragma once
// src: RTTI (.?AVCSharedObjectCache@GCSDK@@, .?AVCGCClientSharedObjectCache@GCSDK@@ in client.dll & server.dll);
//      disasm CSharedObjectCache::CSharedObjectCache (client:0xa95dc0), ~CSharedObjectCache (client:0xa95e50, server:0xb543b0),
//      CGCClientSharedObjectCache::CGCClientSharedObjectCache (client:0xaa2820),
//      CGCClientSharedObjectCache::scalar deleting dtor (client:0xaa2860, server:0xb552f0).
// Canonical Source 2 GCSDK CSharedObjectCache / CGCClientSharedObjectCache header (reads tier1_containers.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"

class CGCClient; // gcsdk_job.h
class CMsgSOCacheSubscribed; // gcsdk_gcmessages.pb.h

struct SteamIDView_t {
    union {
        uint64_t m_ulAll64Bits;
        struct {
            uint32_t m_unAccountID : 32;
            uint32_t m_unAccountInstance : 20;
            uint32_t m_EAccountType : 4;
            uint32_t m_EUniverse : 8;
        } m_comp;
    };
    explicit SteamIDView_t(uint64_t ulID) : m_ulAll64Bits(ulID) {}
    uint32_t GetAccountID() const { return m_comp.m_unAccountID; }
};

namespace GCSDK {

class CSharedObject;                  // econ_item.h
class CSharedObjectTypeCache;         // gcsdk_shared_object_type_cache.h
class CGCClientSharedObjectTypeCache; // gc_client_typecache.h
class ISharedObjectListener;          // gcsdk_shared_object_listener.h

struct CSOID {
    uint64_t m_id;
    uint32_t m_type;
    uint32_t m_unFlags;

    CSOID() {} // leaves the members alone: locals are filled without a store before it (server.dll:0xb452e3)
    CSOID(uint64_t id, uint32_t type) : m_id(id), m_type(type), m_unFlags(0) {}

    uint32_t GetAccountID() const {
        SteamIDView_t sid(m_id);
        return (m_type == 1) ? sid.GetAccountID() : 0u;
    }
    bool operator==(const CSOID& rhs) const {
        return m_type == rhs.m_type && m_id == rhs.m_id;
    }
    bool operator!=(const CSOID& rhs) const {
        return !(*this == rhs);
    }
    bool operator<(const CSOID& rhs) const { // order of the maps keyed by owner (server.dll:0xb4b3bb)
        if (m_type == rhs.m_type) {
            return m_id < rhs.m_id;
        }
        return m_type < rhs.m_type;
    }
};
static_assert(sizeof(CSOID) == 0x10, "GCSDK::CSOID size");
typedef CSOID SOID_t; // the name in the module's own container instantiations (tier1_rbtree_instantiations.cpp); gcsdk_job.h still declares CSOID

// src: RTTI (.?AVCSharedObjectCache@GCSDK@@, sizeof 0x28)
class CSharedObjectCache {
public:
    CSharedObjectCache();          // src: client.dll:0xa95dc0, server.dll:0xb54320
    virtual ~CSharedObjectCache(); // src: client.dll:0xa95e50, server.dll:0xb543b0
    // slots 1..8 (vtable server.dll:0xc72360); names: public Source SDK 2013 gcsdk/sharedobjectcache.h
    virtual CSOID GetOwner() const = 0;                            // slot 1
    virtual bool AddObject(CSharedObject* pSharedObject);          // slot 2: server.dll:0xb54850
    virtual bool AddObjectClean(CSharedObject* pSharedObject);     // slot 3: server.dll:0xb54910
    virtual CSharedObject* RemoveObject(const CSharedObject& soIndex); // slot 4: server.dll:0xb55090
    virtual bool RemoveAllObjectsWithoutDeleting();                // slot 5: server.dll:0xb54ff0
    virtual void MarkDirty();                                      // slot 6: server.dll:0x95180
    virtual void Dump() const;                                     // slot 7: server.dll:0xb54bd0
    virtual CSharedObjectTypeCache* AllocateTypeCache(int32_t nTypeID) const = 0; // slot 8

    CSharedObjectTypeCache* FindBaseTypeCache(int32_t nTypeID) const; // server.dll:0xb54da0
    CSharedObjectTypeCache* CreateBaseTypeCache(int32_t nTypeID);     // server.dll:0xb54a40
    CSharedObject* FindSharedObject(const CSharedObject& soIndex);    // server.dll:0xb54e20

    // public Source SDK 2013 gcsdk/sharedobjectcache.h; bodies in gc_client_typecache.h
    uint64_t GetVersion() const { return m_ulVersion; }
    int FirstTypeCacheIndex() const;
    int NextTypeCacheIndex(int nIndex) const;
    CSharedObjectTypeCache* GetTypeCacheByIndex(int nIndex) const;

    uint64_t m_ulVersion;               // +0x08 (zeroed in CSharedObjectCache::CSharedObjectCache)
    CUtlVector<void*> m_vecTypeCaches;  // +0x10..+0x28 (iterated & purged in ~CSharedObjectCache)
};
static_assert(offsetof(CSharedObjectCache, m_ulVersion) == 0x08, "CSharedObjectCache::m_ulVersion offset");
static_assert(offsetof(CSharedObjectCache, m_vecTypeCaches) == 0x10, "CSharedObjectCache::m_vecTypeCaches offset");
static_assert(sizeof(CSharedObjectCache) == 0x28, "GCSDK::CSharedObjectCache size");

// src: RTTI (.?AVCGCClientSharedObjectCache@GCSDK@@, sizeof 0x40)
class CGCClientSharedObjectCache : public CSharedObjectCache {
public:
    explicit CGCClientSharedObjectCache(CSOID owner);        // src: client.dll:0xaa2820, server.dll:0xb552b0
    virtual ~CGCClientSharedObjectCache() override {}
    virtual CSOID GetOwner() const override;                                         // slot 1: server.dll:0xb566d0
    virtual CSharedObjectTypeCache* AllocateTypeCache(int32_t nTypeID) const override; // slot 8: server.dll:0xb55370

    // public Source SDK 2013 gcsdk/gcclient_sharedobjectcache.h; bodies in gc_client_typecache.h (both type caches complete)
    CGCClientSharedObjectTypeCache* FindTypeCache(int32_t nTypeID) const;
    CGCClientSharedObjectTypeCache* CreateTypeCache(int32_t nTypeID);
    bool BCreateFromMsg(CGCClient& client, uint32_t unServiceID, int32_t nTypeID, const void* pvData, uint32_t unSize); // server.dll:0xb553d0
    bool BDestroyFromMsg(CGCClient& client, int32_t nTypeID, const void* pvData, uint32_t unSize);                      // server.dll:0xb555e0
    bool BUpdateFromMsg(CGCClient& client, int32_t nTypeID, const void* pvData, uint32_t unSize);                       // server.dll:0xb56540
    // public SDK name of the first; guess: the list form (server.dll:0xb4a2d0 passes several messages)
    bool BParseCacheSubscribedMsg(CGCClient& client, const CMsgSOCacheSubscribed& msg); // server.dll:0xb55750 / client.dll:0xaa2cc0
    bool BParseCacheSubscribedMsgs(CGCClient& client, int32_t nMsgs, const CMsgSOCacheSubscribed* const* ppMsgs,
                                   int32_t nServices, const uint32_t* punServices);     // server.dll:0xb55780 / client.dll:0xaa2cf0
    // guess: names. A listener that subscribes to (leaves) a cache is told of every object in it.
    void NotifyAllCreated(ISharedObjectListener* pListener, int32_t eEvent);   // server.dll:0xb566e0
    void NotifyAllDestroyed(ISharedObjectListener* pListener, int32_t eEvent); // server.dll:0xb567b0

    CSOID m_OwnerID;     // +0x28..+0x38 (copied via movups in ctor @ client:0xaa2820)
    bool m_bSubscribed;  // +0x38 (zeroed via mov word [rdi+0x38], 0 in ctor)
    bool m_bInitialized; // +0x39
};
static_assert(offsetof(CGCClientSharedObjectCache, m_OwnerID) == 0x28, "CGCClientSharedObjectCache::m_OwnerID offset");
static_assert(offsetof(CGCClientSharedObjectCache, m_bSubscribed) == 0x38, "CGCClientSharedObjectCache::m_bSubscribed offset");
static_assert(sizeof(CGCClientSharedObjectCache) == 0x40, "GCSDK::CGCClientSharedObjectCache size");

} // namespace GCSDK
