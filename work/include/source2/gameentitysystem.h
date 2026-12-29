#pragma once
// src: RTTI (??_7CGameEntitySystem@@6B@, ??_7CEntitySystem@@6B@);
//      ctors/dtors server.dll:0x740f60 (CGameEntitySystem ctor), 0x741220 (??_GCGameEntitySystem, 204B),
//                  0x741440 (VFunc4, 70B), 0x745df0 (OnEntityParentChanged, 98B), 0xb2c840 (ReleaseKeyValues, 122B)
//
// Shared Source 2 CGameEntitySystem & IEntityListener header.
// Layout verified against server.dll:0x740f60..0x747184 and client.dll:0x7003f0..0x705fa4.

#include "entity_common.h"

// ---- IEntityListener (entity2/entitysystem.h) ----
// src: server.dll:0x745e34 (vfn +0x18 OnEntityParentChanged), 0x745ee3 (vfn +0x00 OnEntityCreated), 0x745fe1 (vfn +0x10 OnEntityDeleted)
class IEntityListener {
public:
    virtual void OnEntityCreated(CEntityInstance* pEntity) = 0;                                  // slot 0 (+0x00)
    virtual void OnEntitySpawned(CEntityInstance* pEntity) = 0;                                  // slot 1 (+0x08)
    virtual void OnEntityDeleted(CEntityInstance* pEntity) = 0;                                  // slot 2 (+0x10)
    virtual void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) = 0; // slot 3 (+0x18)
};

// ---- Heap-freeing CUtlVector<IEntityListener*> for CGameEntitySystem::m_EntityListeners (+0x20a0) ----
// src: server.dll:0x74123d..0x7412b2 (~CGameEntitySystem inlined purge of m_EntityListeners)
template <typename T>
class CUtlMemoryEntityListeners {
public:
    enum { EXTERNAL_FLAGS = 0xC0000000 };

    ~CUtlMemoryEntityListeners() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c
};
static_assert(sizeof(CUtlMemoryEntityListeners<IEntityListener*>) == 0x10, "CUtlMemoryEntityListeners size");

template <typename T>
class CUtlVectorEntityListeners {
public:
    ~CUtlVectorEntityListeners() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }

    int m_Size;                           // +0x00
    CUtlMemoryEntityListeners<T> m_Memory;// +0x08
};
static_assert(sizeof(CUtlVectorEntityListeners<IEntityListener*>) == 0x18, "CUtlVectorEntityListeners size");

// ---- CGameEntitySystemMap (embedded RB-tree at CGameEntitySystem + 0x2070, sizeof == 0x30) ----
// src: server.dll:0x740f8d..0x740fc7 (ctor), 0x7412b2 (dtor call 0x76c2f0)
class CGameEntitySystemMap {
public:
    ~CGameEntitySystemMap(); // src: server.dll:0x76c2f0, client.dll:0x71e800

    void* m_pLessFunc;     // +0x00
    void* m_pMemory;       // +0x08
    int m_nAllocCount;     // +0x10
    int m_nGrowSize;       // +0x14
    int m_nRoot;           // +0x18
    int m_nNumElements;    // +0x1c
    int m_nFirstFree;      // +0x20
    int m_nLastAlloc;      // +0x24
    void* m_pElements;     // +0x28
};
static_assert(sizeof(CGameEntitySystemMap) == 0x30, "CGameEntitySystemMap size");

extern bool m_bAllowPrecache; // src: server.dll:0x12a7d4c, client.dll:0x1182390; static member of CBaseEntity, name from its schema static table (server 0x11f4cb0, client 0x10ac960)
extern void NotifyEntitySystemV20Sink(int a, void* b, bool bFlag); // src: server.dll:0x3e8b40 callee

