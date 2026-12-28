// src: RTTI (.?AVCParticleSystemQueryGameSystem@@ in client.dll, vtable 0xe924d8 slots 14 & 17:
//      client.dll:0x86c1d0 [559 B] & 0x86c400 [715 B, 11 chunks]);
//      .?AVCParticleSystemQuery@@ (vtable client.dll:0xe92620);
//      CSpawnGroupMgrGameSystem::GetWorldGroupId (client.dll:0x2caba0, /GL omits unused `this`),
//      CUtlFixedLinkedList::AllocInternal (0x884b00), CParticleJobUpdater ctor/Shutdown (0xbca4b0/0xbca6c0),
//      CUtlHashtable::DoInsert (0x884560), CUtlHashtable::DoRemove (0x2e69b0).
// Reconstructed CParticleSystemQueryGameSystem spawn group load/unload handlers.

#include "source2/tier0_memalloc.h"
#include "source2/client_spawngroup_mgr.h"
#include "source2/particleslib_p12.h"
#include "source2/physics_game_system.h"
#include "source2/tier1/utlfixedlinkedlist.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlvector.h"

inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) {
    return a.m_nHashCode == b.m_nHashCode;
}

// src: public Source 2 tier1/utlhashtable.h CUtlHashtable::Find returning V* (proved by null test after
//      DoLookup in both client.dll:0x86c286 and 0x86c4c5; utlhashtable.h is read-only here).
template <class K, class V>
static inline V* UtlHashtable_Find(CUtlHashtable<K, V>& table, const K& key, uint32_t hash) {
    int h = table.DoLookup(key, hash);
    if (h == -1) {
        return nullptr;
    }
    return &table.m_table.Base()[h].m_KV.m_Data;
}

class alignas(16) CParticleSystemQuery {
public:
    explicit CParticleSystemQuery(WorldGroupId_t worldGroupId)
        : m_nKey(worldGroupId), m_bActive(false), m_Updater(nullptr) {}
    virtual ~CParticleSystemQuery();

    WorldGroupId_t m_nKey;         // +0x08
    bool m_bActive;                // +0x0c
    CParticleJobUpdater m_Updater; // +0x10..+0x78
};
static_assert(sizeof(CParticleSystemQuery) == 0x80, "CParticleSystemQuery size");

class CParticleSystemQueryGameSystem : public CAutoGameSystem {
public:
    struct QueryInfo_t {
        CParticleSystemQuery* m_pQuery;
        int m_nRefCount;
        QueryInfo_t() : m_pQuery(nullptr), m_nRefCount(0) {}
    };

    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;       // slot 14, client.dll:0x86c1d0 (559 B)
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override; // slot 17, client.dll:0x86c400 (715 B)

    void* m_pNext;                                             // +0x10
    CUtlFixedLinkedList<QueryInfo_t> m_Queries;                // +0x18..+0x60
    CUtlFixedLinkedList<QueryInfo_t>::ListElem_t* m_pElements; // +0x60
    CUtlHashtable<WorldGroupId_t, intptr_t> m_QueryLookup;     // +0x68..+0x88
    CUtlVector<CParticleSystemQuery*> m_PendingDeletes;        // +0x88..+0xa0
};
static_assert(sizeof(CUtlFixedLinkedList<CParticleSystemQueryGameSystem::QueryInfo_t>) == 0x48, "m_Queries size");
static_assert(sizeof(CUtlHashtable<WorldGroupId_t, intptr_t>) == 0x20, "m_QueryLookup size");
static_assert(offsetof(CParticleSystemQueryGameSystem, m_PendingDeletes) == 0x88, "m_PendingDeletes offset");

// client.dll:0x86c1d0 (559 B)
void CParticleSystemQueryGameSystem::PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) {
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(msg.m_hSpawnGroup);
    uint32_t nHash = worldGroupId.m_nHashCode;
    intptr_t* pSlot = UtlHashtable_Find(m_QueryLookup, worldGroupId, nHash);
    if (pSlot) {
        ++m_Queries[*pSlot].m_nRefCount;
        return;
    }

    intptr_t elem = m_Queries.AddToTail();
    CParticleSystemQuery* pQuery = new CParticleSystemQuery(worldGroupId);
    m_Queries[elem].m_pQuery = pQuery;
    m_Queries[elem].m_nRefCount = 1;
    m_QueryLookup.DoInsert(worldGroupId, elem, nHash, nullptr);
}

// client.dll:0x86c400 (715 B, 11 chunks)
void CParticleSystemQueryGameSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) {
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(msg.m_hSpawnGroup);
    if (m_QueryLookup.m_nCount == 0) {
        return;
    }
    uint32_t nHash = worldGroupId.m_nHashCode;
    intptr_t* pSlot = UtlHashtable_Find(m_QueryLookup, worldGroupId, nHash);
    if (pSlot) {
        QueryInfo_t& info = m_Queries[*pSlot];
        if (--info.m_nRefCount <= 0) {
            info.m_pQuery->m_Updater.Shutdown();
            m_PendingDeletes.AddToTail(info.m_pQuery);
            m_Queries.Remove(*pSlot);
            m_QueryLookup.DoRemove(worldGroupId, nHash);
        }
    }
}

// One /GL link with GetWorldGroupId whose body the shipped callers knew (omits unused `this`).
#include "0x2caba0_CSpawnGroupMgrGameSystem_GetWorldGroupId.cpp"
