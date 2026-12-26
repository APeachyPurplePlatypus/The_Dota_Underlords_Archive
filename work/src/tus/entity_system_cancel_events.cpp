// entity2/entitysystem.cpp: server.dll:0xb21020 / client.dll:0xa4f100 (387 B), the waiting inputs of a caller are removed
// src: public Source SDK 2013 game/server/cbase.cpp CEventQueue::CancelEvents and RemoveEvent; lines 0xbee and 0xbd8 of
//      str "C:\buildworker\dac_rel_win64\build\src\entity2\entitysystem.cpp"
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_event_queue.h"

#define ENTITYSYSTEM_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp"

// The entity of a handle; the identity must still carry the handle. guess: name. Untyped: the identity declares its instance
// as the CBaseEntity of the game modules, which this library does not know
inline void* InstanceFromHandle(const CEntityHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity->m_pInstance;
}

inline void CEntitySystem::RemoveEvent(EventQueuePrioritizedEvent_t* pEvent) {
    m_EventQueueMutex.Lock(ENTITYSYSTEM_FILE, 0xbd8);
    pEvent->m_pPrev->m_pNext = pEvent->m_pNext;
    if (pEvent->m_pNext)
        pEvent->m_pNext->m_pPrev = pEvent->m_pPrev;
    m_EventQueueMutex.Unlock();
}

void CEntitySystem::CancelEvents(CEntityInstance* pCaller) {
    if (!pCaller)
        return;

    m_EventQueueMutex.Lock(ENTITYSYSTEM_FILE, 0xbee);
    EventQueuePrioritizedEvent_t* pCur = m_Events.m_pNext;
    while (pCur) {
        EventQueuePrioritizedEvent_t* pNext = pCur->m_pNext;
        if (InstanceFromHandle(pCur->m_pCaller) == pCaller) {
            RemoveEvent(pCur);
            delete pCur;
        }
        pCur = pNext;
    }
    m_EventQueueMutex.Unlock();
}