// ---- CGameEntitySystem (sizeof == 0x20c0) ----
// src: RTTI (??_7CGameEntitySystem@@6B@), server.dll:0x740f60/0x741220, client.dll:0x7003f0
class CGameEntitySystem : public CEntitySystem {
public:
    ~CGameEntitySystem() override;                                                             // src: server.dll:0x741220, client.dll:0x7003f0 (204B)
    void BuildResourceManifestForGroup(const char* pszManifestName, const void* pContext, IEntityResourceManifest* pResourceManifest) override; // slot 1 src: client.dll:0x7004c0, server.dll:0x7412f0 (333B)
    void VFunc4(void* a, void* b, void* c, void* d, void* e, void* f) override;                // src: server.dll:0x741440, client.dll:0x700610 (70B)
    void VFunc20(int a, void* b, bool bFlag) override;                                         // src: server.dll:0x747120, client.dll:0x705f40 (100B, LTCG)
    void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) override; // slot 13 src: server.dll:0x745df0, client.dll:0x704dc0 (98B)
    // src: RTTI CGameEntitySystem slots 12, 14, 15, 17 (server.dll:0x745680, 0x745e60, 0x745f00, 0x746d80;
    //      client.dll vtable the same order); names: public Source 2 SDK / mac552 (see entity_common.h).
    CEntityInstance* FindEntityProcedural(const char* szName, CEntityInstance* pSearchingEntity = nullptr, CEntityInstance* pActivator = nullptr, CEntityInstance* pCaller = nullptr) override;
    void OnAddEntity(CEntityInstance* pEnt, CEntityHandle handle) override;
    void OnRemoveEntity(CEntityInstance* pEnt, CEntityHandle handle) override;
    WorldGroupId_t GetSpawnGroupWorldId(uint32_t hSpawnGroup) override;
    void Spawn(int nCount, const EntitySpawnInfo_t* pInfo) override;
    // public Source SDK names (game/server/mapentities.cpp); src: client.dll:0x705170 / server.dll:0x746320 (hands `this` on), and
    // client.dll:0x705400 / server.dll:0x7465b0, called by Spawn with the depth count and the number of entities of each depth
    int ComputeSpawnHierarchyDepth_r(const CEntityKeyValues* pKeyValues, int nEntities, const EntitySpawnInfo_t* pInfo);
    void SortSpawnListByHierarchy(int nEntities, EntitySpawnInfo_t* pInfo, int* pDepthCount, int* pEntitiesPerDepth);
    int GetEntityCount();                                                                      // src: server.dll:0x85f1e0 callee (CGameEntitySystem)

private:
    // noinline: server.dll:0x3e8b40 / client.dll:0x2ab820 is an out-of-line LTCG dead-this callee of VFunc20
    __declspec(noinline) void NotifyV20Helper(int a, void* b, bool bFlag) {
        NotifyEntitySystemV20Sink(a, b, bFlag);
    }

public:

    int m_nMaxNetworkedIndex;                               // +0x2060 src: server.dll:0x740f77 (= -1)
    int m_nNumNetworkedEntities;                            // +0x2064 src: server.dll:0x740ff0
    int m_nNumNonNetworkedEntities;                         // +0x2068 src: server.dll:0x740ff0
    int m_nEntityCountReserved;                             // +0x206c src: alignment
    CGameEntitySystemMap m_EntityNameMapEx;                 // +0x2070..+0x20a0 src: server.dll:0x7412b2
    CUtlVectorEntityListeners<IEntityListener*> m_Listeners;// +0x20a0..+0x20b8 src: server.dll:0x741246, 0x745e04
    void* m_pListenerAux;                                   // +0x20b8..+0x20c0 src: server.dll:0x740fe9
};
static_assert(offsetof(CGameEntitySystem, m_nMaxNetworkedIndex) == 0x2060, "m_nMaxNetworkedIndex offset");
static_assert(offsetof(CGameEntitySystem, m_EntityNameMapEx) == 0x2070, "m_EntityNameMapEx offset");
static_assert(offsetof(CGameEntitySystem, m_Listeners) == 0x20a0, "m_Listeners offset");
static_assert(sizeof(CGameEntitySystem) == 0x20c0, "CGameEntitySystem size");
