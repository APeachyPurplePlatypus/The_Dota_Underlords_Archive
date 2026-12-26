// src: RTTI (.?AVCClientAlphaPropertyMgr@@, .?AVCViewEffects@@ in client.dll)
//      disasm (client.dll:0xa3a760, 0x825080, 0x86fe80, 0x8a8070)
// Client choreography event-id assignment, alpha-property pool release,
// entity listener broadcast, and ViewEffects shake-list cleanup.

#include "source2/client_choreo_alpha_view_ops.h"

void CClientChoreoChannelOps::AssignUniqueEventId(CClientChoreoEventItem* pEvent) {
    if (pEvent->GetEventId() > 0) {
        return;
    }
    int32_t nMaxId = 0;
    for (int32_t i = 0; i < m_Events.Count(); ++i) {
        if (m_Events[i]->GetEventId() > nMaxId) {
            nMaxId = m_Events[i]->GetEventId();
        }
    }
    pEvent->SetEventId(nMaxId + 1);
}

void CClientAlphaPropertyPoolMgr::DestroyAlphaProperty(void* pProperty) {
    if (!pProperty) {
        return;
    }
    m_Pool.FreeBlock(pProperty);
    if (--m_nActiveCount == 0) {
        m_Pool.ClearPool();
    }
}

void CClientEntityListenerBroadcaster::BroadcastEntityEvent(void* pEvent) {
    IClientEntityBroadcastListener* apListeners[1024];
    int32_t nCount = CollectActiveListeners(apListeners);
    for (int32_t i = 0; i < nCount; ++i) {
        if (apListeners[i]) {
            apListeners[i]->OnEntityBroadcastEvent(pEvent, 0);
        }
    }
}

void CClientViewEffectsShakeOps::ClearAllShakes() {
    int32_t nCount = m_ShakeList.Count();
    for (int32_t i = 0; i < nCount; ++i) {
        delete m_ShakeList[i];
    }
    m_ShakeList.m_Size = 0;
    if ((m_ShakeList.m_Memory.m_nGrowSize & 0xC0000000) == 0) {
        if (m_ShakeList.m_Memory.m_pMemory) {
            g_pMemAlloc->Free(m_ShakeList.m_Memory.m_pMemory);
            m_ShakeList.m_Memory.m_pMemory = nullptr;
        }
        m_ShakeList.m_Memory.m_nAllocationCount = 0;
    }
}
