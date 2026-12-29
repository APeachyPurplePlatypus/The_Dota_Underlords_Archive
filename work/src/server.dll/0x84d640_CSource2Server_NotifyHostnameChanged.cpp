// src: RTTI (.?AVCSource2Server@@ in server.dll, vtable slot 44);
//      str (`"hostname_changed"`, `"hostname"`);
//      globals (g_pNetworkServerService 0x1254600, g_GameEventManager 0x11f6b50, g_pGameEventManager 0x12b3870).
#include "source2/server_gameinterface.h"
#include "source2/interfaces/inetworkserverservice.h"
#include "source2/gameeventmanager.h"

extern CGameEventManager g_GameEventManager; // src: server.dll:0x11f6b50

static inline CGameEventDescriptor* FindEventDescriptor(CGameEventManager& mgr, const char* pszName)
{
    const char* key = pszName;
    int cur = mgr.m_GameEventsMap.m_Root;
    while (cur != -1) {
        if (mgr.m_GameEventsMap.m_LessFunc(key, mgr.m_GameEventsMap.m_Elements[cur].m_Data.key)) {
            cur = mgr.m_GameEventsMap.m_Elements[cur].m_Left;
        } else if (mgr.m_GameEventsMap.m_LessFunc(mgr.m_GameEventsMap.m_Elements[cur].m_Data.key, key)) {
            cur = mgr.m_GameEventsMap.m_Elements[cur].m_Right;
        } else {
            break;
        }
    }
    if (cur == -1) {
        return nullptr;
    }
    int eventIdx = mgr.m_GameEventsMap.Element(cur);
    return &mgr.m_GameEvents[eventIdx];
}

// src: guess - fires the "hostname_changed" game event when the server is active in-game.
// server.dll:0x84d640 (327 B: 33 B + 44 B + 234 B + 10 B + 6 B chained, slot 44)
void CSource2Server::NotifyHostnameChanged(const char* pszHostname)
{
    if (!g_pNetworkServerService->IsActiveInGame())
        return;

    if (FindEventDescriptor(g_GameEventManager, "hostname_changed") != nullptr) {
        IGameEvent* pEvent = g_pGameEventManager->CreateEvent("hostname_changed");
        if (pEvent) {
            pEvent->SetString("hostname", pszHostname);
            g_pGameEventManager->FireEvent(pEvent);
        }
    }
}
