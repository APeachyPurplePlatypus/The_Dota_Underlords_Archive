// src: RTTI CEntitySystem (server.dll:0xb25000 / client.dll:0xa52b70, 385 B x 2 = +770 B, unchained)
// Canonical recipe: tier1/entity2 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include "source2/entity_common.h"
#include "source2/tier1/kv3.h"

extern void EntitySystem_GatherPendingAdditions(CEntitySystem* pSys, CUtlVectorFixedGrowableKV3<int, 50>* pOut);
extern void EntitySystem_DispatchPostDataUpdates(CEntitySystem* pSys, CUtlVectorFixedGrowableKV3<int, 50>* pVec);
extern void EntitySystem_DispatchAdditions(CEntitySystem* pSys, CUtlVectorFixedGrowableKV3<int, 50>* pVec);
extern void EntitySystem_PostExecuteCleanup(CEntitySystem* pSys);

void CEntitySystem::ExecuteQueuedCreation() {
    ++m_nExecuteDepth;
    CUtlVectorFixedGrowableKV3<int, 50> vec;
    do {
        EntitySystem_GatherPendingAdditions(this, &vec);
    } while (m_vecPendingCreation.m_Size > 0);

    bool bOldFlag = m_bSymbolTableInitialized;
    m_bSymbolTableInitialized = true;
    if (m_bInvokePostDataUpdates && m_nExecuteDepth <= 1) {
        EntitySystem_DispatchPostDataUpdates(this, &vec);
    } else {
        EntitySystem_DispatchAdditions(this, &vec);
    }

    --m_nExecuteDepth;
    m_bSymbolTableInitialized = bOldFlag;
    if (m_nExecuteDepth <= 0) {
        if (m_bDeletionQueueExecutePending) {
            ExecuteQueuedDeletion(m_bDeletionQueueDeallocatePending);
            m_bDeletionQueueExecutePending = false;
            m_bDeletionQueueDeallocatePending = false;
        }
        EntitySystem_PostExecuteCleanup(this);
    }
}
