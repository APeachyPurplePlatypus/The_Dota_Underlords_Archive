// src: public Source SDK 2013 game/server/timedeventmgr.cpp. client.dll:0x8a05b0 (254 B) is RemoveEvent; the server build of the
//      file keeps ~CEventRegister 0x96c2a0 (270 B), the less function 0x96c3b0 (20 B) and RegisterForNextEvent 0x96c3d0, and
//      expands FireEvents with Reregister at 0x84b740..0x84b847.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/timedeventmgr.h"

// server.dll:0x96c3b0
static bool TimedEventMgr_LessFunc(CEventRegister* const& a, CEventRegister* const& b) {
    return a->m_flNextEventTime > b->m_flNextEventTime;
}

// server.dll:0x96c2a0; expanded at client.dll:0x251d4e
CEventRegister::~CEventRegister() {
    if (m_pMgr)
        m_pMgr->RemoveEvent(this);
}

// expanded at server.dll:0x84b7c2..0x84b830
void CEventRegister::Reregister() {
    if (m_flUpdateInterval > 0.01 && m_pMgr) {
        while (m_flNextEventTime <= ReadClientCurTime())
            m_flNextEventTime += m_flUpdateInterval;
        m_pMgr->RegisterForNextEvent(this);
    }
}

// expanded at server.dll:0x84b740..0x84b847
void CTimedEventMgr::FireEvents() {
    while (m_Events.Count()) {
        CEventRegister* pEvent = m_Events.ElementAtHead();
        if (ReadClientCurTime() < pEvent->m_flNextEventTime)
            break;
        m_Events.RemoveAtHead();
        pEvent->m_bRegistered = false;
        pEvent->Reregister();
        pEvent->m_pCallback->FireEvent();
    }
}

// server.dll:0x96c3d0
void CTimedEventMgr::RegisterForNextEvent(CEventRegister* pEvent) {
    RemoveEvent(pEvent);
    m_Events.Insert(pEvent);
    pEvent->m_bRegistered = true;
}

// client.dll:0x8a05b0
void CTimedEventMgr::RemoveEvent(CEventRegister* pEvent) {
    if (pEvent->m_bRegistered) {
        for (int i = 0; i < m_Events.Count(); i++) {
            if (m_Events.Element(i) == pEvent) {
                m_Events.RemoveAt(i);
                break;
            }
        }
    }
}
