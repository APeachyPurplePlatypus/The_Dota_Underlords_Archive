// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 114); str "client_disconnect", "reason_code".
#include "source2/client_entities.h"
#include "source2/gameeventlistener.h"
#include "source2/gamesystem_events.h"

struct EventClientDisconnect_t {
    int m_nReasonCode; // +0x00 guess: name (from event key "reason_code")
};

extern CGameEventManager s_GameEventManager; // src: client.dll:0x10b3050
static IGameEventManager2* const gameeventmanager = &s_GameEventManager;

// client.dll:0x81d5f0 (346 B, 3 chunks)
void CSource2Client::OnClientDisconnect(int nReasonCode) {
    if (g_pGameEventManager2->GetEventID("client_disconnect") != -1) {
        IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("client_disconnect", false, nullptr);
        if (pEvent) {
            pEvent->SetInt("reason_code", nReasonCode);
            gameeventmanager->FireEventClientSide(pEvent);
        }
    }

    EventClientDisconnect_t msg = { nReasonCode };
    DispatchGameSystemEvent<EventClientDisconnect_t, &IGameSystem::ClientDisconnect>(msg);
}
