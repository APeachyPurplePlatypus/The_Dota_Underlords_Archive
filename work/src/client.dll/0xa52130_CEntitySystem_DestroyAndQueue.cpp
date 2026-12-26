// entity2/entitysystem.cpp: destruction of the entity system and the deletion-queue entry points of CEntitySystem.
// src: mac552 __PRETTY_FUNCTION__ "static void CEntitySystem::DestroyEntitySystem()",
//      "void CEntitySystem::QueueDestroyEntityDeferred(CEntityIdentity *)";
//      str "CEntitySystem::DestroyEntitySystem" (line 0x121), "CEntitySystem::QueueDestroyEntityDeferred" (line 0x974),
//      "C:\buildworker\dac_rel_win64\build\src\entity2\entitysystem.cpp"
// client.dll:0xa52130 (274 B, 3 chunks) DestroyEntitySystem,
// client.dll:0xa593c0 / server.dll:0xb2b730 (168 B) QueueDestroyEntity (guess: name),
// client.dll:0xa59530 (250 B) QueueDestroyEntityDeferred.
// entity2 library code: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
// The two queue functions append to a CUtlVector<CEntityIdentity*>; with both call sites in one translation unit
// the compiler keeps AddToTail() out of line, as shipped in client.dll (0x2d0590).
#include "source2/entity_common.h"

#define ENTITY2_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\"

// Public Source 2 SDK entityidentity.h flag names.
enum EntityFlags_t : uint32_t {
    EF_MARKED_FOR_DELETE = 0x200,
    EF_IS_ISOLATED_ALLOCATION = 0x800,
};

// guess: names. The number of CreateEntitySystem calls not yet balanced (client.dll:0x111b054) and the count of
// entity global initializers that have run, negative when none did (client.dll:0x111afb0: every entity-class
// initializer increments it, e.g. client.dll:0x235f4).
extern int g_nEntitySystemRefCount;
extern int g_nEntityGlobalInitializersRun;

// guess: name. Set while the queued deletions are being executed (client.dll:0x111b0e8).
extern bool g_bExecutingDeferredDestroy;

void CEntitySystem::DestroyEntitySystem() {
    if (--g_nEntitySystemRefCount > 0)
        return;

    if (g_nEntityGlobalInitializersRun < 0) {
        UTL_ERROR(ENTITY2_PATH "entitysystem.cpp", 0x121, __FUNCTION__, "Entity global initializers did not run\n");
    }

    if (g_pEntitySystem) {
        g_pEntitySystem->Shutdown();
        delete g_pEntitySystem;
        g_pEntitySystem = nullptr;
    }
}

void CEntitySystem::QueueDestroyEntity(CEntityIdentity* pIdentity) {
    if (!pIdentity)
        return;

    if (!pIdentity->m_pInstance) {
        pIdentity->ReleaseAttachedData(false);
        m_EntityList.FreeIdentity(pIdentity, true);
        return;
    }

    if (pIdentity->m_flags & EF_IS_ISOLATED_ALLOCATION) {
        DestroyEntityImmediate(pIdentity);
        return;
    }

    if (pIdentity->m_flags & EF_MARKED_FOR_DELETE)
        return;

    pIdentity->m_flags |= EF_MARKED_FOR_DELETE;
    m_vecPendingDestruction[m_vecPendingDestruction.AddToTail()] = pIdentity;

    if (m_nDestroyInProgressCount == 0 && m_bExecuteDeletionWhenQueued)
        ExecuteQueuedDeletion(false);
}

void CEntitySystem::QueueDestroyEntityDeferred(CEntityIdentity* pIdentity) {
    if (!g_bExecutingDeferredDestroy) {
        m_vecDeferredDestroyQueue[m_vecDeferredDestroyQueue.AddToTail()] = pIdentity;
        return;
    }

    UTL_ERROR(ENTITY2_PATH "entitysystem.cpp", 0x974, __FUNCTION__,
              "Entity class %s is trying to queue for deletion while executing deferred deletions",
              pIdentity->GetClassname());
}
