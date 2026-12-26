#pragma once
// src: RTTI (.?AVCSource1LegacyGameEventGameSystem@@: CAutoGameSystem at 0, CUtlSlot at +0x10; .?AVIGameEventListener2@@ in server.dll
//      & client.dll); constructor client.dll:0x70c950; disasm server.dll:0x74e4e0 & client.dll:0x70cd40 (114 B x2 = 228 B).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"
#include "gameeventmanager.h"
#include "tier1/utlsignalslot.h"

class CMsgSource1LegacyGameEvent;
class CMsgSource1LegacyGameEventList;

// guess: name. One listener per client, for the events that a client subscribed to.
class CS1LegacyEventSlot : public IGameEventListener2 {
public:
    ~CS1LegacyEventSlot() override {}
    void FireGameEvent(IGameEvent* pEvent) override {}
    int32_t m_nClient = -1; // +0x08 guess: name; -1 from the constructor (client.dll:0x70c985)
};
static_assert(sizeof(CS1LegacyEventSlot) == 0x10, "CS1LegacyEventSlot size");

class CSource1LegacyGameEventGameSystem : public CAutoGameSystem, public CUtlSlot {
public:
    CSource1LegacyGameEventGameSystem();
    ~CSource1LegacyGameEventGameSystem() override = default; // src: server.dll:0x74e4e0, client.dll:0x70cd40

    void GameInit(const EventGameInit_t& msg) override;     // slot 3, src: client.dll:0x70c500
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4, src: client.dll:0x70c610

    bool OnSource1LegacyGameEventList(const CMsgSource1LegacyGameEventList& msg); // src: client.dll:0x70cce0 guess: name
    bool OnSource1LegacyGameEvent(const CMsgSource1LegacyGameEvent& msg);         // src: client.dll:0x70ccf0, str "::OnSource1Source1LegacyGameEvent"

    // guess: name; the bounds test stands in client.dll:0x70c630
    IGameEventListener2* GetListener(int nClient) {
        return nClient >= 0 && nClient <= LAST_LISTENER ? &m_Slots[nClient] : nullptr;
    }

    enum { LAST_LISTENER = 0x20 };
    enum : uint32_t { MAX_LISTENERS = LAST_LISTENER + 1 };

    uint64_t m_nReserved48;                   // +0x48 not set by the constructor
    CS1LegacyEventSlot m_Slots[MAX_LISTENERS]; // +0x50..+0x260
    bool m_bTestCheckPointRegistered = false; // +0x260 guess: name; set with the "Test_CheckPoint" handler (client.dll:0x70c5e3)
};
static_assert(offsetof(CSource1LegacyGameEventGameSystem, m_Slots) == 0x50, "m_Slots offset");
static_assert(offsetof(CSource1LegacyGameEventGameSystem, m_bTestCheckPointRegistered) == 0x260, "m_bTestCheckPointRegistered offset");
static_assert(sizeof(CSource1LegacyGameEventGameSystem) == 0x268, "CSource1LegacyGameEventGameSystem size");
