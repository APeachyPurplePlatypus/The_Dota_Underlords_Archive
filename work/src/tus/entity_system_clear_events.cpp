// entity2/entitysystem.cpp: server.dll:0xb217b0 (205 B), all waiting events are deleted
// src: public Source SDK 2013 game/server/cbase.cpp CEventQueue::Clear; line 0xba0 of
//      str "C:\buildworker\dac_rel_win64\build\src\entity2\entitysystem.cpp"
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_event_queue.h"

#define ENTITYSYSTEM_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp"

void CEntitySystem::ClearEventQueue() {
    CThreadMutex& mutex = m_EventQueueMutex;
    mutex.Lock(ENTITYSYSTEM_FILE, 0xba0);
    EventQueuePrioritizedEvent_t* pEvent = m_Events.m_pNext;
    while (pEvent) {
        EventQueuePrioritizedEvent_t* pNext = pEvent->m_pNext;
        delete pEvent;
        pEvent = pNext;
    }
    m_Events.m_pNext = nullptr;
    mutex.Unlock();
}
