// Cross-DLL exact twins batch 15 - GCSDK domain (gem-w2 r8)
// Canonical recipe: gcsdk (14.29.30148, valve profile, flags: [])
// Zero shared header edits.
//
// Groups:
//   1. client.dll:0xa96840 / server.dll:0xb54da0  (121 B x 2 = 242 B) GCSDK::CGCClientSharedObjectCache::FindTypeCache
//   2. client.dll:0xa96b30 / server.dll:0xb55090  (213 B x 2 = 426 B) GCSDK::CGCClientSharedObjectCache::BUpdateObject

#include <algorithm>
#include <stddef.h>
#include <stdint.h>

namespace GCSDK {

// src: guess - minimal CSharedObject base matching slot 1 GetTypeID() (+0x08)
class CSharedObject {
public:
    virtual ~CSharedObject() = default;
    virtual int GetTypeID() const = 0;
};

// src: guess - minimal type cache layout matching m_nClassID (+0x28) and slot 3 (+0x18)
class CSharedObjectTypeCache {
public:
    virtual ~CSharedObjectTypeCache() = default;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual CSharedObject* BUpdateObject(CSharedObject* pObj) = 0;

    uint8_t m_Reserved08[0x20];
    int32_t m_nClassID; // +0x28
};
static_assert(offsetof(CSharedObjectTypeCache, m_nClassID) == 0x28, "m_nClassID offset");

// src: guess - lower_bound comparator on CSharedObjectTypeCache::m_nClassID
struct SharedObjectTypeCacheLess {
    bool operator()(const CSharedObjectTypeCache* pCache, int nClassID) const {
        return pCache->m_nClassID < nClassID;
    }
};

// src: guess - minimal pointer vector matching m_Size (+0x00) and m_pData (+0x08)
struct SharedObjectTypeCacheVec {
    int32_t m_Size;
    int32_t m_Alloc;
    CSharedObjectTypeCache** m_pData;

    CSharedObjectTypeCache** begin() const { return m_pData; }
    CSharedObjectTypeCache** end() const { return &m_pData[m_Size]; }
};

// src: RTTI (.?AVCGCClientSharedObjectCache@GCSDK@@)
class CGCClientSharedObjectCache {
public:
    virtual ~CGCClientSharedObjectCache() = default;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void OnCacheUpdated() = 0;

    uint64_t m_ulOwnerID;                      // +0x08
    SharedObjectTypeCacheVec m_vecTypeCaches;  // +0x10

    // src: guess - FindTypeCache matching client.dll:0xa96840 / server.dll:0xb54da0
    CSharedObjectTypeCache* FindTypeCache(int nClassID) const;

    // src: guess - BUpdateObject matching client.dll:0xa96b30 / server.dll:0xb55090
    CSharedObject* BUpdateObject(CSharedObject* pObj);
};
static_assert(offsetof(CGCClientSharedObjectCache, m_vecTypeCaches) == 0x10, "m_vecTypeCaches offset");

CSharedObjectTypeCache* CGCClientSharedObjectCache::FindTypeCache(int nClassID) const {
    auto it = std::lower_bound(m_vecTypeCaches.begin(), m_vecTypeCaches.end(), nClassID, SharedObjectTypeCacheLess{});
    if (it != m_vecTypeCaches.end() && (*it)->m_nClassID == nClassID) {
        return *it;
    }
    return nullptr;
}

CSharedObject* CGCClientSharedObjectCache::BUpdateObject(CSharedObject* pObj) {
    int nType = pObj->GetTypeID();
    auto it = std::lower_bound(m_vecTypeCaches.begin(), m_vecTypeCaches.end(), nType, SharedObjectTypeCacheLess{});
    CSharedObjectTypeCache* pCache = (it != m_vecTypeCaches.end() && (*it)->m_nClassID == nType) ? *it : nullptr;
    if (!pCache) {
        return nullptr;
    }
    CSharedObject* pUpdated = pCache->BUpdateObject(pObj);
    if (pUpdated) {
        OnCacheUpdated();
    }
    return pUpdated;
}

} // namespace GCSDK
