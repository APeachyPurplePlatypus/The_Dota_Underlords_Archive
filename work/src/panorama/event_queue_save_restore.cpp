// src: RTTI CEventQueue_SaveRestoreBlockHandler, str "EventQueue", "PEvent"
// server.dll:0xb1ac90 (197 B)
#include <stdint.h>

struct EventNode {
    uint64_t m_Fields[0x38 / 8];
    EventNode* m_pNext;
};

struct EventQueueState {
    uint64_t m_Fields[0xd88 / 8];
    EventNode* m_pHead;
    uint64_t m_TailReserved;
    int m_nCount;
};

struct SaveFieldRange {
    void* m_pFields;
    int m_nCount;
};

class ISave {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual int WriteFields(const char* pszName, const void* pObj, const void* pDataMap, const void* pFields, int nFieldCount) = 0;
};

extern EventQueueState* g_pEventQueue;
extern SaveFieldRange s_EventQueueDesc;
extern SaveFieldRange s_PEventDesc;

class CEventQueue_SaveRestoreBlockHandler {
public:
    void Save(ISave* pSave);
};

void CEventQueue_SaveRestoreBlockHandler::Save(ISave* pSave) {
    EventQueueState* pQueue = g_pEventQueue;
    if (!pQueue)
        return;

    pQueue->m_nCount = 0;
    for (EventNode* p = pQueue->m_pHead; p; p = p->m_pNext) {
        pQueue->m_nCount++;
    }

    if (!pSave->WriteFields("EventQueue", pQueue, nullptr, s_EventQueueDesc.m_pFields, s_EventQueueDesc.m_nCount))
        return;

    for (EventNode* p = pQueue->m_pHead; p; p = p->m_pNext) {
        if (!pSave->WriteFields("PEvent", p, nullptr, s_PEventDesc.m_pFields, s_PEventDesc.m_nCount))
            break;
    }
}
