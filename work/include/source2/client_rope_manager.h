#pragma once
// src: RTTI .?AVIRopeManager@@, .?AVCRopeManager@@ (vtable client.dll:0xe79a18, 4 slots); public SDK game/client/c_rope.cpp and
//      c_rope.h (class, member and type names). The static object is client.dll:0x10b9990.
#include <stddef.h>
#include <stdint.h>

#include "resource_strong_handle.h"
#include "tier0_fastmutex.h"
#include "tier1/utllinkedlist.h"
#include "tier1/utlvector.h"

class C_RopeKeyframe;

class IRopeManager {
public:
    virtual ~IRopeManager() {}
    virtual void ResetRenderCache() = 0;                       // slot 1; guess: name by the SDK's order
    virtual void AddToRenderCache(C_RopeKeyframe* pRope) = 0;  // slot 2; src: str "CRopeManager::AddToRenderCache count to large for cache!\n" at client.dll:0x7ffae0
    virtual void OnRenderStart() = 0;                          // slot 3; guess: name by the SDK's order
};

enum { MAX_ROPE_RENDERCACHE = 128 };

struct RopeRenderData_t {
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hSolidMaterial; // +0x00
    int32_t m_nCacheCount;                                         // +0x08 guess: the SDK's order
    C_RopeKeyframe* m_aCache[MAX_ROPE_RENDERCACHE];                // +0x10
};
static_assert(sizeof(RopeRenderData_t) == 0x410, "RopeRenderData_t size"); // stride in client.dll:0x812970

// src: public SDK c_rope.cpp; client.dll:0x7ffd10 walks the caches and takes the lock for each write.
struct RopeQueuedRenderCache_t {
    RopeRenderData_t* pCaches;   // +0x00
    int32_t iCacheCount;         // +0x08
    CThreadFastMutex* m_pMutex;  // +0x10 guess: name; not in the public SDK
};

class CRopeManager : public IRopeManager {
public:
    CRopeManager();           // expanded in the initialiser client.dll:0x45050
    ~CRopeManager() override; // slot 0; body client.dll:0x7ff9b0
    void ResetRenderCache() override;                      // slot 1: client.dll:0x7ffab0
    void AddToRenderCache(C_RopeKeyframe* pRope) override; // slot 2: client.dll:0x7ffae0
    void OnRenderStart() override;                         // slot 3: empty

    void RemoveRopeFromQueuedRenderCaches(C_RopeKeyframe* pRope); // client.dll:0x7ffd10 public SDK name

    CUtlVector<RopeRenderData_t> m_aRenderCache; // +0x08
    void* m_pDepthWriteMaterial;                 // +0x20 guess: the SDK's constructor clears this one after the caches
    CUtlLinkedList<RopeQueuedRenderCache_t, uint16_t, false, uint16_t,
                   CUtlMemory<UtlLinkedListElem_t<RopeQueuedRenderCache_t, uint16_t>, uint16_t> >
        m_RopeQueuedRenderCaches; // +0x28
    CThreadFastMutex m_QueuedRenderCachesMutex; // +0x50 guess: name
};
static_assert(offsetof(CRopeManager, m_pDepthWriteMaterial) == 0x20, "CRopeManager::m_pDepthWriteMaterial offset");
static_assert(offsetof(CRopeManager, m_RopeQueuedRenderCaches.m_Memory) == 0x28, "CRopeManager::m_RopeQueuedRenderCaches offset");
static_assert(offsetof(CRopeManager, m_RopeQueuedRenderCaches.m_LastAlloc) == 0x42, "CRopeManager list m_LastAlloc offset");
static_assert(offsetof(CRopeManager, m_QueuedRenderCachesMutex) == 0x50, "CRopeManager::m_QueuedRenderCachesMutex offset");
