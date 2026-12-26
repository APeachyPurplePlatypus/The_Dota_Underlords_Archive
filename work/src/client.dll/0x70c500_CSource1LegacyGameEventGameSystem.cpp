// src: RTTI .?AVCSource1LegacyGameEventGameSystem@@ (vtable client.dll:0xe509b8, slots 3 and 4);
//      str "CNetworkGameClient::OnSource1Source1LegacyGameEvent: UnserializeKeyValue failed.\n".
// The console command handler takes a protobuf message: build with /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src.
#include "source2/source1_legacy_game_event_system.h"
#include "source2/test_checkpoint_listener.h"
#include "source2/interfaces/iapplication.h"
#include "source2/interfaces/igameeventsystem.h"
#include "source2/tier1/utldelegate_static.h"

extern INetworkMessageInternal* g_pSource1LegacyGameEventListMessage; // src: client.dll:0x118d608
extern INetworkMessageInternal* g_pStringCmdMessage;                  // src: client.dll:0x118d618
extern INetworkMessageInternal* g_pSource1LegacyGameEventMessage;     // src: client.dll:0x118d620
extern IGameEventManager2* g_pGameEventManager2;                      // src: client.dll:0x118d6a0

extern CGameEventManager s_GameEventManager; // src: client.dll:0x10b3050 (vtable 0xe50bb0)
static CGameEventManager& GameEventManager() { return s_GameEventManager; } // public SDK gameeventmanager.cpp

// client.dll:0x70c500 (265 B)
void CSource1LegacyGameEventGameSystem::GameInit(const EventGameInit_t& msg) {
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgSource1LegacyGameEventList&)>(this, &CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEventList).GetAbstractDelegate(),
        g_pSource1LegacyGameEventListMessage, 0);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(
        this, CUtlDelegate<bool(const CMsgSource1LegacyGameEvent&)>(this, &CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEvent).GetAbstractDelegate(),
        g_pSource1LegacyGameEventMessage, 0);

    g_pApplication->GetRunMode();
    if (g_pTestScriptSystem && g_pTestScriptSystem->IsTestingActive()) {
        CUtlStaticDelegate<bool(const CNetMessageStringCmd*)> handler(&OnTestCheckPointConsoleCommand);
        m_bTestCheckPointRegistered = true;
        g_pGameEventSystem->RegisterGameEventHandlerAbstract(this, handler.GetAbstractDelegate(), g_pStringCmdMessage, 0);
    }
}

// client.dll:0x70c610 (284 B)
void CSource1LegacyGameEventGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    for (int i = 0; i < MAX_LISTENERS; i++) {
        IGameEventListener2* pListener = GetListener(i);
        if (pListener) {
            GameEventManager().RemoveListener(pListener);
        }
    }

    CUtlSlot* pSlot = this;
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        pSlot, CUtlDelegate<bool(const CMsgSource1LegacyGameEventList&)>(this, &CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEventList).GetAbstractDelegate(),
        g_pSource1LegacyGameEventListMessage);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(
        pSlot, CUtlDelegate<bool(const CMsgSource1LegacyGameEvent&)>(this, &CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEvent).GetAbstractDelegate(),
        g_pSource1LegacyGameEventMessage);

    if (m_bTestCheckPointRegistered) {
        CUtlStaticDelegate<bool(const CNetMessageStringCmd*)> handler(&OnTestCheckPointConsoleCommand);
        m_bTestCheckPointRegistered = false;
        g_pGameEventSystem->UnregisterGameEventHandlerAbstract(this, handler.GetAbstractDelegate(), g_pStringCmdMessage);
    }
}

// client.dll:0x70ccf0 (65 B)
bool CSource1LegacyGameEventGameSystem::OnSource1LegacyGameEvent(const CMsgSource1LegacyGameEvent& msg) {
    IGameEvent* pEvent = g_pGameEventManager2->UnserializeEvent(&msg);
    if (!pEvent) {
        DevMsg("CNetworkGameClient::OnSource1Source1LegacyGameEvent: UnserializeKeyValue failed.\n");
        return true;
    }
    g_pGameEventManager2->FireEventClientSide(pEvent);
    return true;
}
