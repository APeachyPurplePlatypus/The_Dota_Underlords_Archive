// src: str "C:\buildworker\dac_rel_win64\build\src\game\shared\gameeventmanager.cpp" (line 0x246);
//      RTTI (.?AVCGameEventManager@@ slots 7 FireEvent, 8 FireEventClientSide);
//      server.dll:0x74b4b0 / client.dll:0x709b30 (578 B x2), server.dll:0x74b700 / client.dll:0x709d80 (513 B x2);
//      DebugMsg (server.dll:0x74ba10 / client.dll:0x70a090, 315 B) included in same /GL TU so LTCG dead-arg eliminates unused `this` (rcx).
// Canonical recipe: area=engine (`14.29.30148`, `--profile valve`, `/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/gameeventmanager.h"
#include "source2/interfaces/inetworkserverservice.h"
#include "source2/network_client_service.h"
#include "source2/tier1/convar.h"

extern ConVar net_showevents;      // src: str, server.dll:0x127d2e0
extern ConVar display_game_events; // src: str, server.dll:0x127d400

// src: guess: interface returned by INetworkServerService::GetIGameServer (slot 12 GetServerTick)
class INetworkGameServer {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual int GetServerTick() = 0; // slot 12 (+0x60)
};

enum { GEM_SERVERSIDE = 0, GEM_CLIENTSIDE = 1, GEM_CLIENTSTUB = 2 };

static inline CGameEventDescriptor* GetEventDescriptorFromEvent(IGameEvent* event) {
    CGameEvent* pGameEvent = dynamic_cast<CGameEvent*>(event);
    return pGameEvent ? pGameEvent->m_pDescriptor : nullptr;
}

static inline int GetNetworkServerTick() {
    INetworkGameServer* pServer = static_cast<INetworkGameServer*>(g_pNetworkServerService->GetIGameServer());
    return pServer ? pServer->GetServerTick() : 0;
}

void CGameEventManager::DebugMsg(IGameEvent* event) { // src: server.dll:0x74ba10, client.dll:0x70a090 (315 B, unused `this` enables /GL dead-arg elim)
    CGameEvent* pGameEvent = dynamic_cast<CGameEvent*>(event);
    if (!pGameEvent || !pGameEvent->m_pDescriptor) {
        return;
    }
    KeyValues* key = pGameEvent->m_pDescriptor->m_pKeys->GetFirstSubKey();
    while (key) {
        const char* keyName = key->GetName();
        int type = key->GetInt();
        switch (type) {
        case CGameEventDescriptor::TYPE_LOCAL:
            ConMsg("- \"%s\" = \"%s\" (local)\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_STRING:
            ConMsg("- \"%s\" = \"%s\"\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_FLOAT:
            ConMsg("- \"%s\" = \"%.2f\"\n", keyName, event->GetFloat(keyName));
            break;
        case CGameEventDescriptor::TYPE_UINT64:
            ConMsg("- \"%s\" = \"%llu\"\n", keyName, event->GetUint64(keyName));
            break;
        default:
            ConMsg("- \"%s\" = \"%i\"\n", keyName, event->GetInt(keyName));
            break;
        }
        key = key->GetNextKey();
    }
}

static inline bool FireEventIntern(CGameEventManager* pManager, IGameEvent* event, bool bServerOnly, bool bClientOnly) {
    CAutoLockT<CThreadFastMutex> lock(pManager->m_Mutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\gameeventmanager.cpp", 0x246);
    if (!event) {
        return false;
    }
    CGameEventDescriptor* pDescriptor = GetEventDescriptorFromEvent(event);
    if (!pDescriptor) {
        DevMsg("FireEvent: event '%s' not registered.\n", event->GetName());
        pManager->FreeEvent(event);
        return false;
    }
    if (bClientOnly) {
        if (net_showevents.GetInt() > 0) {
            const char* pszName = pManager->m_GameEventsMap.Key(pDescriptor->m_nMapIndex);
            if (INetworkGameClient* pClient = g_pNetworkClientService->GetNetworkGameClient()) {
                ConMsg("Game event \"%s\", Tick %i:\n", pszName, pClient->GetServerTick());
            }
            pManager->DebugMsg(event);
        }
    } else if (net_showevents.GetInt() >= 2) {
        const char* pszName = pManager->m_GameEventsMap.Key(pDescriptor->m_nMapIndex);
        ConMsg("Server event \"%s\", Tick %i:\n", pszName, GetNetworkServerTick());
        pManager->DebugMsg(event);
    }
    for (int i = 0; i < pDescriptor->m_Listeners.Count(); i++) {
        CGameEventCallback* pListener = pDescriptor->m_Listeners[i];
        if (pListener->m_nListenerType == GEM_SERVERSIDE && bClientOnly) {
            continue;
        }
        if (pListener->m_nListenerType == GEM_CLIENTSIDE && !bClientOnly) {
            continue;
        }
        if (pListener->m_nListenerType == GEM_CLIENTSTUB && (bServerOnly || bClientOnly)) {
            continue;
        }
        if (pListener->m_nListenerType == GEM_CLIENTSTUB && pDescriptor->m_bLocal) {
            continue;
        }
        if (pListener->m_pCallback) {
            pListener->m_pCallback->FireGameEvent(event);
        } else {
            Warning("Callback for event \"%s\" is NULL!!!\n", event->GetName());
        }
    }
    pManager->FreeEvent(event);
    return true;
}

bool CGameEventManager::FireEvent(IGameEvent* event, bool bDontBroadcast) { // src: server.dll:0x74b4b0, client.dll:0x709b30 (578 B x2)
    if (display_game_events.GetBool()) {
        Msg("Game Event Fired: %s\n", event->GetName());
    }
    return FireEventIntern(this, event, bDontBroadcast, false);
}

bool CGameEventManager::FireEventClientSide(IGameEvent* event) { // src: server.dll:0x74b700, client.dll:0x709d80 (513 B x2)
    return FireEventIntern(this, event, false, true);
}
