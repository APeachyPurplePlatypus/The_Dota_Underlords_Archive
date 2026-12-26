// src: RTTI (.?AVCSource2GameClients@@ in server.dll, vtable slot 12);
//      str ("player_connect", "userid", "index", "name", "xuid", "networkid", "address", "bot").
// Reconstructed Source 2 server CSource2GameClients::FirePlayerConnectEvent (server.dll:0x84f880, 261 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_game_clients.h"
#include "source2/gameeventmanager.h"

// src: guess - server.dll:0x84f880 (261 B): fires the player_connect game event.
void CSource2GameClients::FirePlayerConnectEvent(CEntityIndex nSlot, int nUserID, const char* pszName, uint64_t xuid,
                                                 const char* pszNetworkID, const char* pszAddress, bool bBot) {
    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("player_connect", false, nullptr);
    if (pEvent) {
        pEvent->SetInt("userid", nUserID);
        pEvent->SetInt("index", nSlot.Get() - 1);
        pEvent->SetString("name", pszName);
        pEvent->SetUint64("xuid", xuid);
        pEvent->SetString("networkid", pszNetworkID);
        pEvent->SetString("address", pszAddress);
        pEvent->SetInt("bot", bBot);
        g_pGameEventManager->FireEvent(pEvent, false);
    }
}
