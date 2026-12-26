#pragma once
// src: RTTI (.?AVCLogicGameEventListener@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicGameEventListener 0x490 [5 fields], base CLogicalEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLogicGameEventListener header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class IGameEvent; // source2/gameeventmanager.h

class ILogicGameEventListenerBase {
public:
    virtual ~ILogicGameEventListenerBase();
    virtual void FireGameEvent(IGameEvent* event); // slot 1; public Source SDK igameevents.h IGameEventListener2
    bool m_bRegisteredForEvents; // +0x08
    uint8_t m_nAlign09[7];       // +0x09..+0x10
};
static_assert(sizeof(ILogicGameEventListenerBase) == 0x10, "ILogicGameEventListenerBase size");

class ILogicGameEventMgr {
public:
    virtual void Ge0(); virtual void Ge1(); virtual void Ge2();
    virtual void AddListener(ILogicGameEventListenerBase* pListener, const char* pszName, bool bServerSide); // slot 3 (+0x18)
};

extern ILogicGameEventMgr* g_pLogicGameEventMgr; // src: server.dll:0x12b3870


// ---- CLogicGameEventListener (schema server.dll.json: sizeof 0x490, 5 fields, base CLogicalEntity) ----
class CLogicGameEventListener : public CLogicalEntity, public ILogicGameEventListenerBase {
public:
    void Activate(int nActivateType) override; // slot 9; server.dll:0x8776d0 (65 B)
    void FireGameEvent(IGameEvent* event) override; // slot 1 of the listener base (+0x440), server.dll:0x877720

    CEntityOutput m_OnEventFired;   // +0x450..+0x478
    const char* m_iszGameEventName; // +0x478
    const char* m_iszGameEventItem; // +0x480
    bool m_bEnabled;                // +0x488
    bool m_bStartEnabled;           // +0x489
    uint8_t m_nAlign48a[6];         // +0x48a..+0x490
};
static_assert(offsetof(CLogicGameEventListener, m_OnEventFired) == 0x450, "CLogicGameEventListener::m_OnEventFired");
static_assert(offsetof(CLogicGameEventListener, m_iszGameEventName) == 0x478, "CLogicGameEventListener::m_iszGameEventName");
static_assert(offsetof(CLogicGameEventListener, m_bEnabled) == 0x488, "CLogicGameEventListener::m_bEnabled");
static_assert(offsetof(CLogicGameEventListener, m_bStartEnabled) == 0x489, "CLogicGameEventListener::m_bStartEnabled");
static_assert(sizeof(CLogicGameEventListener) == 0x490, "CLogicGameEventListener size");
