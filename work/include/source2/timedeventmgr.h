#pragma once
// src: public Source SDK 2013 game/server/timedeventmgr.h (class and member names). RTTI .?AVIEventRegisterCallback@@ is a
//      base of CNetworkTransmitComponent in both modules. Layout from server.dll:0x96c2a0, 0x96c3b0, 0x96c3d0 and the
//      FireEvents expansion at server.dll:0x84b7bd: the callback stands before the two times.

#include "tier1/utlpriorityqueue.h"
#include <stddef.h>

class CTimedEventMgr;

class IEventRegisterCallback {
public:
    virtual void FireEvent() = 0;
};

class CEventRegister {
public:
    ~CEventRegister();
    void Reregister(); // expanded at server.dll:0x84b7c2..0x84b830

    CTimedEventMgr* m_pMgr;             // +0x00
    IEventRegisterCallback* m_pCallback; // +0x08
    float m_flNextEventTime;            // +0x10
    float m_flUpdateInterval;           // +0x14
    bool m_bRegistered;                 // +0x18
};
static_assert(offsetof(CEventRegister, m_flNextEventTime) == 0x10, "CEventRegister::m_flNextEventTime");
static_assert(offsetof(CEventRegister, m_bRegistered) == 0x18, "CEventRegister::m_bRegistered");
static_assert(sizeof(CEventRegister) == 0x20, "CEventRegister size");

class CTimedEventMgr {
public:
    void FireEvents(); // expanded at server.dll:0x84b740..0x84b847
    void RegisterForNextEvent(CEventRegister* pEvent);
    void RemoveEvent(CEventRegister* pEvent);

    CUtlPriorityQueue<CEventRegister*> m_Events;
};
