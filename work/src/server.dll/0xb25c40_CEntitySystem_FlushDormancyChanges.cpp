// src: disasm; called by CEntitySystem::ExecuteQueuedCreation (server.dll:0xb25000) when the last queue run ends
#include "source2/tier0_memalloc.h"
#include "source2/entity_common.h"

struct EntityDormancyRequest_t { // guess: names; the argument of server.dll:0xb2e980
    CBaseEntity* m_pEntity; // +0x00
    bool m_bActive;             // +0x08
};

extern CConcreteEntityListView* g_pEntityList; // src: server.dll:0x1298900

extern void ProcessDormancyChanges(CEntitySystem* pSystem, int nCount, const EntityDormancyRequest_t* pRequests); // src: server.dll:0xb2e980

enum : uint32_t { // public Source 2 SDK entityidentity.h, EntityFlags_t
    EF_IS_DORMANT = 0x80,
    EF_MARKED_FOR_DELETE = 0x200,
};

// guess: name
inline bool HasEntityFlags(const CEntityIdentity* pIdentity, uint32_t nFlags) {
    return (pIdentity->m_flags & nFlags) != 0;
}

// The entry index of a handle, ENT_ENTRY_MASK for an invalid one
inline int GetEntryIndex(const CEntityHandle& hEntity) {
    if (!hEntity.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return hEntity.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// The named chunk and slot were found by a sweep on an invented example (other spellings swap two pairs of registers).
inline CEntityIdentity* GetIdentity(const CEntityHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    const int nEntry = GetEntryIndex(hEntity);
    const int nChunk = nEntry / 512;
    const int nSlot = nEntry % 512;
    if (!g_pEntityList->m_pChunks[nChunk])
        return nullptr;
    CEntityIdentity* pIdentity = &g_pEntityList->m_pChunks[nChunk][nSlot];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* GetInstance(const CEntityHandle& hEntity) {
    CEntityIdentity* pIdentity = GetIdentity(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0xb25c40 (773 B) guess: name (as in 0xb25000_CEntitySystem_ExecuteQueuedCreation.cpp)
void EntitySystem_PostExecuteCleanup(CEntitySystem* pSystem) {
    if (pSystem->m_nCurrentTick > 0)
        return;
    const int nQueued = pSystem->m_vecDormancyChanges.Count();
    if (nQueued == 0)
        return;

    CUtlVector<EntityDormancyRequest_t> requests;
    requests.EnsureCapacity(nQueued);
    for (int i = 0; i < pSystem->m_vecDormancyChanges.Count(); ++i) {
        const QueuedDormancyChange_t& change = pSystem->m_vecDormancyChanges[i];
        if (!GetIdentity(change.m_hEntity) || HasEntityFlags(GetIdentity(change.m_hEntity), EF_MARKED_FOR_DELETE))
            continue;
        const bool bActive = !HasEntityFlags(GetIdentity(change.m_hEntity), EF_IS_DORMANT);
        if (change.m_bActive == bActive)
            continue;
        const int nRequest = requests.AddToTail();
        EntityDormancyRequest_t& request = requests[nRequest];
        request.m_pEntity = GetInstance(change.m_hEntity);
        request.m_bActive = change.m_bActive;
    }
    pSystem->m_vecDormancyChanges.RemoveAll();
    ProcessDormancyChanges(pSystem, requests.Count(), requests.Base());
}
