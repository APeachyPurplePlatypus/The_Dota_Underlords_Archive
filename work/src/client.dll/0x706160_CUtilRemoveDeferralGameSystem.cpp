// src: RTTI CUtilRemoveDeferralGameSystem (vtable client.dll:0xe50f18 slot 22, +0xb0).
// Flushes the deferred UTIL_Remove queue: removes every entity whose handle still resolves, then empties the queue.
// Inline entity-handle lookup, client form (a): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

class CUtilRemoveDeferralGameSystem : public CBaseGameSystem {
public:
    void FUN_706160(); // IGameSystem vtable slot 22 (+0xb0)

    // guess: entities whose UTIL_Remove was deferred; UTIL_Remove (client.dll:0x706210) appends to the singleton's
    // vector (client.dll:0x1190c98 size, 0x1190ca8 allocation count).
    CUtlVector<CHandle<C_BaseEntity>> m_DeferredRemoves; // +0x18
};
static_assert(offsetof(CUtilRemoveDeferralGameSystem, m_DeferredRemoves) == 0x18, "m_DeferredRemoves");

void CUtilRemoveDeferralGameSystem::FUN_706160()
{
    int nCount = m_DeferredRemoves.Count();
    for (int i = 0; i < nCount; i++)
    {
        C_BaseEntity* pEntity = EntityFromHandle(m_DeferredRemoves[i]);
        if (pEntity)
            UTIL_Remove(pEntity);
    }
    m_DeferredRemoves.RemoveAll();
}
